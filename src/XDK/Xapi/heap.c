// CompileFlags: /O1giy /Gz /Gy
/*
 * The Rtl heap behind HeapAlloc: a growable heap of 16-byte granules in up to 64 segments of reserved
 * address space, each committed as it is needed. Free blocks stand in 128 lists by size with a bitmap
 * of the lists in use; very large blocks are virtual allocations of their own.
 */
#include "fold_heap.h"
#include "xapip.h"

#define HEAP_MAXIMUM_FREELISTS  128
#define HEAP_MAXIMUM_SEGMENTS   64

#define HEAP_GRANULARITY        16
#define HEAP_GRANULARITY_SHIFT  4

#define HEAP_MAXIMUM_BLOCK_SIZE (USHORT)(((0x10000 << HEAP_GRANULARITY_SHIFT) - PAGE_SIZE) >> HEAP_GRANULARITY_SHIFT)

// The flags of a block
#define HEAP_ENTRY_BUSY             0x01
#define HEAP_ENTRY_EXTRA_PRESENT    0x02
#define HEAP_ENTRY_FILL_PATTERN     0x04
#define HEAP_ENTRY_VIRTUAL_ALLOC    0x08
#define HEAP_ENTRY_LAST_ENTRY       0x10
#define HEAP_ENTRY_SETTABLE_FLAGS   0xE0

// The bits of the heap's flags that a block takes over, four places further down
#define HEAP_SETTABLE_USER_FLAGS    0x00000E00

#define HEAP_SIGNATURE              0xEEFFEEFF
#define HEAP_SEGMENT_SIGNATURE      0xFFEEFFEE
#define HEAP_SEGMENT_USER_ALLOCATED 0x00000001

#define FREE_HEAP_FILL              0xFEEEFEEE

// Flags of a heap beyond those of HeapCreate
#define HEAP_SETTABLE_USER_VALUE            0x00000100
#define HEAP_VALIDATE_ALL_ENABLED           0x20000000
#define HEAP_VALIDATE_PARAMETERS_ENABLED    0x40000000
#define HEAP_LOCK_USER_ALLOCATED            0x80000000

// The flags of a heap that hold for every call on it
#define HEAP_FORCE_FLAGS    (HEAP_NO_SERIALIZE | HEAP_GENERATE_EXCEPTIONS | HEAP_ZERO_MEMORY | \
                             HEAP_REALLOC_IN_PLACE_ONLY | HEAP_TAIL_CHECKING_ENABLED | \
                             HEAP_FREE_CHECKING_ENABLED | HEAP_CREATE_ALIGN_16 | \
                             HEAP_VALIDATE_ALL_ENABLED | HEAP_VALIDATE_PARAMETERS_ENABLED)

// Bits of NtGlobalFlag
#define FLG_HEAP_ENABLE_TAGGING         0x00000800
#define FLG_HEAP_DISABLE_COALESCING     0x00200000

// The flags of a call that a block keeps in extra stuff behind it
#define HEAP_NEED_EXTRA_FLAGS           (0x3C000000 | HEAP_SETTABLE_USER_VALUE)

// The descriptors of uncommitted ranges that stand behind the heap's header
#define HEAP_NUMBER_OF_UCR_ENTRIES      8

// What a free block holds of the busy one it was, which the fill leaves alone
#define HEAP_FREE_ENTRY_EXTRA_SIZE  sizeof(ULONG)

#define ROUND_UP_TO_POWER2(x, n)    (((ULONG_PTR)(x) + ((n) - 1)) & ~((ULONG_PTR)(n) - 1))
#define ROUND_DOWN_TO_POWER2(x, n)  ((ULONG_PTR)(x) & ~((ULONG_PTR)(n) - 1))

typedef struct _HEAP_ENTRY {
    USHORT Size;
    USHORT PreviousSize;
    UCHAR SegmentIndex;
    UCHAR Flags;
    UCHAR UnusedBytes;
    UCHAR SmallTagIndex;
    ULONGLONG Reserved1;
} HEAP_ENTRY, *PHEAP_ENTRY;

typedef struct _HEAP_FREE_ENTRY {
    USHORT Size;
    USHORT PreviousSize;
    UCHAR SegmentIndex;
    UCHAR Flags;
    UCHAR Index;
    UCHAR Mask;
    LIST_ENTRY FreeList;
    ULONGLONG Reserved1;
} HEAP_FREE_ENTRY, *PHEAP_FREE_ENTRY;

typedef struct _HEAP_ENTRY_EXTRA {
    union {
        struct {
            USHORT AllocatorBackTraceIndex;
            USHORT TagIndex;
            ULONG Settable;
        };
        ULONGLONG ZeroInit;
    };
    ULONGLONG ZeroInit1;
} HEAP_ENTRY_EXTRA, *PHEAP_ENTRY_EXTRA;

typedef struct _HEAP_VIRTUAL_ALLOC_ENTRY {
    LIST_ENTRY Entry;
    HEAP_ENTRY_EXTRA ExtraStuff;
    ULONG CommitSize;
    ULONG ReserveSize;
    HEAP_ENTRY BusyBlock;
} HEAP_VIRTUAL_ALLOC_ENTRY, *PHEAP_VIRTUAL_ALLOC_ENTRY;

typedef struct _HEAP_UNCOMMMTTED_RANGE {
    struct _HEAP_UNCOMMMTTED_RANGE *Next;
    ULONG Address;
    ULONG Size;
    ULONG filler;
} HEAP_UNCOMMMTTED_RANGE, *PHEAP_UNCOMMMTTED_RANGE;

typedef struct _HEAP_UCR_SEGMENT {
    struct _HEAP_UCR_SEGMENT *Next;
    ULONG ReservedSize;
    ULONG CommittedSize;
    ULONG filler;
} HEAP_UCR_SEGMENT, *PHEAP_UCR_SEGMENT;

typedef struct _HEAP_SEGMENT {
    HEAP_ENTRY Entry;
    ULONG Signature;
    ULONG Flags;
    struct _HEAP *Heap;
    ULONG LargestUnCommittedRange;
    PVOID BaseAddress;
    ULONG NumberOfPages;
    PHEAP_ENTRY FirstEntry;
    PHEAP_ENTRY LastValidEntry;
    ULONG NumberOfUnCommittedPages;
    ULONG NumberOfUnCommittedRanges;
    PHEAP_UNCOMMMTTED_RANGE UnCommittedRanges;
    USHORT AllocatorBackTraceIndex;
    USHORT Reserved;
    PHEAP_ENTRY LastEntryInSegment;
} HEAP_SEGMENT, *PHEAP_SEGMENT;

typedef struct _HEAP_PSEUDO_TAG_ENTRY {
    ULONG Allocs;
    ULONG Frees;
    ULONG Size;
} HEAP_PSEUDO_TAG_ENTRY, *PHEAP_PSEUDO_TAG_ENTRY;

typedef struct _HEAP_LOCK {
    union {
        RTL_CRITICAL_SECTION CriticalSection;
    } Lock;
} HEAP_LOCK, *PHEAP_LOCK;

typedef struct _HEAP {
    HEAP_ENTRY Entry;
    ULONG Signature;
    ULONG Flags;
    ULONG ForceFlags;
    ULONG VirtualMemoryThreshold;
    ULONG SegmentReserve;
    ULONG SegmentCommit;
    ULONG DeCommitFreeBlockThreshold;
    ULONG DeCommitTotalFreeThreshold;
    ULONG TotalFreeSize;
    ULONG MaximumAllocationSize;
    USHORT ProcessHeapsListIndex;
    USHORT HeaderValidateLength;
    PVOID HeaderValidateCopy;
    USHORT NextAvailableTagIndex;
    USHORT MaximumTagIndex;
    struct _HEAP_TAG_ENTRY *TagEntries;
    PHEAP_UCR_SEGMENT UCRSegments;
    PHEAP_UNCOMMMTTED_RANGE UnusedUnCommittedRanges;
    ULONG AlignRound;
    ULONG AlignMask;
    LIST_ENTRY VirtualAllocdBlocks;
    PHEAP_SEGMENT Segments[HEAP_MAXIMUM_SEGMENTS];
    union {
        ULONG FreeListsInUseUlong[HEAP_MAXIMUM_FREELISTS / 32];
        UCHAR FreeListsInUseBytes[HEAP_MAXIMUM_FREELISTS / 8];
    } u;
    USHORT FreeListsInUseTerminate;
    USHORT AllocatorBackTraceIndex;
    ULONG Reserved1[2];
    PHEAP_PSEUDO_TAG_ENTRY PseudoTagEntries;
    LIST_ENTRY FreeLists[HEAP_MAXIMUM_FREELISTS];
    PHEAP_LOCK LockVariable;
    PRTL_HEAP_COMMIT_ROUTINE CommitRoutine;
    PVOID Lookaside;
    ULONG LookasideLockCount;
} HEAP, *PHEAP;

#define SET_FREELIST_BIT(H, FB) \
{ \
    ULONG _Index_; \
    ULONG _Bit_; \
 \
    _Index_ = (FB)->Size >> 3; \
    _Bit_ = 1 << ((FB)->Size & 7); \
    (H)->u.FreeListsInUseBytes[_Index_] |= _Bit_; \
}

#define CLEAR_FREELIST_BIT(H, FB) \
{ \
    ULONG _Index_; \
    ULONG _Bit_; \
 \
    _Index_ = (FB)->Size >> 3; \
    _Bit_ = 1 << ((FB)->Size & 7); \
    (H)->u.FreeListsInUseBytes[_Index_] ^= _Bit_; \
}

// Puts a free block into the list of its size: list 0 holds the large ones, the smallest first
#define RtlpInsertFreeBlockDirect(H, FB, SIZE) \
{ \
    PLIST_ENTRY _HEAD, _NEXT; \
    PHEAP_FREE_ENTRY _FB1; \
 \
    (FB)->Flags &= ~(HEAP_ENTRY_FILL_PATTERN | HEAP_ENTRY_EXTRA_PRESENT | HEAP_ENTRY_BUSY); \
    if ((SIZE) < HEAP_MAXIMUM_FREELISTS) { \
        _HEAD = &(H)->FreeLists[SIZE]; \
        if (IsListEmpty(_HEAD)) { \
            SET_FREELIST_BIT(H, FB); \
        } \
    } else { \
        _HEAD = &(H)->FreeLists[0]; \
        _NEXT = _HEAD->Flink; \
        while (_HEAD != _NEXT) { \
            _FB1 = CONTAINING_RECORD(_NEXT, HEAP_FREE_ENTRY, FreeList); \
            if ((SIZE) <= _FB1->Size) { \
                break; \
            } else { \
                _NEXT = _NEXT->Flink; \
            } \
        } \
        _HEAD = _NEXT; \
    } \
    InsertTailList(_HEAD, &(FB)->FreeList); \
}

// Insertions that keep only the last-block flag: into the list of one size, into list 0, or into
// whichever the size asks for
#define RtlpFastInsertDedicatedFreeBlockDirect(H, FB, SIZE) \
{ \
    PLIST_ENTRY _HEAD; \
 \
    (FB)->Flags &= HEAP_ENTRY_LAST_ENTRY; \
    _HEAD = &(H)->FreeLists[SIZE]; \
    if (IsListEmpty(_HEAD)) { \
        SET_FREELIST_BIT(H, FB); \
    } \
    InsertTailList(_HEAD, &(FB)->FreeList); \
}

#define RtlpFastInsertNonDedicatedFreeBlockDirect(H, FB, SIZE) \
{ \
    PLIST_ENTRY _HEAD, _NEXT; \
    PHEAP_FREE_ENTRY _FB1; \
 \
    (FB)->Flags &= HEAP_ENTRY_LAST_ENTRY; \
    _HEAD = &(H)->FreeLists[0]; \
    _NEXT = _HEAD->Flink; \
    while (_HEAD != _NEXT) { \
        _FB1 = CONTAINING_RECORD(_NEXT, HEAP_FREE_ENTRY, FreeList); \
        if ((SIZE) <= _FB1->Size) { \
            break; \
        } else { \
            _NEXT = _NEXT->Flink; \
        } \
    } \
    InsertTailList(_NEXT, &(FB)->FreeList); \
}

#define RtlpFastInsertFreeBlockDirect(H, FB, SIZE) \
{ \
    if ((SIZE) < HEAP_MAXIMUM_FREELISTS) { \
        RtlpFastInsertDedicatedFreeBlockDirect(H, FB, SIZE); \
    } else { \
        RtlpFastInsertNonDedicatedFreeBlockDirect(H, FB, SIZE); \
    } \
}

// Takes a free block out of its list without looking at the fill
#define RtlpFastRemoveDedicatedFreeBlock(H, FB) \
{ \
    PLIST_ENTRY _EX_Flink; \
    PLIST_ENTRY _EX_Blink; \
 \
    _EX_Flink = (FB)->FreeList.Flink; \
    _EX_Blink = (FB)->FreeList.Blink; \
    _EX_Blink->Flink = _EX_Flink; \
    _EX_Flink->Blink = _EX_Blink; \
    if (_EX_Flink == _EX_Blink) { \
        CLEAR_FREELIST_BIT(H, FB); \
    } \
}

#define RtlpFastRemoveNonDedicatedFreeBlock(H, FB) \
{ \
    RemoveEntryList(&(FB)->FreeList); \
}

#define RtlpFastRemoveFreeBlock(H, FB) \
{ \
    PLIST_ENTRY _EX_Flink; \
    PLIST_ENTRY _EX_Blink; \
 \
    _EX_Flink = (FB)->FreeList.Flink; \
    _EX_Blink = (FB)->FreeList.Blink; \
    _EX_Blink->Flink = _EX_Flink; \
    _EX_Flink->Blink = _EX_Blink; \
    if (_EX_Flink == _EX_Blink && (FB)->Size < HEAP_MAXIMUM_FREELISTS) { \
        CLEAR_FREELIST_BIT(H, FB); \
    } \
}

