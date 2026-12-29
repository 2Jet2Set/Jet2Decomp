/* Doubly linked list helpers, functions where the kernel's header has macros. */
#ifndef DSOUND_NTLIST_H
#define DSOUND_NTLIST_H

#undef InsertHeadList
#undef InsertTailList
#undef RemoveEntryList

__inline void InsertHeadList(PLIST_ENTRY pleHead, PLIST_ENTRY pleEntry)
{
    pleEntry->Flink = pleHead->Flink;
    pleEntry->Blink = pleHead;

    pleEntry->Flink->Blink = pleEntry;
    pleEntry->Blink->Flink = pleEntry;
}

// The Uninit forms take an entry that has never been in a list.
__inline void InsertHeadListUninit(PLIST_ENTRY pleHead, PLIST_ENTRY pleEntry)
{
    pleEntry->Flink = pleHead->Flink;
    pleEntry->Blink = pleHead;

    pleEntry->Flink->Blink = pleEntry;
    pleEntry->Blink->Flink = pleEntry;
}

__inline void InsertTailList(PLIST_ENTRY pleHead, PLIST_ENTRY pleEntry)
{
    pleEntry->Flink = pleHead;
    pleEntry->Blink = pleHead->Blink;

    pleEntry->Blink->Flink = pleEntry;
    pleEntry->Flink->Blink = pleEntry;
}

__inline void InsertTailListUninit(PLIST_ENTRY pleHead, PLIST_ENTRY pleEntry)
{
    pleEntry->Flink = pleHead;
    pleEntry->Blink = pleHead->Blink;

    pleEntry->Flink->Blink = pleEntry;
    pleEntry->Blink->Flink = pleEntry;
}

// Unlinks an entry and leaves it a list of its own.
__inline PLIST_ENTRY RemoveEntryList(PLIST_ENTRY pleEntry)
{
    if(pleEntry->Flink != pleEntry)
    {
        pleEntry->Flink->Blink = pleEntry->Blink;
        pleEntry->Blink->Flink = pleEntry->Flink;

        pleEntry->Flink = pleEntry->Blink = pleEntry;
    }

    return pleEntry;
}

// Moves an entry from wherever it is to the tail of another list.
__inline PLIST_ENTRY MoveEntryTailList(PLIST_ENTRY pleHead, PLIST_ENTRY pleEntry)
{
    pleEntry->Flink->Blink = pleEntry->Blink;
    pleEntry->Blink->Flink = pleEntry->Flink;

    pleEntry->Flink = pleHead;
    pleEntry->Blink = pleHead->Blink;

    pleEntry->Flink->Blink = pleEntry;
    pleEntry->Blink->Flink = pleEntry;

    return pleEntry;
}

#endif
