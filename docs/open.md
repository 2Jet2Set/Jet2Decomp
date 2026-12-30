# What is open

The linked image is the original byte for byte. What's still open is how the tree gets there: a few things in the
link that are ours rather than the original's, the stand-ins, some names in the DSP programs, the library files checked
against the libraries' own objects, and some files.

## The release link

The tree links the way the original did: the game's objects against one library per component, with no `/force`,
`/include` or `/entry` ([The link](building.md#the-link)). Five things in that link are still ours.

1. **The pull object.** It hands the linker the order in which the original's objects named things, which the image
   shows only as the order of the loaded members. It names most of the library objects, about 250 of 360: in each
   library, those up to the last one that the search wouldn't load in its place by itself. These wait on things the tree
   doesn't yet say the way the original did:
   - The order of MUSASHI's members inside each component. MUSASHI is one library per component (collision, math,
     graphics, drawing, curves, vertical blank, input, DirectInput, sound, RIFF, memory stream, streams, events,
     threads), each with its factory first, and SseHelpers one of its own. The graphics objects (0x14CDB0 to 0x1564A0)
     load in the image's order from MGameGLCreate alone and the drawing objects (0x156D60 to 0x15EB70) from
     CreateDrawFactory, being an object for each class or subject ([Object boundaries](layout.md#object-boundaries)).
   - Members that nothing references: `src/CRI/adx_lsc.c` and `src/XDK/Xapi/compstr.c`, and the members that hold
     only unused functions (XAPI's lcompat, and the runtime's vswprint, vsnprint, wcsicmp, wcscat, towlower and
     iswctype). These stand by `// LinkBefore:` at places inside their library's run that were chosen for the fold.
2. **XAPI's commons,** in one object (`src/XDK/Xapi/commons.asm`). They should be tentative definitions in the
   members that own them, the way the runtime's and CRI's are written ([`.bss` and
   commons](layout.md#bss-and-commons)). The USB stack's two belong to pool and ohcd, which are C in the library and
   C++ here, as are the other six files of the OHCI driver. Two words of the run (0x27DCD0 and 0x27DCE4) have no known
   owner. A library's commons have to move to their members all at once, because a member's commons are laid out where
   that member is read, so a single object holding the rest can't stand in the right place for all of them.
3. **The runtime's data-only unit** (`src/XDK/CRT/data_002653C4.c`) is a library member on its own. It belongs in an
   object that isn't known yet.
4. **The order of the game's objects** comes from their claimed addresses (`link.order` takes an object's middle
   function, with special cases for the USB stack, the matrix library and the data units). A project file would have
   it as a written list.
5. **`sse.lib`** is the tree's name for the library SseHelpers came from.

## The stand-ins

`python tools/truth.py` counts the stand-ins in three rows, each with a target of zero, and `--standins` lists every one
with its file, line and reason.

- **Fakematched functions:** `// Quality: stand-in` marks on functions that match only through a form nobody wrote.
- **Fake files steering the linker:** the `fold_*` and `unwind_*` files (192 fold files and 5 unwind files).
- **Other fake layout:** `// Layout: stand-in` marks on anything else that only puts bytes in place.

### Fold and unwind files

These are build scaffolding standing in for functions Smilebit compiled but never called. Each `fold_<object>.cpp` of
the game holds unused functions linked ahead of its object, so that the linker's sort of identical functions keeps the
original's copy ([The fold](layout.md#the-fold)). A library member includes its own as `fold_<object>.h`. The `unwind_*`
files do the same for exception handler blocks ([Exception handler blocks](layout.md#exception-handler-blocks)).

The original's array held what the image can't show: the unused functions of every library member the link pulled in,
and the unreferenced out-of-line copies of the game's and MUSASHI's inline helpers. The files shrink only as such real
functions are found. For CRI, its SDK library names candidates ([CRI's own library](#cris-own-library)). The XDK 4361
members have three functions that the array lacks: `out_of_range`'s copy constructor in libcpmt's string, and the
static KeGetCurrentIrql and KeGetCurrentThread of the runtime's tidtable.

### Forms that change the linker's sort

A form of a function that adds an entry to the linker's sort or takes one out changes the kept copy of many sets of
twins, so it lands with the fold's stand-ins repaired for it ([Repairing the stand-ins after a
change](layout.md#repairing-the-stand-ins-after-a-change)).

### Written-out headers, casts and views

CRI's interfaces stand as tables of `void *` cast from functions, where the library has a struct of function pointers
for each. In the game, a second view of the mission manager's fields keeps a null test (CMission). A cast made only to
call a member whose body ignores `this` goes when the caller's class declares the member itself and aliases.asm names
the body the fold kept, as `CGraffitiMenu::PlayMenuSound` does.

Some library units write out what a header of the SDK's or of the library's own declares (`xstring.cpp`, `cguid.c`,
`unknwn.c`, `adx_rnas.c`, `wxci_fic.c`). These go when the unit compiles the same with the real header included.

### Forced inlining

A helper that gives the bytes as plain `inline` is declared that way. The ones marked `__forceinline` don't, and no
habit of the game explains forcing, so the original was likely a macro, a loop, or the body written out in a shape not
yet found ([Macros and inline helpers](smilebit.md#macros-and-inline-helpers)). `__declspec(noinline)` keeps one call in
D3D's mphal.cpp.

### Flags of one unit

A game project is built with one set of flags, so each JSRF unit built with `/Ob2` is marked. A helper declared
`inline`, or whatever real form its inlining stands for, may let a unit build with the same flags as the rest.

### `volatile` that is no hardware

Each one forces a reread, a stack home or an early load: SamplePath and `EnumerateDisplayModes` (DeviceCaps). A flag
that one thread sets for another is no such case: CRI's libraries declare those `volatile` (svm.c, adx_mwin.c, sj_crs.c).
Matched code gets the same effects in natural ways, which point at the real forms:

- a struct inside the object reached through a pointer (CRI's `ADXB_DEC`, 0x142A40 and 0x142BA0: a field read through
  the pointer and again through the parent counts as two values);
- a small function expanded in place whose result keeps a stack home (`mwRnaGetTransSw`). Several of CRI's
  `volatile`s have this as their real form: helpers the image lacks because they're expanded everywhere, written as
  static functions and called;
- a use the image doesn't show that keeps a parameter in its home slot (dead code, a debug block, identical arms, as in
  RtlCreateHeap);
- a member read twice, or through two struct types (0x16E040);
- a separate local or statement that renumbers the temporaries, as a pointer to a member does that the function uses all
  along (`position` and `angles` in CCarGroup::MoveAlongTrack).

### Identical arms behind an invented test

0x12CB40 tests something only to have two equal arms. The compiler merges equal arms after giving out registers, so the
original had a real test whose arms became equal, as RtlCreateHeap's alignment test does. It isn't one of
`fromHardDisk`, which nothing else reads: every form of that leaves a load. The types of the digits, an array or a
struct for them, an inline for the split or the name, and reading the number from the member change nothing. The two
arms can hold the tens, the three digits above 99, all below 100 or the whole split, not the tens and the ones alone.
It seems to count that the tens don't end in the division's own edx: `tens = number / 10 - hundreds * 10` has the
registers without a test, but isn't the original's sum. Its two siblings (0x2D480, 0x135D00) have the same text and the
same code with or without the test, so they don't tell. A store that seems to need both arms can stand for a local the
original read first: the CModel siblings 0x3E230 and 0x425D0 store once behind the kind test when `MeshDescription *
model = node->model;` is read first, as their out-of-line sibling 0x40590 reads it.

### Pointer barriers and views

A store through a pointer keeps an order or an in-memory `and`. Matched code gets the barrier naturally: one pointer
for all the uses of a member (0x8E5A0, 0xCA2F0), `DWORD * dst; dst[0] = k;` (0x4BF70), interleaved copies of
neighbouring members as an unrolled `for (i = 0; i < 3; i++)` over `(&v.x)[i]` (0xAD7C0), or a dead store that keeps
an otherwise empty arm (`result = 2;`, 0x8FE10). The real form is likely a macro, a loop or the original's struct
type.

### Frames from an aligned global

0xC3A60, 0xA2960 and 0x6DBE0 have frame pointers that only an aligned global explains ([Frames with
EBP](compiler.md#frames-with-ebp)). 0xC3A60 and 0x6DBE0 have an unused pointer to the scratch pad for it; which global
the original named isn't certain. 0xA2960's alignment is exactly 8, and only g_boostBumpMatrix, g_boostBlendVertices or
g_fadeOverlayQuad can carry it.

### Single cases

- CEventPlayer::SamplePath (0x1EFC0): a weight in a local is loaded behind an element of a local vector, one written out
  as a difference ahead of it, as the original has it. A plain `inline` that takes two values, the weights as
  expressions and the span gives the whole direction; the position's x and y then add up in the other order.
- FileManager::readSprNorm (0x348A0): the one zero of state 0x14 is in a register, so that state had a second zero that
  went late. Comparisons with the state, loops and other ends of the states 0x13 and 0x14 go early.
- CPlayer::PlayerContactSide (0x8A730): one of twenty exits is kept apart by a jump. Returns, breaks and arms in every
  other place merge the calls differently. The result set after the angle in that arm keeps it apart without a jump, but
  clears ebx after the call. The arms of 6 and 1 in the same switch may not have a jump, so no habit of the whole switch
  gives it; a return in the arm loses its result to a constant, and a second copy of cases 3 and 4 is no nearer.
- EnumerateDisplayModes (0x1559D0): the context is loaded at entry. A local, a call for each format, `...` read by
  `va_arg`, `static` and the parameter's qualifiers leave the load ahead of the loop.
- PauseAllSounds (0x118780): the bank is loaded again for its id. Two paths to it give the load, and a value of two words
  for the id and the index the registers; no inline tried gives both.
- CGraffitiMenu::WatchControllers (0x1274D0): two plain stores of 0 and 1 become a `setne`. Behind a second test
  (`else if (missing > 0)`) they stay apart, but the test stays too. A `switch` over the count, an early `return` or
  `break` and a value kept in a local become a `setne` as well.
- CStaminaGauge::Exec0Default (0x105A60): the fill's last corner is stored behind the `fstp` of its x. Pointers or
  references to the corners, used alike for x and y, leave one store too early in every combination. So do inline
  functions that set a corner or one coordinate. The order of the four statements is the original's: every other order
  is further off. It matches when either that store or the load of the second corner's x goes through an index that the
  compiler knows late (`vertices[2][side + 2].y`); with the index in every statement, or in a loop over the two right
  corners, it doesn't.
- PoseFromCursor (0x5DAB0): the two frames in an array decide a stack slot; about 2,000 forms without it leave a
  branch turned round at best.
- CStreamSound's FinishRegion (0x170A50): a read's result is used again on the way out and folds to `S_OK`. It matches
  with `return hr == 0x8000000A ? S_OK : hr;`. A test that the compiler removes only late still counts in the
  allocator and leaves no code, whereas a test of a local under a test of the same local is removed early.

### Order without code

PlacementNew.h makes `_Construct`'s users wait a pass in CMGameInput8. The input library's header does the same, and lets
QueryInterface wait for IsSameIID, but brings the string's functions a pass too soon ([Under a precompiled
header](layout.md#under-a-precompiled-header)).
It stands for a declaration that leaves no code: an arrangement of `<new>` in the headers, or a base or member whose
constructor only the compiler writes. No object of the image shows itself as the one that made that header (`/Yc`):
MUSASHI's `.bss` has no word of `/Yl`, so the order of the objects is all that speaks for the header.

### Data

- Variables of 4 to 16 bytes in `.bss` that no code reads, each defined in the object ahead of or behind it. An unused
  `static int x = 0;` keeps its slot where `static int x;` is dropped, so these were most likely statics declared and
  never used. The unread word behind each MUSASHI COM object count is one of these.
- Data whose object isn't known: XAPI's commons of [The release link](#the-release-link) and `data_002653C4.c`, the one
  file that is named by its address.
- Constants of a function the link throws away, held by an unreferenced select-any pointer: "%s %d", and 0.1f, 3.0f
  with a third ([Data inside an object](layout.md#data-inside-an-object)).
- One constant of `.rdata` is aligned to 32, and the image doesn't show which
  ([Data inside an object](layout.md#data-inside-an-object)).

## Names in the DSP programs

The DSP programs (the Dolby Digital encoder and `DefaultExec`, DSP56300 assembly in `src/XDK/DSound`) name what their
code does. What is left:

- The timer registers' names (`TimerControl`, `TimerLoad`, `TimerCompare`) and `InterruptEnable` rest on the order of
  the registers and the values written to them alone.
- The local labels inside a stage follow its control flow; program 2's exponent limiter, transient detector and FFT are
  the ones whose inner steps are named least closely.
- The DMA nodes of `DefaultExec` are still filled by numbered word offsets.

## The library files against the libraries' objects

The XDK 4361 libraries' objects record, for every function, the file and line it was written at, and for every name,
whether it is the file's own ([The XDK's libraries](#the-xdks-libraries)). `src/XDK/Usb` is written from them,
and `src/XDK/DSound/epdsp.cpp`. They settle what the image can't: which tables are the file's own, which functions are
defined in the class and which in the `.cpp`, their access, and the order they were written in. With the data where the
original had it, a size the code returns can be written as the sum it is (AC3GetTotalScratchSize).

- Every other file of `src/XDK` (DSound, D3D, Xapi, Xpp, XGraphics, CRT) is unchecked. For each, our object's
  symbol table is compared with the member's (names, order, static or external, and the access and convention in the
  decorated names), and the functions are put in the order of the member's line records, in the header or the `.cpp`
  as recorded. What the library has and the image disagrees with belongs to the later revision and stays out.
- CRI's SDK library has no line records (none in its 107 members). Its symbol tables give each object's functions and
  statics ([CRI's own library](#cris-own-library)). `src/CRI` agrees with them on the functions the image has and the
  helpers they call. The rest of each member's unused functions isn't written.
- **Version stamps.** Members of an XDK library carry its version in `.XBLD$V`: `_DSoundBuildNumber` in 41 of dsound's
  42, `___CrtBuildNumberMT` in 454 of libcmt's 613, `_XapiBuildNumber` in 5 of xapilib's 83, `_XGraphicsBuildNumber`
  in 6 of xgraphics' 38, and `_D3D8BuildNumber` in one of d3d8's 40. The XBE's table of library versions was most
  likely made from those records. The tree's objects carry none, and `xbewrite.py` writes the table from
  `config/xbe.json`: a stamp in one object makes our link put its section ahead of `DOLBY`, where the image has no room
  for one.
- **Headers.** The library's members hold what the real headers bring in (d3d8.h's state tables in dsound's
  epdsp.obj). The tree's library units include the public headers and each library's own (`XDK/DSound/dsoundi.h`,
  `XDK/D3D/precomp.hpp`, `XDK/Xapi/xapip.h`). The kernel's interface is one header, `XDK/ntos.h`, laid out as the
  libraries' CodeView records have it, and the debug monitor's is `XDK/dm.h`.

## Files

- **System headers.** The game and MUSASHI take the runtime's functions from the runtime's headers, and the Windows,
  XAPI, Direct3D 8, XGraphics and DirectSound types and functions from `<xtl.h>` and `<xgraphics.h>`. Still
  written by hand in the game and MUSASHI:
  - DirectSound's 3D listener and buffer (`Listener3DBlock`, `Buffer3DBlock`). `DS3DLISTENER` and `DS3DBUFFER` hold
    `D3DXVECTOR3`, whose constructors add copies to the unit and change its code.
- **Ids declared in the factories.** EventFactory, RiffFileFactory, StreamFactory and ThreadFactory each declare the
  class id they compare with. With the declaration in the class's header the fold keeps 94 of its 161 copies elsewhere:
  the id's name then stands at another place in the object's symbol table, which the search follows.
- **Types the image doesn't show.** The sound items' classes differ in five slots, so a shared interface would need
  types the image doesn't show. MUSASHI's DirectInput views can't include the lower library's headers. g_soundSystem is
  three game views of MUSASHI's sound system whose slots are DWORD forwarders.
- **Data kept as words:** ModelShaders.cpp's words, which may be real shader constants.
- **Data-only files.** Some objects of the game hold tables and no code, and their files are named by what they hold
  (the song titles, the pause screen's goals, the key names, the trick names in `Hud/TrickNames.cpp`). Which folder they
  belong in is our choice, by who reads them. Whether CharacterGridMenu's move tables (`CharacterGridMoves.cpp`) have
  code is open. Nothing reads g_effectQuads' padding and g_unusedBuffer (0x20 bytes), and they have no known owner.
- **Object cuts that aren't proven.** Some files are split from the one ahead where the emitted order seems to end. A
  cut is proven only by a call forward across it, a shared exception handler block, or an order one file can't give
  ([Object boundaries](layout.md#object-boundaries)). From the lowest address: CacheCarEndingFiles and EventFiles,
  PeopleFiles, SaveMenu and CSaveMenu, TalkTriggers, MotionFile and CSysPortalManager, PlayerHalfpipe, PlayerAnimation,
  PlayerSkate, PlayerSkateFrame and PlayerRumble, on to MUSASHI's AlertableThreadEvents.
- **Aliases.** `src/JSRF/aliases.asm` gives second names to bodies the linker folded, which the units declare
  separately, each for a reason: the folded getters (IsActive and GetState), the empty and one-instruction bodies that
  each caller's class declares as its own member (the managers' SetMember* functions, CDrawFactory's empty parts,
  CMGameGL::ClearDefaultViewport, CSquadEnemy::MustStayDown, IsInRange) and CGridCursor::SetState. `Language::Get` is the
  name of 0x43700, which lies in the graffiti soul list's object and is called with that list by 0x113E90: the list's
  `GetHead`, kept by the fold.

## Evidence from outside the image

Anything can serve as evidence, and the pinned XBE ([The retail XBE](building.md#the-retail-xbe)) decides. A name comes
from a library only when the library function's bytes equal the image's with the relocation fields masked, and every
relocation's target agrees by name. A function reached only through a call takes the name the library calls, as long
as its body isn't a fold of several library functions.

### CRI's own library

CRI's library in the tree is decompiled from the image. The CRI ADX SDK 1.13 for Xbox (`mwlib/xb/lib/cri_adxx.lib`)
is a later revision of it (ADXT 8.40 against the game's 7.49), built with 13.00.9466 (`@comp.id` 0x24fa). Its objects
keep their COFF symbols: the real name of every function and table, which of them are static, the object each belongs
to, and each function's frame record (`.debug$F`: parameter words, saved registers, whether ebp is allocated). It
confirms:

- **Names, statics and object boundaries.** Each file of `src/CRI` is one member and has its name. A function that is
  static there is static here, which changes what the allocator keeps (AU_GetInfo's buffer in ebp).
- **Shapes.** Where a function didn't change between the revisions, its code is the game's byte for byte
  (ADX_DecodeInfo, AIFF_GetInfo, the stereo decoders; AU_GetInfo differs by one signed division), so a shape that
  survives both compilers is the source.
- **Helpers the game's build expands** (`cvFsError`, `releaseCvFsHn`, `ADXSTM_Tell`, `mwRnaGetTransSw`,
  `mwRnaSetPlaySw`, `mwlRnaStartCopy`) and functions the link throws away (LSC_EntryFname in lsc.obj).
- **Data.** adx_crs.obj has adxcrs_msk behind adxcrs_lvl.
- **Idioms.** Each library's initialization reads its `_build` pointer to the version string and drops the value
  (`mov eax, [_cvfs_build]` in cvFsInit and cvFsAddDev, likewise mfCiGetInterface, mwRnaInit, LSC_Init and others), so
  the `(void)x_build;` of a `volatile` pointer is CRI's own and carries no mark.

Its members are `/Gy`, with several hundred more functions than ours, and which of them the game's older library had
isn't known. Every CRI unit here builds with `/O2 /Gy`. The per-file `/Ob0` to `/Ob2` flags of the runtime's units carry
no mark, since a vendor's library has makefiles of its own, but they're unproven.

### The XDK's libraries

The XDK 4361 libraries (`.local/xdk/4361/lib`) are a later build of the ones the game linked (March 2002, against
4134's December 2001), and their objects keep the compiler's symbol and line records. An object's symbol table says,
for every function it defines:

- The file it was written in and the line it starts on. Each `.file` record names a source file, and the `.bf` record
  behind a function has its first line. A function credited to the header is defined in the class, and one credited to
  the `.cpp` is defined there, at that place among the others. That is the order to write the file in, whatever order
  the image has the functions in.
- Its access and calling convention, in the decorated name (`SG` is a public static, `CG` a private one).
- Which data is the file's own. A static has storage class 3 and a plain `_name`, and the statics of a section are
  listed last defined first.
- Which headers it took. A libcmt object with d3d8.h's five state tables includes `<xtl.h>`, which leaves the kernel's
  functions out: crt0dat.c declares KeBugCheck itself, and the `ret` behind the call in doexit shows that declaration
  has no noreturn. hooks.obj has none of the tables and takes the kernel's own header, where KeBugCheck is noreturn, so
  `terminate` ends in the `int3`.

Line records are in 36 of dsound's 42 members, 35 of d3d8's 40, 66 of xapilib's 83, 35 of xgraphics' 38, 439 of
libcmt's 613 and 74 of libcpmt's 80. The library isn't the game's revision: a file's functions and their order hold
where the image agrees, and its line numbers are its own.

`src/XDK/DSound/epdsp.cpp` is written from these records. The firmware's tables and the encoder's configuration are
statics at the top of the file. AC3GetSuperExec, AC3GetLoader and AC3GetInitialConfigTable are public and defined in
the `.cpp` between AC3GetTotalScratchSize and AC3GetProgram, and the constructor, destructor and Initialize follow. Its
object's symbol table then equals the library's name for name and in order, apart from what the library's headers add
(the build number in `.XBLD$V`, and d3d8.h's tables).