// Takes a free block out of its list. A block filled when it was freed is compared with the fill,
// for the debug library's report.
#define RtlpRemoveFreeBlock(H, FB) \
{ \
    PLIST_ENTRY _EX_Flink; \
    PLIST_ENTRY _EX_Blink; \
 \
    _EX_Flink = (FB)->FreeList.Flink; \
    _EX_Blink = (FB)->FreeList.Blink; \
    _EX_Blink->Flink = _EX_Flink; \
    _EX_Flink->Blink = _EX_Blink; \
    if (_EX_Flink == _EX_Blink && (FB)->Size < HEAP_MAXIMUM_FREELISTS) { \
        CLEAR_FREELIST_BIT(H, FB); \
    } \
    if ((FB)->Flags & HEAP_ENTRY_FILL_PATTERN) { \
        SIZE_T cb, cbEqual; \
 \
        cb = ((FB)->Size << HEAP_GRANULARITY_SHIFT) - sizeof(HEAP_FREE_ENTRY); \
        if ((FB)->Flags & HEAP_ENTRY_EXTRA_PRESENT && cb > HEAP_FREE_ENTRY_EXTRA_SIZE) { \
            cb -= HEAP_FREE_ENTRY_EXTRA_SIZE; \
        } \
        cbEqual = RtlCompareMemoryUlong((FB) + 1, cb, FREE_HEAP_FILL); \
        if (cbEqual != cb) { \
            RIP("a free block of the heap was written to"); \
        } \
    } \
}

PHEAP_UNCOMMMTTED_RANGE RtlpCreateUnCommittedRange(PHEAP_SEGMENT Segment);
VOID RtlpDestroyUnCommittedRange(PHEAP_SEGMENT Segment, PHEAP_UNCOMMMTTED_RANGE UnCommittedRange);
VOID RtlpInsertUnCommittedPages(PHEAP_SEGMENT Segment, ULONG Address, ULONG Size);
VOID RtlpInsertFreeBlock(PHEAP Heap, PHEAP_FREE_ENTRY FreeBlock, ULONG FreeSize);
BOOLEAN RtlpInitializeHeapSegment(PHEAP Heap, PHEAP_SEGMENT Segment, UCHAR SegmentIndex,
                                  ULONG Flags, PVOID BaseAddress, PVOID UnCommittedAddress,
                                  PVOID CommitLimitAddress);

extern ULONG NtGlobalFlag;

// Address: 0x0022DFD4
ULONG MmHeapSegmentReserve = 0x100000;

// Address: 0x0022DFD8
ULONG MmHeapSegmentCommit = 0x2000;

// Address: 0x0022DFDC
ULONG MmHeapDeCommitTotalFreeThreshold = 0x10000;

// Address: 0x0022DFE0
ULONG MmHeapDeCommitFreeBlockThreshold = 0x1000;

// Not in the image: the linker drops it, as nothing calls it. It is in xapilib's heap.obj.
NTSTATUS RtlZeroHeap(PVOID HeapHandle, ULONG Flags)
{
    NTSTATUS Status;
    PHEAP Heap = (PHEAP)HeapHandle;
    PHEAP_SEGMENT Segment;
    ULONG SegmentIndex;
    PHEAP_ENTRY CurrentBlock;
    PHEAP_FREE_ENTRY FreeBlock;
    ULONG Size;
    PHEAP_UNCOMMMTTED_RANGE UnCommittedRange;
    BOOLEAN LockAcquired = FALSE;

    Flags |= Heap->ForceFlags;
    Status = STATUS_SUCCESS;
    __try {
        if (!(Flags & HEAP_NO_SERIALIZE)) {
            RtlEnterCriticalSection(&Heap->LockVariable->Lock.CriticalSection);
            LockAcquired = TRUE;
        }
        __try {
            for (SegmentIndex = 0; SegmentIndex < HEAP_MAXIMUM_SEGMENTS; SegmentIndex++) {
                Segment = Heap->Segments[SegmentIndex];
                if (Segment) {
                    UnCommittedRange = Segment->UnCommittedRanges;
                    CurrentBlock = Segment->FirstEntry;
                    while (CurrentBlock < Segment->LastValidEntry) {
                        Size = CurrentBlock->Size << HEAP_GRANULARITY_SHIFT;
                        if (!(CurrentBlock->Flags & HEAP_ENTRY_BUSY)) {
                            FreeBlock = (PHEAP_FREE_ENTRY)CurrentBlock;
                            RtlFillMemoryUlong(FreeBlock + 1, Size - sizeof(*FreeBlock), 0);
                        }
                        if (CurrentBlock->Flags & HEAP_ENTRY_LAST_ENTRY) {
                            CurrentBlock += CurrentBlock->Size;
                            if (UnCommittedRange == NULL) {
                                CurrentBlock = Segment->LastValidEntry;
                            } else {
                                CurrentBlock = (PHEAP_ENTRY)(UnCommittedRange->Address + UnCommittedRange->Size);
                                UnCommittedRange = UnCommittedRange->Next;
                            }
                        } else {
                            CurrentBlock += CurrentBlock->Size;
                        }
                    }
                }
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            Status = GetExceptionCode();
        }
    } __finally {
        if (LockAcquired) {
            RtlLeaveCriticalSection(&Heap->LockVariable->Lock.CriticalSection);
        }
    }

    return Status;
}

// Takes a descriptor of an uncommitted range from the heap's spares, committing a page of them when
// there is none.
// Address: 0x00148261
// Status: matching
PHEAP_UNCOMMMTTED_RANGE RtlpCreateUnCommittedRange(PHEAP_SEGMENT Segment)
{
    NTSTATUS Status;
    PVOID FirstEntry, LastEntry;
    PHEAP_UNCOMMMTTED_RANGE UnCommittedRange, *pp;
    SIZE_T ReserveSize, CommitSize;
    PHEAP_UCR_SEGMENT UCRSegment;

    pp = &Segment->Heap->UnusedUnCommittedRanges;
    if (*pp == NULL) {
        UCRSegment = Segment->Heap->UCRSegments;
        if (UCRSegment == NULL || UCRSegment->CommittedSize == UCRSegment->ReservedSize) {
            ReserveSize = 0x10000;
            UCRSegment = NULL;
            Status = NtAllocateVirtualMemory((PVOID *)&UCRSegment, 0, &ReserveSize, MEM_RESERVE, PAGE_READWRITE);
            if (!NT_SUCCESS(Status)) {
                return NULL;
            }
            CommitSize = PAGE_SIZE;
            Status = NtAllocateVirtualMemory((PVOID *)&UCRSegment, 0, &CommitSize, MEM_COMMIT, PAGE_READWRITE);
            if (!NT_SUCCESS(Status)) {
                NtFreeVirtualMemory((PVOID *)&UCRSegment, &ReserveSize, MEM_RELEASE);
                return NULL;
            }
            UCRSegment->Next = Segment->Heap->UCRSegments;
            Segment->Heap->UCRSegments = UCRSegment;
            UCRSegment->ReservedSize = ReserveSize;
            UCRSegment->CommittedSize = CommitSize;
            FirstEntry = UCRSegment + 1;
        } else {
            CommitSize = PAGE_SIZE;
            FirstEntry = (PCHAR)UCRSegment + UCRSegment->CommittedSize;
            Status = NtAllocateVirtualMemory(&FirstEntry, 0, &CommitSize, MEM_COMMIT, PAGE_READWRITE);
            if (!NT_SUCCESS(Status)) {
                return NULL;
            }
            UCRSegment->CommittedSize += CommitSize;
        }

        LastEntry = (PCHAR)UCRSegment + UCRSegment->CommittedSize;
        UnCommittedRange = (PHEAP_UNCOMMMTTED_RANGE)FirstEntry;
        pp = &Segment->Heap->UnusedUnCommittedRanges;
        while ((PCHAR)UnCommittedRange < (PCHAR)LastEntry) {
            *pp = UnCommittedRange;
            pp = &UnCommittedRange->Next;
            UnCommittedRange += 1;
        }
        *pp = NULL;
        pp = &Segment->Heap->UnusedUnCommittedRanges;
    }

    UnCommittedRange = *pp;
    *pp = UnCommittedRange->Next;
    return UnCommittedRange;
}

// Address: 0x00148381
// Status: matching
VOID RtlpDestroyUnCommittedRange(PHEAP_SEGMENT Segment, PHEAP_UNCOMMMTTED_RANGE UnCommittedRange)
{
    UnCommittedRange->Next = Segment->Heap->UnusedUnCommittedRanges;
    Segment->Heap->UnusedUnCommittedRanges = UnCommittedRange;
    UnCommittedRange->Address = 0;
    UnCommittedRange->Size = 0;
}

// Address: 0x001483A2
// Status: matching
VOID RtlpInsertUnCommittedPages(PHEAP_SEGMENT Segment, ULONG Address, ULONG Size)
{
    PHEAP_UNCOMMMTTED_RANGE UnCommittedRange, *pp;

    pp = &Segment->UnCommittedRanges;
    while (UnCommittedRange = *pp) {
        if (UnCommittedRange->Address > Address) {
            if (Address + Size == UnCommittedRange->Address) {
                UnCommittedRange->Address = Address;
                UnCommittedRange->Size += Size;
                if (UnCommittedRange->Size > Segment->LargestUnCommittedRange) {
                    Segment->LargestUnCommittedRange = UnCommittedRange->Size;
                }
                return;
            }
            break;
        } else if (UnCommittedRange->Address + UnCommittedRange->Size == Address) {
            Address = UnCommittedRange->Address;
            Size += UnCommittedRange->Size;
            *pp = UnCommittedRange->Next;
            RtlpDestroyUnCommittedRange(Segment, UnCommittedRange);
            Segment->NumberOfUnCommittedRanges -= 1;
            if (Size > Segment->LargestUnCommittedRange) {
                Segment->LargestUnCommittedRange = Size;
            }
        } else {
            pp = &UnCommittedRange->Next;
        }
    }

    UnCommittedRange = RtlpCreateUnCommittedRange(Segment);
    if (UnCommittedRange == NULL) {
        return;
    }
    UnCommittedRange->Address = Address;
    UnCommittedRange->Size = Size;
    UnCommittedRange->Next = *pp;
    *pp = UnCommittedRange;
    Segment->NumberOfUnCommittedRanges += 1;
    if (Size >= Segment->LargestUnCommittedRange) {
        Segment->LargestUnCommittedRange = Size;
    }
}

// Commits an uncommitted range of at least *Size bytes, at AddressWanted if one is named, as one free
// block that is in no list.
// Address: 0x00148435
// Status: matching
PHEAP_FREE_ENTRY RtlpFindAndCommitPages(PHEAP Heap, PHEAP_SEGMENT Segment, PSIZE_T Size, PVOID AddressWanted)
{
    NTSTATUS Status;
    PHEAP_ENTRY FirstEntry, LastEntry, PreviousLastEntry;
    PHEAP_UNCOMMMTTED_RANGE PreviousUnCommittedRange, UnCommittedRange, *pp;
    ULONG Address;

    PreviousUnCommittedRange = NULL;
    pp = &Segment->UnCommittedRanges;
    while (UnCommittedRange = *pp) {
        if (UnCommittedRange->Size >= *Size &&
            (!ARGUMENT_PRESENT(AddressWanted) || UnCommittedRange->Address == (ULONG)AddressWanted)) {
            Address = UnCommittedRange->Address;
            if (Heap->CommitRoutine != NULL) {
                Status = (Heap->CommitRoutine)(Heap, (PVOID *)&Address, Size);
            } else {
                Status = NtAllocateVirtualMemory((PVOID *)&Address, 0, Size, MEM_COMMIT, PAGE_READWRITE);
            }
            if (!NT_SUCCESS(Status)) {
                return NULL;
            }

            Segment->NumberOfUnCommittedPages -= *Size / PAGE_SIZE;
            if (Segment->LargestUnCommittedRange == UnCommittedRange->Size) {
                Segment->LargestUnCommittedRange = 0;
            }

            FirstEntry = (PHEAP_ENTRY)Address;
            if ((Segment->LastEntryInSegment->Flags & HEAP_ENTRY_LAST_ENTRY) &&
                Segment->LastEntryInSegment + Segment->LastEntryInSegment->Size == (PHEAP_ENTRY)UnCommittedRange->Address) {
                LastEntry = Segment->LastEntryInSegment;
            } else {
                if (PreviousUnCommittedRange == NULL) {
                    LastEntry = Segment->FirstEntry;
                } else {
                    LastEntry = (PHEAP_ENTRY)(PreviousUnCommittedRange->Address + PreviousUnCommittedRange->Size);
                }
                while (!(LastEntry->Flags & HEAP_ENTRY_LAST_ENTRY)) {
                    PreviousLastEntry = LastEntry;
                    LastEntry += LastEntry->Size;
                    if (LastEntry >= Segment->LastValidEntry || LastEntry->Size == 0) {
                        if (LastEntry == (PHEAP_ENTRY)Address) {
                            LastEntry = PreviousLastEntry;
                            break;
                        }
                        return NULL;
                    }
                }
            }
            LastEntry->Flags &= ~HEAP_ENTRY_LAST_ENTRY;

            UnCommittedRange->Address += *Size;
            UnCommittedRange->Size -= *Size;
            if (UnCommittedRange->Size == 0) {
                if (UnCommittedRange->Address == (ULONG)Segment->LastValidEntry) {
                    FirstEntry->Flags = HEAP_ENTRY_LAST_ENTRY;
                    Segment->LastEntryInSegment = FirstEntry;
                } else {
                    FirstEntry->Flags = 0;
                    Segment->LastEntryInSegment = Segment->FirstEntry;
                }
                *pp = UnCommittedRange->Next;
                RtlpDestroyUnCommittedRange(Segment, UnCommittedRange);
                Segment->NumberOfUnCommittedRanges -= 1;
            } else {
                FirstEntry->Flags = HEAP_ENTRY_LAST_ENTRY;
                Segment->LastEntryInSegment = FirstEntry;
            }

            FirstEntry->SegmentIndex = LastEntry->SegmentIndex;
            FirstEntry->Size = (USHORT)(*Size >> HEAP_GRANULARITY_SHIFT);
            FirstEntry->PreviousSize = LastEntry->Size;
            if (!(FirstEntry->Flags & HEAP_ENTRY_LAST_ENTRY)) {
                (FirstEntry + FirstEntry->Size)->PreviousSize = FirstEntry->Size;
            }

            if (Segment->LargestUnCommittedRange == 0) {
                UnCommittedRange = Segment->UnCommittedRanges;
                while (UnCommittedRange != NULL) {
                    if (UnCommittedRange->Size >= Segment->LargestUnCommittedRange) {
                        Segment->LargestUnCommittedRange = UnCommittedRange->Size;
                    }
                    UnCommittedRange = UnCommittedRange->Next;
                }
            }
            return (PHEAP_FREE_ENTRY)FirstEntry;
        } else {
            PreviousUnCommittedRange = UnCommittedRange;
            pp = &UnCommittedRange->Next;
        }
    }

    return NULL;
}

// Address: 0x001485C0
// Status: matching
NTSTATUS RtlpDestroyHeapSegment(PHEAP_SEGMENT Segment)
{
    PVOID BaseAddress;
    SIZE_T BytesToFree;

    if (!(Segment->Flags & HEAP_SEGMENT_USER_ALLOCATED)) {
        BaseAddress = Segment->BaseAddress;
        BytesToFree = 0;
        return NtFreeVirtualMemory(&BaseAddress, &BytesToFree, MEM_RELEASE);
    } else {
        return STATUS_SUCCESS;
    }
}

// Joins a free block with the free blocks on both sides of it, as far as one block can hold them.
// Address: 0x001485F2
// Status: matching
PHEAP_FREE_ENTRY RtlpCoalesceFreeBlocks(PHEAP Heap, PHEAP_FREE_ENTRY FreeBlock, PULONG FreeSize,
                                        BOOLEAN RemoveFromFreeList)
{
    PHEAP_FREE_ENTRY FreeBlock1, NextFreeBlock;
    PHEAP_SEGMENT Segment;

    FreeBlock1 = (PHEAP_FREE_ENTRY)((PHEAP_ENTRY)FreeBlock - FreeBlock->PreviousSize);
    if (FreeBlock1 != FreeBlock &&
        !(FreeBlock1->Flags & HEAP_ENTRY_BUSY) &&
        FreeBlock1->Size + *FreeSize <= HEAP_MAXIMUM_BLOCK_SIZE) {
        if (RemoveFromFreeList) {
            RtlpRemoveFreeBlock(Heap, FreeBlock);
            Heap->TotalFreeSize -= FreeBlock->Size;
            RemoveFromFreeList = FALSE;
        }
        RtlpRemoveFreeBlock(Heap, FreeBlock1);
        FreeBlock1->Flags = FreeBlock->Flags & HEAP_ENTRY_LAST_ENTRY;
        if (FreeBlock1->Flags & HEAP_ENTRY_LAST_ENTRY) {
            Segment = Heap->Segments[FreeBlock1->SegmentIndex];
            Segment->LastEntryInSegment = (PHEAP_ENTRY)FreeBlock1;
        }
        *FreeSize += FreeBlock1->Size;
        Heap->TotalFreeSize -= FreeBlock1->Size;
        FreeBlock = FreeBlock1;
        FreeBlock->Size = (USHORT)*FreeSize;
        if (!(FreeBlock->Flags & HEAP_ENTRY_LAST_ENTRY)) {
            ((PHEAP_ENTRY)FreeBlock + *FreeSize)->PreviousSize = (USHORT)*FreeSize;
        }
    }

    if (!(FreeBlock->Flags & HEAP_ENTRY_LAST_ENTRY)) {
        NextFreeBlock = (PHEAP_FREE_ENTRY)((PHEAP_ENTRY)FreeBlock + *FreeSize);
        if (!(NextFreeBlock->Flags & HEAP_ENTRY_BUSY) &&
            NextFreeBlock->Size + *FreeSize <= HEAP_MAXIMUM_BLOCK_SIZE) {
            if (RemoveFromFreeList) {
                RtlpRemoveFreeBlock(Heap, FreeBlock);
                Heap->TotalFreeSize -= FreeBlock->Size;
                RemoveFromFreeList = FALSE;
            }
            FreeBlock->Flags = NextFreeBlock->Flags & HEAP_ENTRY_LAST_ENTRY;
            if (FreeBlock->Flags & HEAP_ENTRY_LAST_ENTRY) {
                Segment = Heap->Segments[FreeBlock->SegmentIndex];
                Segment->LastEntryInSegment = (PHEAP_ENTRY)FreeBlock;
            }
            RtlpRemoveFreeBlock(Heap, NextFreeBlock);
            *FreeSize += NextFreeBlock->Size;
            Heap->TotalFreeSize -= NextFreeBlock->Size;
            FreeBlock->Size = (USHORT)*FreeSize;
            if (!(FreeBlock->Flags & HEAP_ENTRY_LAST_ENTRY)) {
                ((PHEAP_ENTRY)FreeBlock + *FreeSize)->PreviousSize = (USHORT)*FreeSize;
            }
        }
    }

    return FreeBlock;
}

// Puts a run of free granules into the free lists, cut into blocks no larger than one can be.
// Address: 0x00148897
// Status: matching
VOID RtlpInsertFreeBlock(PHEAP Heap, PHEAP_FREE_ENTRY FreeBlock, ULONG FreeSize)
{
    USHORT PreviousSize, Size;
    UCHAR Flags;
    UCHAR SegmentIndex;
    PHEAP_SEGMENT Segment;

    PreviousSize = FreeBlock->PreviousSize;
    SegmentIndex = FreeBlock->SegmentIndex;
    Segment = Heap->Segments[SegmentIndex];
    Flags = FreeBlock->Flags;
    Heap->TotalFreeSize += FreeSize;

    while (FreeSize != 0) {
        if (FreeSize > HEAP_MAXIMUM_BLOCK_SIZE) {
            Size = HEAP_MAXIMUM_BLOCK_SIZE;
            if (FreeSize == HEAP_MAXIMUM_BLOCK_SIZE + 1) {
                Size -= HEAP_GRANULARITY;
            }
            FreeBlock->Flags = 0;
        } else {
            Size = (USHORT)FreeSize;
            FreeBlock->Flags = Flags;
        }
        FreeBlock->PreviousSize = PreviousSize;
        FreeBlock->SegmentIndex = SegmentIndex;
        FreeBlock->Size = Size;
        RtlpInsertFreeBlockDirect(Heap, FreeBlock, Size);
        PreviousSize = Size;
        FreeSize -= Size;
        FreeBlock = (PHEAP_FREE_ENTRY)((PHEAP_ENTRY)FreeBlock + Size);
        if ((PHEAP_ENTRY)FreeBlock >= Segment->LastValidEntry) {
            return;
        }
    }

    if (!(Flags & HEAP_ENTRY_LAST_ENTRY)) {
        FreeBlock->PreviousSize = PreviousSize;
    }
}

// Address: 0x00148991
// Status: matching
PVOID RtlpGetExtraStuffPointer(PHEAP_ENTRY BusyBlock)
{
    PHEAP_VIRTUAL_ALLOC_ENTRY VirtualAllocBlock;

    if (BusyBlock->Flags & HEAP_ENTRY_VIRTUAL_ALLOC) {
        VirtualAllocBlock = CONTAINING_RECORD(BusyBlock, HEAP_VIRTUAL_ALLOC_ENTRY, BusyBlock);
        return &VirtualAllocBlock->ExtraStuff;
    } else {
        return (PHEAP_ENTRY_EXTRA)(BusyBlock + BusyBlock->Size - 1);
    }
}

// A virtual block's Size holds the bytes committed beyond those asked for.
// Not in the image: every call of it is expanded, and the linker drops it. It is in xapilib's heap.obj.
ULONG RtlpGetSizeOfBigBlock(PHEAP_ENTRY BusyBlock)
{
    PHEAP_VIRTUAL_ALLOC_ENTRY VirtualAllocBlock;

    VirtualAllocBlock = CONTAINING_RECORD(BusyBlock, HEAP_VIRTUAL_ALLOC_ENTRY, BusyBlock);
    return VirtualAllocBlock->CommitSize - BusyBlock->Size;
}

// Address: 0x001489AD
// Status: matching
PVOID RtlDestroyHeap(PVOID HeapHandle)
{
    PHEAP Heap = (PHEAP)HeapHandle;
    PHEAP_SEGMENT Segment;
    PHEAP_UCR_SEGMENT UCRSegments;
    PLIST_ENTRY Head, Next;
    PVOID BaseAddress;
    SIZE_T RegionSize;
    UCHAR SegmentIndex;

    if (HeapHandle != NULL) {
        Head = &Heap->VirtualAllocdBlocks;
        Next = Head->Flink;
        while (Head != Next) {
            BaseAddress = CONTAINING_RECORD(Next, HEAP_VIRTUAL_ALLOC_ENTRY, Entry);
            Next = Next->Flink;
            RegionSize = 0;
            NtFreeVirtualMemory(&BaseAddress, &RegionSize, MEM_RELEASE);
        }

        if (!(Heap->Flags & HEAP_NO_SERIALIZE)) {
            RtlDeleteCriticalSection(&Heap->LockVariable->Lock.CriticalSection);
            Heap->LockVariable = NULL;
        }

        UCRSegments = Heap->UCRSegments;
        Heap->UCRSegments = NULL;
        while (UCRSegments) {
            BaseAddress = UCRSegments;
            UCRSegments = UCRSegments->Next;
            RegionSize = 0;
            NtFreeVirtualMemory(&BaseAddress, &RegionSize, MEM_RELEASE);
        }

        SegmentIndex = HEAP_MAXIMUM_SEGMENTS;
        while (SegmentIndex--) {
            Segment = Heap->Segments[SegmentIndex];
            if (Segment) {
                RtlpDestroyHeapSegment(Segment);
            }
        }
    }

    return NULL;
}

// Grows a busy block into the free block behind it, or into pages committed there.
// Address: 0x00148A3C
// Status: matching
BOOLEAN RtlpGrowBlockInPlace(PHEAP Heap, ULONG Flags, PHEAP_ENTRY BusyBlock, ULONG Size,
                             ULONG AllocationIndex)
{
    ULONG FreeSize, OldSize;
    UCHAR EntryFlags, FreeFlags;
    PHEAP_FREE_ENTRY FreeBlock, SplitBlock, SplitBlock2;
    PHEAP_ENTRY_EXTRA OldExtraStuff, NewExtraStuff;
    PHEAP_SEGMENT Segment;

    if (AllocationIndex > Heap->VirtualMemoryThreshold) {
        return FALSE;
    }

    EntryFlags = BusyBlock->Flags;
    FreeBlock = (PHEAP_FREE_ENTRY)(BusyBlock + BusyBlock->Size);
    if (EntryFlags & HEAP_ENTRY_LAST_ENTRY) {
        FreeSize = (AllocationIndex - BusyBlock->Size) << HEAP_GRANULARITY_SHIFT;
        FreeSize = ROUND_UP_TO_POWER2(FreeSize, PAGE_SIZE);
        FreeBlock = RtlpFindAndCommitPages(Heap, Heap->Segments[BusyBlock->SegmentIndex], &FreeSize, FreeBlock);
        if (FreeBlock == NULL) {
            return FALSE;
        }
        FreeSize = FreeSize >> HEAP_GRANULARITY_SHIFT;
        FreeBlock = RtlpCoalesceFreeBlocks(Heap, FreeBlock, &FreeSize, FALSE);
        FreeFlags = FreeBlock->Flags;
        if (FreeSize + BusyBlock->Size < AllocationIndex) {
            RtlpInsertFreeBlock(Heap, FreeBlock, FreeSize);
            Heap->TotalFreeSize += FreeSize;
            return FALSE;
        }
        FreeSize += BusyBlock->Size;
    } else {
        FreeFlags = FreeBlock->Flags;
        if (FreeFlags & HEAP_ENTRY_BUSY) {
            return FALSE;
        }
        FreeSize = BusyBlock->Size + FreeBlock->Size;
        if (FreeSize < AllocationIndex) {
            return FALSE;
        }
        RtlpRemoveFreeBlock(Heap, FreeBlock);
        Heap->TotalFreeSize -= FreeBlock->Size;
    }

    FreeSize -= AllocationIndex;
    OldSize = (BusyBlock->Size << HEAP_GRANULARITY_SHIFT) - BusyBlock->UnusedBytes;
    if (FreeSize <= 2) {
        AllocationIndex += FreeSize;
        FreeSize = 0;
    }
    if (EntryFlags & HEAP_ENTRY_EXTRA_PRESENT) {
        OldExtraStuff = (PHEAP_ENTRY_EXTRA)(BusyBlock + BusyBlock->Size - 1);
        NewExtraStuff = (PHEAP_ENTRY_EXTRA)(BusyBlock + AllocationIndex - 1);
        *NewExtraStuff = *OldExtraStuff;
    }

    if (FreeSize == 0) {
        BusyBlock->Flags |= FreeFlags & HEAP_ENTRY_LAST_ENTRY;
        BusyBlock->Size = (USHORT)AllocationIndex;
        BusyBlock->UnusedBytes = (UCHAR)((AllocationIndex << HEAP_GRANULARITY_SHIFT) - Size);
        if (!(FreeFlags & HEAP_ENTRY_LAST_ENTRY)) {
            (BusyBlock + BusyBlock->Size)->PreviousSize = BusyBlock->Size;
        } else {
            Segment = Heap->Segments[BusyBlock->SegmentIndex];
            Segment->LastEntryInSegment = BusyBlock;
        }
    } else {
        BusyBlock->Size = (USHORT)AllocationIndex;
        BusyBlock->UnusedBytes = (UCHAR)((AllocationIndex << HEAP_GRANULARITY_SHIFT) - Size);
        SplitBlock = (PHEAP_FREE_ENTRY)(BusyBlock + AllocationIndex);
        SplitBlock->PreviousSize = (USHORT)AllocationIndex;
        SplitBlock->SegmentIndex = BusyBlock->SegmentIndex;
        if (FreeFlags & HEAP_ENTRY_LAST_ENTRY) {
            Segment = Heap->Segments[SplitBlock->SegmentIndex];
            Segment->LastEntryInSegment = (PHEAP_ENTRY)SplitBlock;
            SplitBlock->Flags = FreeFlags;
            SplitBlock->Size = (USHORT)FreeSize;
            RtlpInsertFreeBlockDirect(Heap, SplitBlock, (USHORT)FreeSize);
            Heap->TotalFreeSize += FreeSize;
        } else {
            SplitBlock2 = (PHEAP_FREE_ENTRY)((PHEAP_ENTRY)SplitBlock + FreeSize);
            if (SplitBlock2->Flags & HEAP_ENTRY_BUSY) {
                SplitBlock->Flags = FreeFlags & ~HEAP_ENTRY_LAST_ENTRY;
                SplitBlock->Size = (USHORT)FreeSize;
                ((PHEAP_ENTRY)SplitBlock + FreeSize)->PreviousSize = (USHORT)FreeSize;
                RtlpInsertFreeBlockDirect(Heap, SplitBlock, (USHORT)FreeSize);
                Heap->TotalFreeSize += FreeSize;
            } else {
                FreeFlags = SplitBlock2->Flags;
                RtlpRemoveFreeBlock(Heap, SplitBlock2);
                Heap->TotalFreeSize -= SplitBlock2->Size;
                FreeSize += SplitBlock2->Size;
                SplitBlock->Flags = FreeFlags;
                if (FreeSize <= HEAP_MAXIMUM_BLOCK_SIZE) {
                    SplitBlock->Size = (USHORT)FreeSize;
                    if (!(FreeFlags & HEAP_ENTRY_LAST_ENTRY)) {
                        ((PHEAP_ENTRY)SplitBlock + FreeSize)->PreviousSize = (USHORT)FreeSize;
                    } else {
                        Segment = Heap->Segments[SplitBlock->SegmentIndex];
                        Segment->LastEntryInSegment = (PHEAP_ENTRY)SplitBlock;
                    }
                    RtlpInsertFreeBlockDirect(Heap, SplitBlock, (USHORT)FreeSize);
                    Heap->TotalFreeSize += FreeSize;
                } else {
                    RtlpInsertFreeBlock(Heap, SplitBlock, FreeSize);
                }
            }
        }
    }

    if (Flags & HEAP_ZERO_MEMORY) {
        if (Size > OldSize) {
            RtlZeroMemory((PCHAR)(BusyBlock + 1) + OldSize, Size - OldSize);
        }
    }
    BusyBlock->Flags &= ~HEAP_ENTRY_SETTABLE_FLAGS;
    BusyBlock->Flags |= (Flags & HEAP_SETTABLE_USER_FLAGS) >> 4;

    return TRUE;
}

// Address: 0x00148E3A
// Status: matching
ULONG RtlSizeHeap(PVOID HeapHandle, ULONG Flags, PVOID BaseAddress)
{
    PHEAP_ENTRY BusyBlock;
    ULONG BusySize;

    BusyBlock = (PHEAP_ENTRY)BaseAddress - 1;
    if (!(BusyBlock->Flags & HEAP_ENTRY_BUSY)) {
        BusySize = (ULONG)-1;
    } else if (BusyBlock->Flags & HEAP_ENTRY_VIRTUAL_ALLOC) {
        BusySize = RtlpGetSizeOfBigBlock(BusyBlock);
    } else {
        BusySize = (BusyBlock->Size << HEAP_GRANULARITY_SHIFT) - BusyBlock->UnusedBytes;
    }

    return BusySize;
}

// Address: 0x00148E69
// Status: matching
BOOLEAN RtlpInitializeHeapSegment(PHEAP Heap, PHEAP_SEGMENT Segment, UCHAR SegmentIndex,
                                  ULONG Flags, PVOID BaseAddress, PVOID UnCommittedAddress,
                                  PVOID CommitLimitAddress)
{
    NTSTATUS Status;
    PHEAP_ENTRY FirstEntry;
    USHORT PreviousSize, Size;
    ULONG NumberOfPages;
    ULONG NumberOfUnCommittedPages;
    SIZE_T CommitSize;

    NumberOfPages = ((PCHAR)CommitLimitAddress - (PCHAR)BaseAddress) / PAGE_SIZE;
    FirstEntry = (PHEAP_ENTRY)ROUND_UP_TO_POWER2(Segment + 1, HEAP_GRANULARITY);
    if ((PVOID)Heap == BaseAddress) {
        PreviousSize = Heap->Entry.Size;
    } else {
        PreviousSize = 0;
    }
    Size = (USHORT)(FirstEntry - (PHEAP_ENTRY)Segment);

    if ((PCHAR)(FirstEntry + 1) >= (PCHAR)UnCommittedAddress) {
        if ((PCHAR)(FirstEntry + 1) >= (PCHAR)CommitLimitAddress) {
            return FALSE;
        }
        CommitSize = (PCHAR)(FirstEntry + 1) - (PCHAR)UnCommittedAddress;
        Status = NtAllocateVirtualMemory(&UnCommittedAddress, 0, &CommitSize, MEM_COMMIT, PAGE_READWRITE);
        if (!NT_SUCCESS(Status)) {
            return FALSE;
        }
        UnCommittedAddress = (PCHAR)UnCommittedAddress + CommitSize;
    }
    NumberOfUnCommittedPages = ((PCHAR)CommitLimitAddress - (PCHAR)UnCommittedAddress) / PAGE_SIZE;

    Segment->Entry.PreviousSize = PreviousSize;
    Segment->Entry.Size = Size;
    Segment->Entry.Flags = HEAP_ENTRY_BUSY;
    Segment->Entry.SegmentIndex = SegmentIndex;
    Segment->Signature = HEAP_SEGMENT_SIGNATURE;
    Segment->Flags = Flags;
    Segment->Heap = Heap;
    Segment->BaseAddress = BaseAddress;
    Segment->LastValidEntry = (PHEAP_ENTRY)((PCHAR)BaseAddress + NumberOfPages * PAGE_SIZE);
    Segment->FirstEntry = FirstEntry;
    Segment->NumberOfPages = NumberOfPages;
    Segment->NumberOfUnCommittedPages = NumberOfUnCommittedPages;
    if (NumberOfUnCommittedPages) {
        RtlpInsertUnCommittedPages(Segment, (ULONG)UnCommittedAddress, NumberOfUnCommittedPages * PAGE_SIZE);
    }
    Heap->Segments[SegmentIndex] = Segment;

    PreviousSize = Segment->Entry.Size;
    FirstEntry->Flags = HEAP_ENTRY_LAST_ENTRY;
    Segment->LastEntryInSegment = FirstEntry;
    FirstEntry->PreviousSize = PreviousSize;
    FirstEntry->SegmentIndex = SegmentIndex;
    RtlpInsertFreeBlock(Heap, (PHEAP_FREE_ENTRY)FirstEntry, (PHEAP_ENTRY)UnCommittedAddress - FirstEntry);

    return TRUE;
}

// Makes room for a block: commits pages of a segment the heap has, or reserves a further segment.
// Address: 0x00148F87
// Status: matching
PHEAP_FREE_ENTRY RtlpExtendHeap(PHEAP Heap, ULONG AllocationSize)
{
    NTSTATUS Status;
    PHEAP_SEGMENT Segment;
    PHEAP_FREE_ENTRY FreeBlock;
    UCHAR SegmentIndex, EmptySegmentIndex;
    ULONG NumberOfPages;
    SIZE_T CommitSize;
    SIZE_T ReserveSize;
    SIZE_T FreeSize;

    NumberOfPages = (AllocationSize + PAGE_SIZE - 1) / PAGE_SIZE;
    FreeSize = NumberOfPages * PAGE_SIZE;

    EmptySegmentIndex = HEAP_MAXIMUM_SEGMENTS;
    for (SegmentIndex = 0; SegmentIndex < HEAP_MAXIMUM_SEGMENTS; SegmentIndex++) {
        Segment = Heap->Segments[SegmentIndex];
        if (Segment) {
            if (NumberOfPages <= Segment->NumberOfUnCommittedPages && FreeSize <= Segment->LargestUnCommittedRange) {
                FreeBlock = RtlpFindAndCommitPages(Heap, Segment, &FreeSize, NULL);
                if (FreeBlock != NULL) {
                    FreeSize = FreeSize >> HEAP_GRANULARITY_SHIFT;
                    FreeBlock = RtlpCoalesceFreeBlocks(Heap, FreeBlock, &FreeSize, FALSE);
                    RtlpInsertFreeBlock(Heap, FreeBlock, FreeSize);
                    return FreeBlock;
                }
            }
        } else if (EmptySegmentIndex == HEAP_MAXIMUM_SEGMENTS) {
            EmptySegmentIndex = SegmentIndex;
        }
    }

    if (EmptySegmentIndex != HEAP_MAXIMUM_SEGMENTS && (Heap->Flags & HEAP_GROWABLE)) {
        Segment = NULL;
        if (AllocationSize + PAGE_SIZE > Heap->SegmentReserve) {
            ReserveSize = AllocationSize + PAGE_SIZE;
        } else {
            ReserveSize = Heap->SegmentReserve;
        }
        AllocationSize += PAGE_SIZE;
        Status = NtAllocateVirtualMemory((PVOID *)&Segment, 0, &ReserveSize, MEM_RESERVE, PAGE_READWRITE);
        while (!NT_SUCCESS(Status) && ReserveSize != AllocationSize) {
            ReserveSize = ReserveSize / 2;
            if (ReserveSize < AllocationSize) {
                ReserveSize = AllocationSize;
            }
            Status = NtAllocateVirtualMemory((PVOID *)&Segment, 0, &ReserveSize, MEM_RESERVE, PAGE_READWRITE);
        }
        if (NT_SUCCESS(Status)) {
            Heap->SegmentReserve += ReserveSize;
            if (AllocationSize > Heap->SegmentCommit) {
                CommitSize = AllocationSize;
            } else {
                CommitSize = Heap->SegmentCommit;
            }
            Status = NtAllocateVirtualMemory((PVOID *)&Segment, 0, &CommitSize, MEM_COMMIT, PAGE_READWRITE);
            if (NT_SUCCESS(Status) &&
                !RtlpInitializeHeapSegment(Heap, Segment, EmptySegmentIndex, 0, Segment,
                                           (PCHAR)Segment + CommitSize, (PCHAR)Segment + ReserveSize)) {
                Status = STATUS_NO_MEMORY;
            }
            if (NT_SUCCESS(Status)) {
                return (PHEAP_FREE_ENTRY)Segment->FirstEntry;
            }
            NtFreeVirtualMemory((PVOID *)&Segment, &ReserveSize, MEM_RELEASE);
        }
    }

    return NULL;
}

// Gives the whole pages of a free block back, and puts what is left at either end into the lists.
// Address: 0x0014910E
// Status: matching
VOID RtlpDeCommitFreeBlock(PHEAP Heap, PHEAP_FREE_ENTRY FreeBlock, ULONG FreeSize)
{
    NTSTATUS Status;
    ULONG DeCommitAddress;
    SIZE_T DeCommitSize;
    USHORT LeadingFreeSize, TrailingFreeSize;
    PHEAP_SEGMENT Segment;
    PHEAP_FREE_ENTRY LeadingFreeBlock, TrailingFreeBlock;
    PHEAP_ENTRY LeadingBusyBlock, TrailingBusyBlock;
    PHEAP_UNCOMMMTTED_RANGE UnCommittedRange;

    if (Heap->CommitRoutine != NULL) {
        RtlpInsertFreeBlock(Heap, FreeBlock, FreeSize);
        return;
    }

    LeadingBusyBlock = NULL;
    Segment = Heap->Segments[FreeBlock->SegmentIndex];
    LeadingFreeBlock = FreeBlock;
    DeCommitAddress = ROUND_UP_TO_POWER2(LeadingFreeBlock, PAGE_SIZE);
    LeadingFreeSize = (USHORT)((PHEAP_ENTRY)DeCommitAddress - (PHEAP_ENTRY)LeadingFreeBlock);
    if (LeadingFreeSize == 1) {
        DeCommitAddress += PAGE_SIZE;
        LeadingFreeSize += PAGE_SIZE >> HEAP_GRANULARITY_SHIFT;
    } else if (LeadingFreeBlock->PreviousSize != 0) {
        if (DeCommitAddress == (ULONG)LeadingFreeBlock) {
            LeadingBusyBlock = (PHEAP_ENTRY)LeadingFreeBlock - LeadingFreeBlock->PreviousSize;
        }
    }

    TrailingBusyBlock = NULL;
    TrailingFreeBlock = (PHEAP_FREE_ENTRY)((PHEAP_ENTRY)FreeBlock + FreeSize);
    DeCommitSize = ROUND_DOWN_TO_POWER2(TrailingFreeBlock, PAGE_SIZE);
    TrailingFreeSize = (USHORT)((PHEAP_ENTRY)TrailingFreeBlock - (PHEAP_ENTRY)DeCommitSize);
    if (TrailingFreeSize == 1) {
        DeCommitSize -= PAGE_SIZE;
        TrailingFreeSize += PAGE_SIZE >> HEAP_GRANULARITY_SHIFT;
    } else if (TrailingFreeSize == 0 && !(FreeBlock->Flags & HEAP_ENTRY_LAST_ENTRY)) {
        TrailingBusyBlock = (PHEAP_ENTRY)TrailingFreeBlock;
    }
    TrailingFreeBlock = (PHEAP_FREE_ENTRY)((PHEAP_ENTRY)TrailingFreeBlock - TrailingFreeSize);

    if (DeCommitSize > DeCommitAddress) {
        DeCommitSize -= DeCommitAddress;
    } else {
        DeCommitSize = 0;
    }

    if (DeCommitSize != 0) {
        UnCommittedRange = RtlpCreateUnCommittedRange(Segment);
        if (UnCommittedRange == NULL) {
            RtlpInsertFreeBlock(Heap, FreeBlock, FreeSize);
            return;
        }
        Status = NtFreeVirtualMemory((PVOID *)&DeCommitAddress, &DeCommitSize, MEM_DECOMMIT);
        RtlpDestroyUnCommittedRange(Segment, UnCommittedRange);
        if (NT_SUCCESS(Status)) {
            RtlpInsertUnCommittedPages(Segment, DeCommitAddress, DeCommitSize);
            Segment->NumberOfUnCommittedPages += DeCommitSize / PAGE_SIZE;

            if (LeadingFreeSize != 0) {
                LeadingFreeBlock->Flags = HEAP_ENTRY_LAST_ENTRY;
                LeadingFreeBlock->Size = LeadingFreeSize;
                Heap->TotalFreeSize += LeadingFreeSize;
                Segment->LastEntryInSegment = (PHEAP_ENTRY)LeadingFreeBlock;
                RtlpInsertFreeBlockDirect(Heap, LeadingFreeBlock, LeadingFreeSize);
            } else if (LeadingBusyBlock != NULL) {
                LeadingBusyBlock->Flags |= HEAP_ENTRY_LAST_ENTRY;
                Segment->LastEntryInSegment = LeadingBusyBlock;
            } else if (Segment->LastEntryInSegment >= (PHEAP_ENTRY)DeCommitAddress &&
                       Segment->LastEntryInSegment < (PHEAP_ENTRY)(DeCommitAddress + DeCommitSize)) {
                Segment->LastEntryInSegment = Segment->FirstEntry;
            }

            if (TrailingFreeSize != 0) {
                TrailingFreeBlock->PreviousSize = 0;
                TrailingFreeBlock->SegmentIndex = Segment->Entry.SegmentIndex;
                TrailingFreeBlock->Flags = 0;
                TrailingFreeBlock->Size = TrailingFreeSize;
                ((PHEAP_ENTRY)TrailingFreeBlock + TrailingFreeSize)->PreviousSize = TrailingFreeSize;
                RtlpInsertFreeBlockDirect(Heap, TrailingFreeBlock, TrailingFreeSize);
                Heap->TotalFreeSize += TrailingFreeSize;
            } else if (TrailingBusyBlock != NULL) {
                TrailingBusyBlock->PreviousSize = 0;
            }
        } else {
            RtlpInsertFreeBlock(Heap, FreeBlock, FreeSize);
        }
    } else {
        RtlpInsertFreeBlock(Heap, FreeBlock, FreeSize);
    }
}

// Makes a heap in memory the caller gives, or in a reservation of its own. The header, the spare
// descriptors of uncommitted ranges and the lock stand at its start, before the first segment's blocks.
// Address: 0x001493B8
// Status: matching
PVOID NTAPI RtlCreateHeap(ULONG Flags, PVOID HeapBase, SIZE_T ReserveSize, SIZE_T CommitSize,
                          PVOID Lock, PRTL_HEAP_PARAMETERS Parameters)
{
    NTSTATUS Status;
    PHEAP Heap = NULL;
    PHEAP_UNCOMMMTTED_RANGE UnCommittedRange, *pp;
    PCHAR NextHeaderByte;
    PLIST_ENTRY FreeListHead;
    ULONG n;
    ULONG SizeOfHeapHeader;
    ULONG SegmentFlags;
    PVOID CommittedBase;
    PVOID UnCommittedAddress;
    MEMORY_BASIC_INFORMATION MemoryInformation;
    RTL_HEAP_PARAMETERS TempParameters;

    Status = STATUS_SUCCESS;
    RtlZeroMemory(&TempParameters, sizeof(TempParameters));
    if (ARGUMENT_PRESENT(Parameters)) {
        __try {
            if (Parameters->Length == sizeof(*Parameters)) {
                RtlMoveMemory(&TempParameters, Parameters, sizeof(*Parameters));
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            Status = GetExceptionCode();
        }

        if (!NT_SUCCESS(Status)) {
            return NULL;
        }
    }
    Parameters = &TempParameters;

    if (NtGlobalFlag & FLG_HEAP_DISABLE_COALESCING) {
        Flags |= HEAP_DISABLE_COALESCE_ON_FREE;
    }

    if (Parameters->SegmentReserve == 0) {
        Parameters->SegmentReserve = MmHeapSegmentReserve;
    }
    if (Parameters->SegmentCommit == 0) {
        Parameters->SegmentCommit = MmHeapSegmentCommit;
    }
    if (Parameters->DeCommitFreeBlockThreshold == 0) {
        Parameters->DeCommitFreeBlockThreshold = MmHeapDeCommitFreeBlockThreshold;
    }
    if (Parameters->DeCommitTotalFreeThreshold == 0) {
        Parameters->DeCommitTotalFreeThreshold = MmHeapDeCommitTotalFreeThreshold;
    }
    if (Parameters->MaximumAllocationSize == 0) {
        Parameters->MaximumAllocationSize = (ULONG)MM_HIGHEST_USER_ADDRESS -
                                            (ULONG)MM_LOWEST_USER_ADDRESS - PAGE_SIZE;
    }
    if (Parameters->VirtualMemoryThreshold == 0 ||
        Parameters->VirtualMemoryThreshold > HEAP_MAXIMUM_BLOCK_SIZE << HEAP_GRANULARITY_SHIFT) {
        Parameters->VirtualMemoryThreshold = HEAP_MAXIMUM_BLOCK_SIZE << HEAP_GRANULARITY_SHIFT;
    }

    if (!ARGUMENT_PRESENT(CommitSize)) {
        CommitSize = PAGE_SIZE;
        if (!ARGUMENT_PRESENT(ReserveSize)) {
            ReserveSize = 64 * PAGE_SIZE;
        } else {
            ReserveSize = ROUND_UP_TO_POWER2(ReserveSize, PAGE_SIZE);
        }
    } else {
        CommitSize = ROUND_UP_TO_POWER2(CommitSize, PAGE_SIZE);
        if (!ARGUMENT_PRESENT(ReserveSize)) {
            ReserveSize = ROUND_UP_TO_POWER2(CommitSize, 16 * PAGE_SIZE);
        } else {
            ReserveSize = ROUND_UP_TO_POWER2(ReserveSize, PAGE_SIZE);
        }
    }

    SizeOfHeapHeader = sizeof(HEAP);
    if (!(Flags & HEAP_NO_SERIALIZE)) {
        if (ARGUMENT_PRESENT(Lock)) {
            Flags |= HEAP_LOCK_USER_ALLOCATED;
        } else {
            SizeOfHeapHeader += sizeof(HEAP_LOCK);
            Lock = (PVOID)-1;
        }
    } else if (ARGUMENT_PRESENT(Lock)) {
        return NULL;
    }

    if (ARGUMENT_PRESENT(HeapBase)) {
        if (Parameters->CommitRoutine != NULL) {
            if (Parameters->InitialCommit == 0 ||
                Parameters->InitialReserve == 0 ||
                Parameters->InitialCommit > Parameters->InitialReserve ||
                (Flags & HEAP_GROWABLE)) {
                return NULL;
            }

            CommittedBase = HeapBase;
            UnCommittedAddress = (PCHAR)HeapBase + Parameters->InitialCommit;
            ReserveSize = Parameters->InitialReserve;
            RtlZeroMemory(CommittedBase, PAGE_SIZE);
        } else {
            Status = NtQueryVirtualMemory(HeapBase, &MemoryInformation);
            if (!NT_SUCCESS(Status)) {
                return NULL;
            }
            if (MemoryInformation.BaseAddress != HeapBase) {
                return NULL;
            }
            if (MemoryInformation.State == MEM_FREE) {
                return NULL;
            }

            CommittedBase = MemoryInformation.BaseAddress;
            if (MemoryInformation.State == MEM_COMMIT) {
                RtlZeroMemory(CommittedBase, PAGE_SIZE);
                CommitSize = MemoryInformation.RegionSize;
                UnCommittedAddress = (PCHAR)CommittedBase + CommitSize;
                Status = NtQueryVirtualMemory(UnCommittedAddress, &MemoryInformation);
                ReserveSize = CommitSize;
                if (NT_SUCCESS(Status) && MemoryInformation.State == MEM_RESERVE) {
                    ReserveSize += MemoryInformation.RegionSize;
                }
            } else {
                CommitSize = PAGE_SIZE;
                UnCommittedAddress = CommittedBase;
            }
        }

        SegmentFlags = HEAP_SEGMENT_USER_ALLOCATED;
        Heap = (PHEAP)HeapBase;
    } else {
        if (Parameters->CommitRoutine != NULL) {
            return NULL;
        }

        Status = NtAllocateVirtualMemory((PVOID *)&Heap, 0, &ReserveSize, MEM_RESERVE, PAGE_READWRITE);
        if (!NT_SUCCESS(Status)) {
            return NULL;
        }
        SegmentFlags = 0;
        if (!ARGUMENT_PRESENT(CommitSize)) {
            CommitSize = PAGE_SIZE;
        }
        CommittedBase = Heap;
        UnCommittedAddress = Heap;
    }

    if (CommittedBase == UnCommittedAddress) {
        Status = NtAllocateVirtualMemory(&CommittedBase, 0, &CommitSize, MEM_COMMIT, PAGE_READWRITE);
        if (!NT_SUCCESS(Status)) {
            if (!ARGUMENT_PRESENT(HeapBase)) {
                NtFreeVirtualMemory((PVOID *)&Heap, &ReserveSize, MEM_RELEASE);
            }
            return NULL;
        }
        UnCommittedAddress = (PCHAR)UnCommittedAddress + CommitSize;
    }

    UnCommittedRange = (PHEAP_UNCOMMMTTED_RANGE)ROUND_UP_TO_POWER2(Heap + 1, sizeof(ULONGLONG));
    SizeOfHeapHeader += HEAP_NUMBER_OF_UCR_ENTRIES * sizeof(*UnCommittedRange);
    pp = &Heap->UnusedUnCommittedRanges;
    n = HEAP_NUMBER_OF_UCR_ENTRIES;
    while (n--) {
        *pp = UnCommittedRange;
        pp = &UnCommittedRange->Next;
        UnCommittedRange += 1;
    }
    // What else the header holds follows the descriptors
    NextHeaderByte = (PCHAR)UnCommittedRange;
    *pp = NULL;

    if (NtGlobalFlag & FLG_HEAP_ENABLE_TAGGING) {
        Heap->PseudoTagEntries = (PHEAP_PSEUDO_TAG_ENTRY)ROUND_UP_TO_POWER2(NextHeaderByte, sizeof(ULONGLONG));
        SizeOfHeapHeader += (HEAP_MAXIMUM_FREELISTS + 1) * sizeof(HEAP_PSEUDO_TAG_ENTRY);
        NextHeaderByte = (PCHAR)(Heap->PseudoTagEntries + HEAP_MAXIMUM_FREELISTS + 1);
    }

    SizeOfHeapHeader = ROUND_UP_TO_POWER2(SizeOfHeapHeader, HEAP_GRANULARITY);
    Heap->Entry.Size = (USHORT)(SizeOfHeapHeader >> HEAP_GRANULARITY_SHIFT);
    Heap->Entry.Flags = HEAP_ENTRY_BUSY;
    Heap->Signature = HEAP_SIGNATURE;
    Heap->Flags = Flags;
    Heap->ForceFlags = Flags & HEAP_FORCE_FLAGS;
    Heap->FreeListsInUseTerminate = 0xFFFF;
    Heap->HeaderValidateLength = (USHORT)(NextHeaderByte - (PCHAR)Heap);
    Heap->HeaderValidateCopy = NULL;

    FreeListHead = &Heap->FreeLists[0];
    n = HEAP_MAXIMUM_FREELISTS;
    while (n--) {
        InitializeListHead(FreeListHead);
        FreeListHead++;
    }
    InitializeListHead(&Heap->VirtualAllocdBlocks);

    if (Lock == (PVOID)-1) {
        Lock = NextHeaderByte;
        RtlInitializeCriticalSection(&((PHEAP_LOCK)Lock)->Lock.CriticalSection);
    }
    Heap->LockVariable = (PHEAP_LOCK)Lock;

    if (!RtlpInitializeHeapSegment(Heap, (PHEAP_SEGMENT)((PCHAR)Heap + SizeOfHeapHeader), 0, SegmentFlags,
                                   CommittedBase, UnCommittedAddress, (PCHAR)CommittedBase + ReserveSize)) {
        return NULL;
    }

    Heap->ProcessHeapsListIndex = 0;
    Heap->SegmentReserve = Parameters->SegmentReserve;
    Heap->SegmentCommit = Parameters->SegmentCommit;
    Heap->DeCommitFreeBlockThreshold = Parameters->DeCommitFreeBlockThreshold >> HEAP_GRANULARITY_SHIFT;
    Heap->DeCommitTotalFreeThreshold = Parameters->DeCommitTotalFreeThreshold >> HEAP_GRANULARITY_SHIFT;
    Heap->MaximumAllocationSize = Parameters->MaximumAllocationSize;
    Heap->VirtualMemoryThreshold = ROUND_UP_TO_POWER2(Parameters->VirtualMemoryThreshold, HEAP_GRANULARITY) >>
                                   HEAP_GRANULARITY_SHIFT;
    Heap->CommitRoutine = Parameters->CommitRoutine;

    if (Flags & HEAP_CREATE_ALIGN_16) {
        Heap->AlignRound = 15 + sizeof(HEAP_ENTRY);
        Heap->AlignMask = (ULONG)~15;
    } else {
        Heap->AlignRound = HEAP_GRANULARITY - 1 + sizeof(HEAP_ENTRY);
        Heap->AlignMask = (ULONG)~(HEAP_GRANULARITY - 1);
    }

    return Heap;
}

// A block without extra stuff: from the list of its size, the next list in use, list 0, pages
// committed for it, or as a virtual allocation of its own.
// Address: 0x001497DC
// Symbol: _RtlAllocateHeap@12
// Status: matching
PVOID NTAPI RtlAllocateHeap(PVOID HeapHandle, ULONG Flags, ULONG Size)
{
    PHEAP Heap = (PHEAP)HeapHandle;
    PHEAP_ENTRY BusyBlock;
    PHEAP_FREE_ENTRY FreeBlock, SplitBlock, SplitBlock2;
    PHEAP_SEGMENT Segment;
    PHEAP_VIRTUAL_ALLOC_ENTRY VirtualAllocBlock;
    PLIST_ENTRY FreeListHead, Next;
    ULONG AllocationSize, AllocationIndex, FreeSize;
    ULONG InUseIndex, FreeListsInUseUlong;
    PULONG FreeListsInUse;
    UCHAR FreeFlags;
    PVOID ReturnValue;
    NTSTATUS Status;
    EXCEPTION_RECORD ExceptionRecord;
    BOOLEAN LockAcquired = FALSE;

    Flags |= Heap->ForceFlags;
    AllocationSize = ROUND_UP_TO_POWER2((Size ? Size : 1) + sizeof(HEAP_ENTRY), HEAP_GRANULARITY);
    AllocationIndex = AllocationSize >> HEAP_GRANULARITY_SHIFT;

    __try {
        if (!(Flags & HEAP_NO_SERIALIZE)) {
            RtlEnterCriticalSection(&Heap->LockVariable->Lock.CriticalSection);
            LockAcquired = TRUE;
        }

        if (AllocationIndex < HEAP_MAXIMUM_FREELISTS) {
            FreeListHead = &Heap->FreeLists[AllocationIndex];
            if (!IsListEmpty(FreeListHead)) {
                FreeBlock = CONTAINING_RECORD(FreeListHead->Blink, HEAP_FREE_ENTRY, FreeList);
                FreeFlags = FreeBlock->Flags;
                RtlpFastRemoveDedicatedFreeBlock(Heap, FreeBlock);
                Heap->TotalFreeSize -= AllocationIndex;

                BusyBlock = (PHEAP_ENTRY)FreeBlock;
                BusyBlock->Flags = HEAP_ENTRY_BUSY | (FreeFlags & HEAP_ENTRY_LAST_ENTRY);
                BusyBlock->UnusedBytes = (UCHAR)(AllocationSize - Size);
                BusyBlock->SmallTagIndex = 0;
            } else {
                // The first list in use of a larger size, by the bitmap
                InUseIndex = AllocationIndex >> 5;
                FreeListsInUse = &Heap->u.FreeListsInUseUlong[InUseIndex];
                FreeListsInUseUlong = *FreeListsInUse++ & ~((1 << (AllocationIndex & 0x1F)) - 1);

                switch (InUseIndex) {
                case 0:
                    if (FreeListsInUseUlong) {
                        FreeListHead = &Heap->FreeLists[0];
                        break;
                    }
                    FreeListsInUseUlong = *FreeListsInUse++;

                case 1:
                    if (FreeListsInUseUlong) {
                        FreeListHead = &Heap->FreeLists[32];
                        break;
                    }
                    FreeListsInUseUlong = *FreeListsInUse++;

                case 2:
                    if (FreeListsInUseUlong) {
                        FreeListHead = &Heap->FreeLists[64];
                        break;
                    }
                    FreeListsInUseUlong = *FreeListsInUse++;

                case 3:
                    if (FreeListsInUseUlong) {
                        FreeListHead = &Heap->FreeLists[96];
                        break;
                    }

                default:
                    goto LookInNonDedicatedList;
                }

                FreeListHead += RtlFindFirstSetRightMember(FreeListsInUseUlong);
                FreeBlock = CONTAINING_RECORD(FreeListHead->Blink, HEAP_FREE_ENTRY, FreeList);
                RtlpFastRemoveDedicatedFreeBlock(Heap, FreeBlock);

SplitFreeBlock:
                FreeFlags = FreeBlock->Flags;
                Heap->TotalFreeSize -= FreeBlock->Size;

                BusyBlock = (PHEAP_ENTRY)FreeBlock;
                BusyBlock->Flags = HEAP_ENTRY_BUSY;
                FreeSize = BusyBlock->Size - AllocationIndex;
                BusyBlock->Size = (USHORT)AllocationIndex;
                BusyBlock->UnusedBytes = (UCHAR)(AllocationSize - Size);
                BusyBlock->SmallTagIndex = 0;

                if (FreeSize != 0) {
                    if (FreeSize == 1) {
                        BusyBlock->Size += 1;
                        BusyBlock->UnusedBytes += sizeof(HEAP_ENTRY);
                    } else {
                        SplitBlock = (PHEAP_FREE_ENTRY)(BusyBlock + AllocationIndex);
                        SplitBlock->Flags = FreeFlags;
                        SplitBlock->PreviousSize = (USHORT)AllocationIndex;
                        SplitBlock->SegmentIndex = BusyBlock->SegmentIndex;
                        SplitBlock->Size = (USHORT)FreeSize;

                        if (FreeFlags & HEAP_ENTRY_LAST_ENTRY) {
                            RtlpFastInsertFreeBlockDirect(Heap, SplitBlock, (USHORT)FreeSize);
                            Heap->TotalFreeSize += FreeSize;
                        } else {
                            SplitBlock2 = (PHEAP_FREE_ENTRY)((PHEAP_ENTRY)SplitBlock + FreeSize);
                            if (SplitBlock2->Flags & HEAP_ENTRY_BUSY) {
                                SplitBlock2->PreviousSize = (USHORT)FreeSize;
                                RtlpFastInsertFreeBlockDirect(Heap, SplitBlock, (USHORT)FreeSize);
                                Heap->TotalFreeSize += FreeSize;
                            } else {
                                SplitBlock->Flags = SplitBlock2->Flags;
                                RtlpFastRemoveFreeBlock(Heap, SplitBlock2);
                                Heap->TotalFreeSize -= SplitBlock2->Size;
                                FreeSize += SplitBlock2->Size;

                                if (FreeSize <= HEAP_MAXIMUM_BLOCK_SIZE) {
                                    SplitBlock->Size = (USHORT)FreeSize;
                                    if (!(SplitBlock->Flags & HEAP_ENTRY_LAST_ENTRY)) {
                                        ((PHEAP_ENTRY)SplitBlock + FreeSize)->PreviousSize = (USHORT)FreeSize;
                                    }
                                    RtlpFastInsertFreeBlockDirect(Heap, SplitBlock, (USHORT)FreeSize);
                                    Heap->TotalFreeSize += FreeSize;
                                } else {
                                    RtlpInsertFreeBlock(Heap, SplitBlock, FreeSize);
                                }
                            }
                        }

                        FreeFlags = 0;
                        if (SplitBlock->Flags & HEAP_ENTRY_LAST_ENTRY) {
                            Segment = Heap->Segments[SplitBlock->SegmentIndex];
                            Segment->LastEntryInSegment = (PHEAP_ENTRY)SplitBlock;
                        }
                    }
                }

                if (FreeFlags & HEAP_ENTRY_LAST_ENTRY) {
                    BusyBlock->Flags |= HEAP_ENTRY_LAST_ENTRY;
                }
            }

            ReturnValue = BusyBlock + 1;
            if (LockAcquired) {
                RtlLeaveCriticalSection(&Heap->LockVariable->Lock.CriticalSection);
                LockAcquired = FALSE;
            }
            if (Flags & HEAP_ZERO_MEMORY) {
                RtlZeroMemory(ReturnValue, Size);
            }
            __leave;
        } else if (AllocationIndex <= Heap->VirtualMemoryThreshold) {
LookInNonDedicatedList:
            // List 0 is in the order of size: its last block says whether any block is large enough
            FreeListHead = &Heap->FreeLists[0];
            Next = FreeListHead->Blink;
            if (FreeListHead != Next) {
                FreeBlock = CONTAINING_RECORD(Next, HEAP_FREE_ENTRY, FreeList);
                if (FreeBlock->Size >= AllocationIndex) {
                    Next = FreeListHead->Flink;
                    while (FreeListHead != Next) {
                        FreeBlock = CONTAINING_RECORD(Next, HEAP_FREE_ENTRY, FreeList);
                        if (FreeBlock->Size >= AllocationIndex) {
                            RtlpFastRemoveNonDedicatedFreeBlock(Heap, FreeBlock);
                            goto SplitFreeBlock;
                        }
                        Next = Next->Flink;
                    }
                }
            }

            FreeBlock = RtlpExtendHeap(Heap, AllocationSize);
            if (FreeBlock != NULL) {
                RtlpFastRemoveNonDedicatedFreeBlock(Heap, FreeBlock);
                goto SplitFreeBlock;
            }
            Status = STATUS_NO_MEMORY;
        } else if (Heap->Flags & HEAP_GROWABLE) {
            // A very large block is an allocation of its own
            VirtualAllocBlock = NULL;
            AllocationSize += FIELD_OFFSET(HEAP_VIRTUAL_ALLOC_ENTRY, BusyBlock);
            Status = NtAllocateVirtualMemory((PVOID *)&VirtualAllocBlock, 0, &AllocationSize,
                                             MEM_COMMIT | ((Flags & HEAP_ZERO_MEMORY) ? 0 : MEM_NOZERO),
                                             PAGE_READWRITE);
            if (NT_SUCCESS(Status)) {
                RtlZeroMemory(VirtualAllocBlock, sizeof(*VirtualAllocBlock));
                VirtualAllocBlock->BusyBlock.Size = (USHORT)(AllocationSize - Size);
                VirtualAllocBlock->BusyBlock.Flags = HEAP_ENTRY_VIRTUAL_ALLOC | HEAP_ENTRY_EXTRA_PRESENT |
                                                     HEAP_ENTRY_BUSY;
                VirtualAllocBlock->CommitSize = AllocationSize;
                VirtualAllocBlock->ReserveSize = AllocationSize;
                InsertTailList(&Heap->VirtualAllocdBlocks, &VirtualAllocBlock->Entry);

                ReturnValue = VirtualAllocBlock + 1;
                __leave;
            }
        } else {
            Status = STATUS_BUFFER_TOO_SMALL;
        }

        if (Flags & HEAP_GENERATE_EXCEPTIONS) {
            ExceptionRecord.ExceptionCode = STATUS_NO_MEMORY;
            ExceptionRecord.ExceptionRecord = NULL;
            ExceptionRecord.NumberParameters = 1;
            ExceptionRecord.ExceptionFlags = 0;
            ExceptionRecord.ExceptionInformation[0] = AllocationSize;
            RtlRaiseException(&ExceptionRecord);
        }
        ReturnValue = NULL;
    } __finally {
        if (LockAcquired) {
            RtlLeaveCriticalSection(&Heap->LockVariable->Lock.CriticalSection);
        }
    }

    return ReturnValue;
}

// The allocation with everything: the heap's alignment, the user's flags and the extra stuff behind
// the block.
// Not in the image: the linker drops it, as nothing calls it. It is in xapilib's heap.obj.
PVOID NTAPI RtlAllocateHeapSlowly(PVOID HeapHandle, ULONG Flags, ULONG Size)
{
    PHEAP Heap = (PHEAP)HeapHandle;
    PHEAP_ENTRY BusyBlock;
    PHEAP_FREE_ENTRY FreeBlock, SplitBlock, SplitBlock2;
    PHEAP_SEGMENT Segment;
    PHEAP_VIRTUAL_ALLOC_ENTRY VirtualAllocBlock;
    PHEAP_ENTRY_EXTRA ExtraStuff;
    PLIST_ENTRY FreeListHead, Next;
    ULONG AllocationSize, AllocationIndex, FreeSize;
    ULONG FreeListsInUseUlong;
    PULONG FreeListsInUse;
    UCHAR FreeFlags, EntryFlags;
    NTSTATUS Status;
    EXCEPTION_RECORD ExceptionRecord;
    BOOLEAN LockAcquired = FALSE;
    PVOID ReturnValue = NULL;
    ULONG ZeroSize = 0;

    if (Size > MAXLONG) {
        return NULL;
    }

    AllocationSize = ((Size ? Size : 1) + Heap->AlignRound) & Heap->AlignMask;
    EntryFlags = (UCHAR)(HEAP_ENTRY_BUSY | ((Flags & HEAP_SETTABLE_USER_FLAGS) >> 4));
    if ((Flags & HEAP_NEED_EXTRA_FLAGS) || Heap->PseudoTagEntries != NULL) {
        EntryFlags |= HEAP_ENTRY_EXTRA_PRESENT;
        AllocationSize += sizeof(HEAP_ENTRY_EXTRA);
    }
    AllocationIndex = AllocationSize >> HEAP_GRANULARITY_SHIFT;

    __try {
        if (!(Flags & HEAP_NO_SERIALIZE)) {
            RtlEnterCriticalSection(&Heap->LockVariable->Lock.CriticalSection);
            LockAcquired = TRUE;
        }

        __try {
            if (AllocationIndex < HEAP_MAXIMUM_FREELISTS) {
                FreeListHead = &Heap->FreeLists[AllocationIndex];
                if (!IsListEmpty(FreeListHead)) {
                    FreeBlock = CONTAINING_RECORD(FreeListHead->Flink, HEAP_FREE_ENTRY, FreeList);
                    FreeFlags = FreeBlock->Flags;
                    RtlpRemoveFreeBlock(Heap, FreeBlock);
                    Heap->TotalFreeSize -= AllocationIndex;

                    BusyBlock = (PHEAP_ENTRY)FreeBlock;
                    BusyBlock->Flags = EntryFlags | (FreeFlags & HEAP_ENTRY_LAST_ENTRY);
                    BusyBlock->UnusedBytes = (UCHAR)(AllocationSize - Size);
                } else {
                    // The first list in use of a larger size, by the bitmap
                    if (AllocationIndex < 32) {
                        FreeListsInUse = &Heap->u.FreeListsInUseUlong[0];
                        FreeListsInUseUlong = *FreeListsInUse++ >> (AllocationIndex & 0x1F);
                        if (FreeListsInUseUlong) {
                            FreeListHead += RtlFindFirstSetRightMember(FreeListsInUseUlong);
                        } else {
                            FreeListsInUseUlong = *FreeListsInUse++;
                            if (FreeListsInUseUlong) {
                                FreeListHead += 32 - (AllocationIndex & 0x1F) +
                                                RtlFindFirstSetRightMember(FreeListsInUseUlong);
                            } else {
                                FreeListsInUseUlong = *FreeListsInUse++;
                                if (FreeListsInUseUlong) {
                                    FreeListHead += 64 - (AllocationIndex & 0x1F) +
                                                    RtlFindFirstSetRightMember(FreeListsInUseUlong);
                                } else {
                                    FreeListsInUseUlong = *FreeListsInUse++;
                                    if (FreeListsInUseUlong) {
                                        FreeListHead += 96 - (AllocationIndex & 0x1F) +
                                                        RtlFindFirstSetRightMember(FreeListsInUseUlong);
                                    } else {
                                        goto LookInNonDedicatedList;
                                    }
                                }
                            }
                        }
                    } else if (AllocationIndex < 64) {
                        FreeListsInUse = &Heap->u.FreeListsInUseUlong[1];
                        FreeListsInUseUlong = *FreeListsInUse++ >> (AllocationIndex & 0x1F);
                        if (FreeListsInUseUlong) {
                            FreeListHead += RtlFindFirstSetRightMember(FreeListsInUseUlong);
                        } else {
                            FreeListsInUseUlong = *FreeListsInUse++;
                            if (FreeListsInUseUlong) {
                                FreeListHead += 32 - (AllocationIndex & 0x1F) +
                                                RtlFindFirstSetRightMember(FreeListsInUseUlong);
                            } else {
                                FreeListsInUseUlong = *FreeListsInUse++;
                                if (FreeListsInUseUlong) {
                                    FreeListHead += 64 - (AllocationIndex & 0x1F) +
                                                    RtlFindFirstSetRightMember(FreeListsInUseUlong);
                                } else {
                                    goto LookInNonDedicatedList;
                                }
                            }
                        }
                    } else if (AllocationIndex < 96) {
                        FreeListsInUse = &Heap->u.FreeListsInUseUlong[2];
                        FreeListsInUseUlong = *FreeListsInUse++ >> (AllocationIndex & 0x1F);
                        if (FreeListsInUseUlong) {
                            FreeListHead += RtlFindFirstSetRightMember(FreeListsInUseUlong);
                        } else {
                            FreeListsInUseUlong = *FreeListsInUse++;
                            if (FreeListsInUseUlong) {
                                FreeListHead += 32 - (AllocationIndex & 0x1F) +
                                                RtlFindFirstSetRightMember(FreeListsInUseUlong);
                            } else {
                                goto LookInNonDedicatedList;
                            }
                        }
                    } else {
                        FreeListsInUse = &Heap->u.FreeListsInUseUlong[3];
                        FreeListsInUseUlong = *FreeListsInUse++ >> (AllocationIndex & 0x1F);
                        if (FreeListsInUseUlong) {
                            FreeListHead += RtlFindFirstSetRightMember(FreeListsInUseUlong);
                        } else {
                            goto LookInNonDedicatedList;
                        }
                    }
                    FreeBlock = CONTAINING_RECORD(FreeListHead->Flink, HEAP_FREE_ENTRY, FreeList);

SplitFreeBlock:
                    FreeFlags = FreeBlock->Flags;
                    RtlpRemoveFreeBlock(Heap, FreeBlock);
                    Heap->TotalFreeSize -= FreeBlock->Size;

                    BusyBlock = (PHEAP_ENTRY)FreeBlock;
                    BusyBlock->Flags = EntryFlags;
                    FreeSize = BusyBlock->Size - AllocationIndex;
                    BusyBlock->Size = (USHORT)AllocationIndex;
                    BusyBlock->UnusedBytes = (UCHAR)(AllocationSize - Size);

                    if (FreeSize != 0) {
                        if (FreeSize == 1) {
                            BusyBlock->Size += 1;
                            BusyBlock->UnusedBytes += sizeof(HEAP_ENTRY);
                        } else {
                            SplitBlock = (PHEAP_FREE_ENTRY)(BusyBlock + AllocationIndex);
                            SplitBlock->Flags = FreeFlags;
                            SplitBlock->PreviousSize = (USHORT)AllocationIndex;
                            SplitBlock->SegmentIndex = BusyBlock->SegmentIndex;
                            SplitBlock->Size = (USHORT)FreeSize;

                            if (FreeFlags & HEAP_ENTRY_LAST_ENTRY) {
                                RtlpInsertFreeBlockDirect(Heap, SplitBlock, (USHORT)FreeSize);
                                Heap->TotalFreeSize += FreeSize;
                            } else {
                                SplitBlock2 = (PHEAP_FREE_ENTRY)((PHEAP_ENTRY)SplitBlock + FreeSize);
                                if (SplitBlock2->Flags & HEAP_ENTRY_BUSY) {
                                    SplitBlock2->PreviousSize = (USHORT)FreeSize;
                                    RtlpInsertFreeBlockDirect(Heap, SplitBlock, (USHORT)FreeSize);
                                    Heap->TotalFreeSize += FreeSize;
                                } else {
                                    SplitBlock->Flags = SplitBlock2->Flags;
                                    RtlpRemoveFreeBlock(Heap, SplitBlock2);
                                    Heap->TotalFreeSize -= SplitBlock2->Size;
                                    FreeSize += SplitBlock2->Size;

                                    if (FreeSize <= HEAP_MAXIMUM_BLOCK_SIZE) {
                                        SplitBlock->Size = (USHORT)FreeSize;
                                        if (!(SplitBlock->Flags & HEAP_ENTRY_LAST_ENTRY)) {
                                            ((PHEAP_ENTRY)SplitBlock + FreeSize)->PreviousSize = (USHORT)FreeSize;
                                        }
                                        RtlpInsertFreeBlockDirect(Heap, SplitBlock, (USHORT)FreeSize);
                                        Heap->TotalFreeSize += FreeSize;
                                    } else {
                                        RtlpInsertFreeBlock(Heap, SplitBlock, FreeSize);
                                    }
                                }
                            }

                            FreeFlags = 0;
                            if (SplitBlock->Flags & HEAP_ENTRY_LAST_ENTRY) {
                                Segment = Heap->Segments[SplitBlock->SegmentIndex];
                                Segment->LastEntryInSegment = (PHEAP_ENTRY)SplitBlock;
                            }
                        }
                    }

                    if (FreeFlags & HEAP_ENTRY_LAST_ENTRY) {
                        BusyBlock->Flags |= HEAP_ENTRY_LAST_ENTRY;
                    }
                }

                ReturnValue = BusyBlock + 1;
                if (Flags & HEAP_ZERO_MEMORY) {
                    ZeroSize = Size;
                }
                BusyBlock->SmallTagIndex = 0;
                if (BusyBlock->Flags & HEAP_ENTRY_EXTRA_PRESENT) {
                    ExtraStuff = (PHEAP_ENTRY_EXTRA)RtlpGetExtraStuffPointer(BusyBlock);
                    RtlZeroMemory(ExtraStuff, sizeof(*ExtraStuff));
                }
                __leave;
            } else if (AllocationIndex <= Heap->VirtualMemoryThreshold) {
LookInNonDedicatedList:
                FreeListHead = &Heap->FreeLists[0];
                Next = FreeListHead->Flink;
                while (FreeListHead != Next) {
                    FreeBlock = CONTAINING_RECORD(Next, HEAP_FREE_ENTRY, FreeList);
                    if (FreeBlock->Size >= AllocationIndex) {
                        goto SplitFreeBlock;
                    }
                    Next = Next->Flink;
                }

                FreeBlock = RtlpExtendHeap(Heap, AllocationSize);
                if (FreeBlock != NULL) {
                    goto SplitFreeBlock;
                }
                Status = STATUS_NO_MEMORY;
            } else if (Heap->Flags & HEAP_GROWABLE) {
                VirtualAllocBlock = NULL;
                AllocationSize += FIELD_OFFSET(HEAP_VIRTUAL_ALLOC_ENTRY, BusyBlock);
                Status = NtAllocateVirtualMemory((PVOID *)&VirtualAllocBlock, 0, &AllocationSize,
                                                 MEM_COMMIT, PAGE_READWRITE);
                if (NT_SUCCESS(Status)) {
                    VirtualAllocBlock->BusyBlock.Size = (USHORT)(AllocationSize - Size);
                    VirtualAllocBlock->BusyBlock.Flags = EntryFlags | HEAP_ENTRY_VIRTUAL_ALLOC |
                                                         HEAP_ENTRY_EXTRA_PRESENT;
                    VirtualAllocBlock->CommitSize = AllocationSize;
                    VirtualAllocBlock->ReserveSize = AllocationSize;
                    InsertTailList(&Heap->VirtualAllocdBlocks, &VirtualAllocBlock->Entry);

                    ReturnValue = VirtualAllocBlock + 1;
                    __leave;
                }
            } else {
                Status = STATUS_BUFFER_TOO_SMALL;
            }

            if (Flags & HEAP_GENERATE_EXCEPTIONS) {
                ExceptionRecord.ExceptionCode = STATUS_NO_MEMORY;
                ExceptionRecord.ExceptionRecord = NULL;
                ExceptionRecord.NumberParameters = 1;
                ExceptionRecord.ExceptionFlags = 0;
                ExceptionRecord.ExceptionInformation[0] = AllocationSize;
                RtlRaiseException(&ExceptionRecord);
            }
        } __except (GetExceptionCode() == STATUS_NO_MEMORY ? EXCEPTION_CONTINUE_SEARCH
                                                           : EXCEPTION_EXECUTE_HANDLER) {
        }

        if (ZeroSize != 0) {
            RtlZeroMemory(ReturnValue, ZeroSize);
        }
    } __finally {
        if (LockAcquired) {
            RtlLeaveCriticalSection(&Heap->LockVariable->Lock.CriticalSection);
        }
    }

    return ReturnValue;
}

// Joins the block with its free neighbours and lists it, or gives its pages back.
// Address: 0x00149F5E
// Symbol: _RtlFreeHeap@12
// Status: matching
BOOLEAN NTAPI RtlFreeHeap(PVOID HeapHandle, ULONG Flags, PVOID BaseAddress)
{
    PHEAP Heap = (PHEAP)HeapHandle;
    PHEAP_ENTRY BusyBlock;
    PHEAP_VIRTUAL_ALLOC_ENTRY VirtualAllocBlock;
    ULONG FreeSize;
    NTSTATUS Status;
    BOOLEAN LockAcquired = FALSE;
    BOOLEAN ReturnValue = TRUE;

    if (BaseAddress == NULL) {
        return TRUE;
    }

    Flags |= Heap->ForceFlags;
    BusyBlock = (PHEAP_ENTRY)BaseAddress - 1;

    __try {
        if (!(Flags & HEAP_NO_SERIALIZE)) {
            RtlEnterCriticalSection(&Heap->LockVariable->Lock.CriticalSection);
            LockAcquired = TRUE;
        }

        if (!(BusyBlock->Flags & HEAP_ENTRY_VIRTUAL_ALLOC)) {
            FreeSize = BusyBlock->Size;
            BusyBlock = (PHEAP_ENTRY)RtlpCoalesceFreeBlocks(Heap, (PHEAP_FREE_ENTRY)BusyBlock, &FreeSize, FALSE);
            if (FreeSize < HEAP_MAXIMUM_FREELISTS) {
                RtlpFastInsertDedicatedFreeBlockDirect(Heap, (PHEAP_FREE_ENTRY)BusyBlock, (USHORT)FreeSize);
                Heap->TotalFreeSize += FreeSize;
            } else if (FreeSize >= Heap->DeCommitFreeBlockThreshold &&
                       Heap->TotalFreeSize + FreeSize >= Heap->DeCommitTotalFreeThreshold) {
                RtlpDeCommitFreeBlock(Heap, (PHEAP_FREE_ENTRY)BusyBlock, FreeSize);
            } else if (FreeSize <= HEAP_MAXIMUM_BLOCK_SIZE) {
                RtlpFastInsertNonDedicatedFreeBlockDirect(Heap, (PHEAP_FREE_ENTRY)BusyBlock, (USHORT)FreeSize);
                Heap->TotalFreeSize += FreeSize;
            } else {
                RtlpInsertFreeBlock(Heap, (PHEAP_FREE_ENTRY)BusyBlock, FreeSize);
            }
        } else {
            VirtualAllocBlock = CONTAINING_RECORD(BusyBlock, HEAP_VIRTUAL_ALLOC_ENTRY, BusyBlock);
            RemoveEntryList(&VirtualAllocBlock->Entry);

            // The pages are given back without the lock
            if (LockAcquired) {
                RtlLeaveCriticalSection(&Heap->LockVariable->Lock.CriticalSection);
                LockAcquired = FALSE;
            }

            FreeSize = 0;
            Status = NtFreeVirtualMemory((PVOID *)&VirtualAllocBlock, &FreeSize, MEM_RELEASE);
            if (!NT_SUCCESS(Status)) {
                ReturnValue = FALSE;
            }
        }
    } __finally {
        if (LockAcquired) {
            RtlLeaveCriticalSection(&Heap->LockVariable->Lock.CriticalSection);
        }
    }

    return ReturnValue;
}

// The same for a pointer that may not be a block of the heap at all.
// Not in the image: the linker drops it, as nothing calls it. It is in xapilib's heap.obj.
BOOLEAN NTAPI RtlFreeHeapSlowly(PVOID HeapHandle, ULONG Flags, PVOID BaseAddress)
{
    PHEAP Heap = (PHEAP)HeapHandle;
    PHEAP_ENTRY BusyBlock;
    PHEAP_VIRTUAL_ALLOC_ENTRY VirtualAllocBlock;
    ULONG FreeSize;
    NTSTATUS Status;
    BOOLEAN LockAcquired = FALSE;
    BOOLEAN Result = FALSE;

    __try {
        if (!(Flags & HEAP_NO_SERIALIZE)) {
            RtlEnterCriticalSection(&Heap->LockVariable->Lock.CriticalSection);
            LockAcquired = TRUE;
        }

        __try {
            BusyBlock = (PHEAP_ENTRY)BaseAddress - 1;
            if ((BusyBlock->Flags & HEAP_ENTRY_BUSY) &&
                !((ULONG_PTR)BaseAddress & 7) &&
                BusyBlock->SegmentIndex < HEAP_MAXIMUM_SEGMENTS) {
                if (BusyBlock->Flags & HEAP_ENTRY_VIRTUAL_ALLOC) {
                    VirtualAllocBlock = CONTAINING_RECORD(BusyBlock, HEAP_VIRTUAL_ALLOC_ENTRY, BusyBlock);
                    RemoveEntryList(&VirtualAllocBlock->Entry);
                    FreeSize = 0;
                    Status = NtFreeVirtualMemory((PVOID *)&VirtualAllocBlock, &FreeSize, MEM_RELEASE);
                    if (NT_SUCCESS(Status)) {
                        Result = TRUE;
                    }
                } else {
                    FreeSize = BusyBlock->Size;
                    BusyBlock = (PHEAP_ENTRY)RtlpCoalesceFreeBlocks(Heap, (PHEAP_FREE_ENTRY)BusyBlock, &FreeSize, FALSE);
                    if (FreeSize >= Heap->DeCommitFreeBlockThreshold &&
                        Heap->TotalFreeSize + FreeSize >= Heap->DeCommitTotalFreeThreshold) {
                        RtlpDeCommitFreeBlock(Heap, (PHEAP_FREE_ENTRY)BusyBlock, FreeSize);
                    } else if (FreeSize <= HEAP_MAXIMUM_BLOCK_SIZE) {
                        RtlpInsertFreeBlockDirect(Heap, (PHEAP_FREE_ENTRY)BusyBlock, (USHORT)FreeSize);
                        Heap->TotalFreeSize += FreeSize;
                    } else {
                        RtlpInsertFreeBlock(Heap, (PHEAP_FREE_ENTRY)BusyBlock, FreeSize);
                    }
                    Result = TRUE;
                }
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            Result = FALSE;
        }
    } __finally {
        if (LockAcquired) {
            RtlLeaveCriticalSection(&Heap->LockVariable->Lock.CriticalSection);
        }
    }

    return Result;
}

// Shrinks or grows a block where it stands, and moves it when that cannot be done.
// Address: 0x0014A12E
// Status: matching
PVOID NTAPI RtlReAllocateHeap(PVOID HeapHandle, ULONG Flags, PVOID BaseAddress, SIZE_T Size)
{
    PHEAP Heap = (PHEAP)HeapHandle;
    PHEAP_ENTRY BusyBlock, NewBusyBlock;
    PHEAP_FREE_ENTRY SplitBlock, SplitBlock2;
    PHEAP_ENTRY_EXTRA OldExtraStuff, NewExtraStuff;
    PHEAP_VIRTUAL_ALLOC_ENTRY VirtualAllocBlock;
    PVOID NewBaseAddress, DeCommitAddress;
    SIZE_T DeCommitSize;
    ULONG AllocationSize, AllocationIndex, OldAllocationIndex;
    ULONG OldSize, FreeSize;
    UCHAR FreeFlags;
    NTSTATUS Status;
    EXCEPTION_RECORD ExceptionRecord;
    BOOLEAN LockAcquired = FALSE;

    if (BaseAddress == NULL) {
        return NULL;
    }

    Flags |= Heap->ForceFlags;
    if (Size > MAXLONG) {
        return NULL;
    }

    AllocationSize = ((Size ? Size : 1) + Heap->AlignRound) & Heap->AlignMask;
    if ((Flags & HEAP_NEED_EXTRA_FLAGS) || Heap->PseudoTagEntries != NULL ||
        (((PHEAP_ENTRY)BaseAddress - 1)->Flags & HEAP_ENTRY_EXTRA_PRESENT)) {
        AllocationSize += sizeof(HEAP_ENTRY_EXTRA);
    }

    __try {
        if (!(Flags & HEAP_NO_SERIALIZE)) {
            RtlEnterCriticalSection(&Heap->LockVariable->Lock.CriticalSection);
            LockAcquired = TRUE;
            // The allocation and the free below run under this lock
            Flags ^= HEAP_NO_SERIALIZE;
        }

        __try {
            BusyBlock = (PHEAP_ENTRY)BaseAddress - 1;
            if (BusyBlock->Flags & HEAP_ENTRY_BUSY) {
                if (BusyBlock->Flags & HEAP_ENTRY_VIRTUAL_ALLOC) {
                    OldSize = RtlpGetSizeOfBigBlock(BusyBlock);
                    OldAllocationIndex = (OldSize + BusyBlock->Size) >> HEAP_GRANULARITY_SHIFT;
                    AllocationSize += FIELD_OFFSET(HEAP_VIRTUAL_ALLOC_ENTRY, BusyBlock);
                    AllocationSize = ROUND_UP_TO_POWER2(AllocationSize, PAGE_SIZE);
                } else {
                    OldAllocationIndex = BusyBlock->Size;
                    OldSize = (OldAllocationIndex << HEAP_GRANULARITY_SHIFT) - BusyBlock->UnusedBytes;
                }
                AllocationIndex = AllocationSize >> HEAP_GRANULARITY_SHIFT;

                if (AllocationIndex <= OldAllocationIndex) {
                    // One granule to spare stays with the block
                    if (AllocationIndex + 1 == OldAllocationIndex) {
                        AllocationIndex += 1;
                        AllocationSize += sizeof(HEAP_ENTRY);
                    }

                    if (BusyBlock->Flags & HEAP_ENTRY_VIRTUAL_ALLOC) {
                        BusyBlock->Size = (USHORT)(AllocationSize - Size);
                    } else if (BusyBlock->Flags & HEAP_ENTRY_EXTRA_PRESENT) {
                        OldExtraStuff = (PHEAP_ENTRY_EXTRA)(BusyBlock + BusyBlock->Size - 1);
                        NewExtraStuff = (PHEAP_ENTRY_EXTRA)(BusyBlock + AllocationIndex - 1);
                        *NewExtraStuff = *OldExtraStuff;
                        BusyBlock->UnusedBytes = (UCHAR)(AllocationSize - Size);
                    } else {
                        BusyBlock->UnusedBytes = (UCHAR)(AllocationSize - Size);
                    }

                    if (Size > OldSize && (Flags & HEAP_ZERO_MEMORY)) {
                        RtlZeroMemory((PCHAR)BaseAddress + OldSize, Size - OldSize);
                    }

                    if (AllocationIndex != OldAllocationIndex) {
                        FreeFlags = BusyBlock->Flags & ~HEAP_ENTRY_BUSY;
                        if (FreeFlags & HEAP_ENTRY_VIRTUAL_ALLOC) {
                            VirtualAllocBlock = CONTAINING_RECORD(BusyBlock, HEAP_VIRTUAL_ALLOC_ENTRY, BusyBlock);
                            DeCommitAddress = (PCHAR)VirtualAllocBlock + AllocationSize;
                            DeCommitSize = (OldAllocationIndex << HEAP_GRANULARITY_SHIFT) - AllocationSize;
                            Status = NtFreeVirtualMemory(&DeCommitAddress, &DeCommitSize, MEM_RELEASE);
                            if (NT_SUCCESS(Status)) {
                                VirtualAllocBlock->CommitSize -= DeCommitSize;
                            }
                        } else {
                            SplitBlock = (PHEAP_FREE_ENTRY)(BusyBlock + AllocationIndex);
                            SplitBlock->Flags = FreeFlags;
                            SplitBlock->PreviousSize = (USHORT)AllocationIndex;
                            SplitBlock->SegmentIndex = BusyBlock->SegmentIndex;
                            FreeSize = BusyBlock->Size - AllocationIndex;
                            BusyBlock->Size = (USHORT)AllocationIndex;
                            BusyBlock->Flags &= ~HEAP_ENTRY_LAST_ENTRY;

                            if (FreeFlags & HEAP_ENTRY_LAST_ENTRY) {
                                PHEAP_SEGMENT Segment;

                                Segment = Heap->Segments[SplitBlock->SegmentIndex];
                                Segment->LastEntryInSegment = (PHEAP_ENTRY)SplitBlock;
                                SplitBlock->Size = (USHORT)FreeSize;
                                RtlpInsertFreeBlockDirect(Heap, SplitBlock, (USHORT)FreeSize);
                                Heap->TotalFreeSize += FreeSize;
                            } else {
                                SplitBlock2 = (PHEAP_FREE_ENTRY)((PHEAP_ENTRY)SplitBlock + FreeSize);
                                if (SplitBlock2->Flags & HEAP_ENTRY_BUSY) {
                                    SplitBlock->Size = (USHORT)FreeSize;
                                    ((PHEAP_ENTRY)SplitBlock + FreeSize)->PreviousSize = (USHORT)FreeSize;
                                    RtlpInsertFreeBlockDirect(Heap, SplitBlock, (USHORT)FreeSize);
                                    Heap->TotalFreeSize += FreeSize;
                                } else {
                                    SplitBlock->Flags = SplitBlock2->Flags;
                                    RtlpRemoveFreeBlock(Heap, SplitBlock2);
                                    Heap->TotalFreeSize -= SplitBlock2->Size;
                                    FreeSize += SplitBlock2->Size;

                                    if (FreeSize <= HEAP_MAXIMUM_BLOCK_SIZE) {
                                        SplitBlock->Size = (USHORT)FreeSize;
                                        if (!(SplitBlock->Flags & HEAP_ENTRY_LAST_ENTRY)) {
                                            ((PHEAP_ENTRY)SplitBlock + FreeSize)->PreviousSize = (USHORT)FreeSize;
                                        } else {
                                            PHEAP_SEGMENT Segment;

                                            Segment = Heap->Segments[SplitBlock->SegmentIndex];
                                            Segment->LastEntryInSegment = (PHEAP_ENTRY)SplitBlock;
                                        }
                                        RtlpInsertFreeBlockDirect(Heap, SplitBlock, (USHORT)FreeSize);
                                        Heap->TotalFreeSize += FreeSize;
                                    } else {
                                        RtlpInsertFreeBlock(Heap, SplitBlock, FreeSize);
                                    }
                                }
                            }
                        }
                    }
                } else if ((BusyBlock->Flags & HEAP_ENTRY_VIRTUAL_ALLOC) ||
                           !RtlpGrowBlockInPlace(Heap, Flags, BusyBlock, Size, AllocationIndex)) {
                    if (Flags & HEAP_REALLOC_IN_PLACE_ONLY) {
                        BaseAddress = NULL;
                    } else {
                        // The new block takes over the tag and the settable flags of the old one
                        Flags &= ~(HEAP_MAXIMUM_TAG << HEAP_TAG_SHIFT);
                        if (BusyBlock->Flags & HEAP_ENTRY_EXTRA_PRESENT) {
                            Flags &= ~HEAP_SETTABLE_USER_FLAGS;
                            Flags |= HEAP_SETTABLE_USER_VALUE |
                                     ((BusyBlock->Flags & HEAP_ENTRY_SETTABLE_FLAGS) << 4);
                            OldExtraStuff = (PHEAP_ENTRY_EXTRA)RtlpGetExtraStuffPointer(BusyBlock);
                            __try {
                                if (OldExtraStuff->TagIndex != 0 &&
                                    !(OldExtraStuff->TagIndex & HEAP_PSEUDO_TAG_FLAG)) {
                                    Flags |= OldExtraStuff->TagIndex << HEAP_TAG_SHIFT;
                                }
                            } __except (EXCEPTION_EXECUTE_HANDLER) {
                                BusyBlock->Flags &= ~HEAP_ENTRY_EXTRA_PRESENT;
                            }
                        } else if (BusyBlock->SmallTagIndex != 0) {
                            Flags |= BusyBlock->SmallTagIndex << HEAP_TAG_SHIFT;
                        }

                        NewBaseAddress = RtlAllocateHeap(HeapHandle, Flags & ~HEAP_ZERO_MEMORY, Size);
                        if (NewBaseAddress != NULL) {
                            NewBusyBlock = (PHEAP_ENTRY)NewBaseAddress - 1;
                            if (NewBusyBlock->Flags & HEAP_ENTRY_EXTRA_PRESENT) {
                                NewExtraStuff = (PHEAP_ENTRY_EXTRA)RtlpGetExtraStuffPointer(NewBusyBlock);
                                if (BusyBlock->Flags & HEAP_ENTRY_EXTRA_PRESENT) {
                                    OldExtraStuff = (PHEAP_ENTRY_EXTRA)RtlpGetExtraStuffPointer(BusyBlock);
                                    NewExtraStuff->Settable = OldExtraStuff->Settable;
                                } else {
                                    RtlZeroMemory(NewExtraStuff, sizeof(*NewExtraStuff));
                                }
                            }

                            RtlMoveMemory(NewBaseAddress, BaseAddress, Size < OldSize ? Size : OldSize);
                            if (Size > OldSize && (Flags & HEAP_ZERO_MEMORY)) {
                                RtlZeroMemory((PCHAR)NewBaseAddress + OldSize, Size - OldSize);
                            }
                            RtlFreeHeap(HeapHandle, Flags, BaseAddress);
                        }
                        BaseAddress = NewBaseAddress;
                    }
                }

                if (BaseAddress == NULL && (Flags & HEAP_GENERATE_EXCEPTIONS)) {
                    ExceptionRecord.ExceptionCode = STATUS_NO_MEMORY;
                    ExceptionRecord.ExceptionRecord = NULL;
                    ExceptionRecord.NumberParameters = 1;
                    ExceptionRecord.ExceptionFlags = 0;
                    ExceptionRecord.ExceptionInformation[0] = AllocationSize;
                    RtlRaiseException(&ExceptionRecord);
                }
            }
        } __except (GetExceptionCode() == STATUS_NO_MEMORY ? EXCEPTION_CONTINUE_SEARCH
                                                           : EXCEPTION_EXECUTE_HANDLER) {
            BaseAddress = NULL;
        }
    } __finally {
        if (LockAcquired) {
            RtlLeaveCriticalSection(&Heap->LockVariable->Lock.CriticalSection);
        }
    }

    return BaseAddress;
}
