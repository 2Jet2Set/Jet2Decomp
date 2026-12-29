# What is open

The linked image is the original byte for byte. What's still open is how the tree gets there: a few things in the
link that are ours rather than the original's, the stand-ins, some names in the DSP programs, the library files checked
against the libraries' own objects, two CRI functions under the wrong name, and some files.

## The release link

The tree links the way the original did: the game's objects against one library per component, with no `/force`,
`/include` or `/entry` ([The link](building.md#the-link)). Five things in that link are still ours.

1. **The pull object.** It hands the linker the order in which the original's objects named things, which the image
   shows only as the order of the loaded members. It names most of the library objects, about 280 of 350: in each
   library, those up to the last one that the search wouldn't load in its place by itself. These wait on things the tree
   doesn't yet say the way the original did:
   - Functions credited to the object that keeps a folded twin. ADXT_GetStat
     ([Two CRI functions under the wrong name](#two-cri-functions-under-the-wrong-name)) is defined in adx_stmc.c, so
     the game's calls of it pull adx_stmc in ahead of its place.
   - The order of MUSASHI's members inside each component. MUSASHI is one library per component (math, graphics,
     drawing, curves, input, DirectInput, sound, RIFF, memory stream, streams, events, threads), each with its factory
     first, and SseHelpers one of its own.
   - Members that nothing references: `src/CRI/lsc_held.c` and `src/XDK/Xapi/compstr.c`, and the members that hold
     only unused functions (XAPI's lcompat, and the runtime's vswprint, vsnprint, wcsicmp, wcscat, towlower and
     iswctype). These stand by `// LinkBefore:` at places inside their library's run that were chosen for the fold.
2. **CRI's and XAPI's commons,** each library's in one object (`src/CRI/data_00269A40.asm`,
   `src/XDK/Usb/data_0027DBC0.asm`). They should be tentative definitions in the members that own them, the way the
   runtime's are written ([`.bss` and commons](layout.md#bss-and-commons)). CRI's SDK library gives their names and
   owners. The USB stack's two belong to pool and ohcd, which are C in the library and C++ here, as are the other six
   files of the OHCI driver. Two words of XAPI's run (0x27DCD0 and 0x27DCE4) have no known owner. A library's commons
   have to move to their members all at once, because a member's commons are laid out where that member is read, so a
   single object holding the rest can't stand in the right place for all of them. CRI's owners load in the order the
   run needs (adx_tlk first, adx_xpnd last), and the compiler orders a member's commons by their names alone, so
   adx_mwin's come out in the SDK object's order from the tree's source. The image has that order in every member but
   two: adx_mwin's eight thread words and adxf_ini's `adxf_flno` lie elsewhere, so some of their names in the game's
   revision aren't the SDK's.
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
- **Fake files steering the linker:** the `fold_*` and `unwind_*` files, more than two hundred of the one and five of
  the other.
- **Other fake layout:** `// Layout: stand-in` marks on anything else that only puts bytes in place.

### Fold and unwind files

These are build scaffolding standing in for functions Smilebit compiled but never called. Each `fold_<object>.cpp` of
the game holds unused functions linked ahead of its object, so that the linker's sort of identical functions keeps the
original's copy ([The fold](layout.md#the-fold)). A library member includes its own as `fold_<object>.h`. The `unwind_*`
files do the same for exception handler blocks ([Exception handler blocks](layout.md#exception-handler-blocks)).

The original's array held what the image can't show: the unused functions of every library member the link pulled
in, and the unreferenced out-of-line copies of the game's and MUSASHI's inline helpers. The files shrink only as such
real functions are found. For CRI, its SDK library names candidates ([CRI's own library](#cris-own-library)). For the
XDK's libraries, the 4361 members of libcpmt's string (43 unused functions), ieeemisc and winsig haven't been checked.

### Forms that change the linker's sort

Several stand-ins have a more natural form that adds one function to the linker's sort or takes one out:

- InterpolateEntries in MeshLists (0x15D1C0) reads the vertex buffer's vtable through a view before clearing `data`,
  which no form of a method call does. A helper that takes the buffer and makes the call, as `copyBlockBack` beside it
  does, gives the same bytes but emits a COMDAT of its own.
- mw_rna.c's E1205 is held behind the version string for mwRnaFlush, and lsc.c's E0004 for LSC_EntryFname, two
  functions the link dropped. svm.c's unread buffer belongs to SVM_ItoA, dropped the same way.

One entry more or fewer changes the kept copy of many sets of twins, so each of these lands with the fold's stand-ins
repaired for it ([Repairing the stand-ins after a change](layout.md#repairing-the-stand-ins-after-a-change)).

### Written-out headers, casts and views

In MUSASHI, d3d8.h's state setters are expanded by hand into their dirty flags and state array, which is the largest
group of marks in code ([Files](#files)). CRI's interfaces stand as tables of `void *` cast from functions, where the
library has a struct of function pointers for each. In the game, a second view of the mission manager's fields keeps a
null test (CMission), and a few objects hold stretches of bytes nobody has named (Musashi.hpp, CMusashi.hpp,
ParticleParams.hpp). A cast made only to call a member whose body ignores `this` goes when the caller's class declares
the member itself and aliases.asm names the body the fold kept, as `CGraffitiMenu::PlayMenuSound` does.

Some library units write out what a header of the SDK's or of the library's own declares (`xstring.cpp`, `cguid.c`,
`unknwn.c`, `adx_rnas.c`, `wxci_fic.c`). These go when the unit compiles the same with the real header included.

### Forced inlining

A helper that gives the bytes as plain `inline` is declared that way. The ones marked `__forceinline` don't, and no
habit of the game explains forcing, so the original was likely a macro, a loop, or the body written out in a shape not
yet found ([Macros and inline helpers](smilebit.md#macros-and-inline-helpers)). MUSASHI has four such helpers
(`copyBlockBack`, `CopyVertexInline`, `readInner` and `SeekTo`), and its wrappers of the 3D sound calls are forced where
the SDK's `dsound.h` has `__inline`. `__declspec(noinline)` keeps one call each in cri_cvfs.c (`toUpperStr`) and in
D3D's mphal.cpp.

The game's helpers are longer than a plain `inline` may be ([Inline expansion](compiler.md#inline-expansion)). These
have a plain form that matches but takes the helper's copy out of the object, so they wait for the fold:

- a macro: `SetDeletePart` and `DeletePart` (CMissionWindow, MissionWindowParts), `ResolveCmdArgs`, `ResolveCmdList`,
  `ResolvePathSegment` and the two `EditKeyNumber` (CMission);
- a `while (TRUE)` whose last arm is the body: `blendPoses` (KeyframeAnimation);
- the body written out: `copyTagStepSize` and `copyTagStepGang` (FileManager), `stepEnd7F` (CEventPlayer),
  `stagePieceHit` and `objectPieceHit` (CSysColiManager).

The save menu's `anyPressed` and `anyHeld` are forced too: with plain `inline` CSaveMenu::InputLoad (0x689A0) doesn't
match.

PosePreviewCamera (0x504E0) has none: its stores are scheduled past the loads from the player, which only an inline's
parameter allows. With the body in the caller, 950 ways to write the copies leave three stores too early.

### Flags of one unit

A game project is built with one set of flags, so each JSRF unit built with `/Ob2` is marked, and so is MUSASHI's
CurveFactory.cpp, built without `/GX`. A helper declared `inline`, or whatever real form its inlining stands for, may
let a unit build with the same flags as the rest.

### `volatile` that is no hardware

Each one forces a reread, a stack home or an early load: `readFloat` (CCarGroup), SamplePath, PauseAllSounds,
`EnumerateDisplayModes` (DeviceCaps) and svm.c's counters. Matched code gets the same effects in natural ways, which
point at the real forms:

- a struct inside the object reached through a pointer (CRI's `ADXB_DEC`, 0x142A40 and 0x142BA0: a field read through
  the pointer and again through the parent counts as two values);
- a small function expanded in place whose result keeps a stack home (`mwRnaGetTransSw`). Several of CRI's
  `volatile`s have this as their real form: helpers the image lacks because they're expanded everywhere, written as
  static functions and called;
- a use the image doesn't show that keeps a parameter in its home slot (dead code, a debug block, identical arms, as in
  RtlCreateHeap);
- a member read twice, or through two struct types (0x16E040);
- a separate local or statement that renumbers the temporaries (CCarGroup's `readFloat`).

### Identical arms behind an invented test

0x12CB40 tests something only to have two equal arms. The compiler merges equal arms after giving out registers, so
the original had a real test whose arms became equal, as RtlCreateHeap's alignment test does. Its two siblings
(0x2D480, 0x135D00) have the same text and the same code with or without the test, so they don't tell. A store that
seems to need both arms can stand for a local the original read first: the CModel siblings 0x3E230 and 0x425D0 store
once behind the kind test when `MeshDescription * model = node->model;` is read first, as their out-of-line sibling
0x40590 reads it.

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
- FileManager::freeMisc (0x30230): `miscFiles->textureKeysFirst[k]` in the second loop of its kind has base and index
  turned round, and so has every wording of the loops ahead of it.
- CPlayer::PlayerContactSide (0x8A730): one of twenty exits is kept apart by a jump. Returns, breaks and arms in every
  other place merge the calls differently.
- PauseAllSounds (0x118780): the bank is loaded again for its id. Two paths to it give the load and move the scratch
  registers by one.
- CGraffitiMenu::DrawBrushCursor (0x131720): with x a double and y a float the quad is the original's, but the factors
  of x become doubles.
- CGraffitiMenu::WatchControllers (0x1274D0): two plain stores of 0 and 1 become a `setne`. Behind a second test
  (`else if (missing > 0)`) they stay apart, but the test stays too.
- CStaminaGauge::Exec0Default (0x105A60): the fill's last corner is stored behind the `fstp` of its x. Pointers or
  references to the corners, used alike for x and y, leave one store too early in every combination.
- PoseFromCursor (0x5DAB0): the two frames in an array decide a stack slot; about 2,000 forms without it leave a
  branch turned round at best.
- AddHighScore (0x3B7E0) needs a value of two elements ahead of its switch, and FillStageItems (0x756E0) turns round the
  last loop's operands only.
- CStreamSound's FinishRegion (0x170A50): a read's result is used again on the way out and folds to `S_OK`. It matches
  with `return hr == 0x8000000A ? S_OK : hr;`. A test that the compiler removes only late still counts in the
  allocator and leaves no code, whereas a test of a local under a test of the same local is removed early.

### Order without code

The placement `new` templates (the Controller and CSoundBuffer records, and the global one in DirectInputWrapper.hpp)
make `_Construct`'s users wait a pass. CRouteWalkerBase, an empty class, sends the constructor 0xCC620 one pass late; a
member at 0xF8 of a sphere type (a centre whose vector class has an empty constructor, and a radius) sends it just as
late and keeps the order of every other function, but leaves the two constructors' copies for the fold where the empty
class leaves three functions. CSoundBuffer has one more for `size()`: `size()` at 0x16BA70 lies behind 0x16B9F0 like the
template tail of an object that ends there, and only `_Insert_n` at 0x16EB90 calls it, but the image holds nothing of an
object there. MUSASHI's graphics classes have a `DeleteThis` member that nothing calls, which places the deleting
destructor ([The front end's list](layout.md#the-front-ends-list)). Each stands for a declaration that leaves no code:
an arrangement of `<new>` in the headers, a base or member whose constructor only the compiler writes, or a function the
link drops.

No object of the image shows itself as the one that made stdafx.h, the header Controller and CInputDevice are built
under (`/Yc`): MUSASHI's `.bss` has no word of `/Yl`, so the order of the two objects is all that speaks for the header.

### Data

- `.bss` gaps of 4 to 16 bytes that no code reads, each defined in the object ahead of or behind it. An unused
  `static int x = 0;` keeps its slot where `static int x;` is dropped, so these were most likely statics declared and
  never used. The unread word behind each MUSASHI COM object count is one of these.
- Data in a file named by its address, because the object that defines it isn't known: the commons of
  [The release link](#the-release-link), `data_002653C4.c`, and the game's `data_XXXXXXXX` files ([Files](#files)).
- Constants of a function the link throws away, held by an unreferenced select-any pointer: lsc.c's E0004, mw_rna.c's
  E1205, "%s %d", and 0.1f, 3.0f with a third ([Data inside an object](layout.md#data-inside-an-object)).
- `fill N` in two assembly units where the original's assembler had `ALIGN 16`. ML 6.15 fills with `05 00 00 00 00`
  and `lea` chains, and the image has `jmp short` fills. The XDK compiler's inline assembler writes these same fills
  for `align 16`, so the original's MASM was of that release (7.0).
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
  statics ([CRI's own library](#cris-own-library)), and `src/CRI` hasn't been compared with them file by file either.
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

## Two CRI functions under the wrong name

- 0x13BF30, `return adxt->stat;`, is named ADXT_GetStat in `src/CRI/adx_stmc.c` and lies among adx_stmc's functions.
  CRI's SDK library has ADXT_GetStat in adx_tlk and ADXSTM_GetStat in adx_stmc. The body is most likely ADXSTM_GetStat,
  with ADXT_GetStat folded into it, and the library link pulls adx_stmc in ahead of its place through the game's calls
  of ADXT_GetStat. In the tree, adx_fs.c calls it with an ADX stream and adx_tsvr.c with an ADXSJD handle.
- 0x143A10, `return pd->nblk;`, is named ADXPD_GetNumBlk in `src/CRI/adx_xpnd.c` and has the bytes of ADXB_GetBlkSmpl
  too. adx_sjd.c calls it as `ADXPD_GetNumBlk(sjd->adxb)` in ADXSJD_GetBlkSmpl (0x13BA80) and in adxsjd_decexec_end,
  where the SDK calls ADXB_GetBlkSmpl, so those two calls are ADXB_GetBlkSmpl.
- The fix is to check each against the two bodies, write both functions in their own objects with the callers using
  the SDK's names, and carry the fold so the linker keeps the copy the image has.

## Files

- **System headers.** The game and MUSASHI take the runtime's functions from the runtime's headers, and the Windows,
  XAPI, Direct3D 8, XGraphics and DirectSound types and functions from `<xtl.h>` and `<xgraphics.h>`. Still
  written by hand in the game and MUSASHI:
  - d3d8.h's render and texture state setters (DeviceSetup.cpp, MGameGL.cpp). A unit that calls the real
    `D3DDevice_SetRenderState` or `D3DDevice_SetTextureStageState` keeps a static copy of it (464 bytes with 36
    relocations, and 176 with 11), which the fold's stand-ins aren't solved with. The real calls do give the bytes: of
    every function of both files but two, SetAddressMode (0x150170), whose setter is an inline of its own, and
    SetDefaultState (0x1564B0), where the render states can be calls and the texture stage words, which share updates of
    the dirty flags, can't all be.
  - DirectSound's 3D listener and buffer (`Listener3DBlock`, `Buffer3DBlock`). `DS3DLISTENER` and `DS3DBUFFER` hold
    `D3DXVECTOR3`, whose constructors add copies to the unit and change its code.
  - MUSASHI's two inline buffer wrappers and two texture releases (MGameGL.cpp, layout stand-ins).
  - Many `extern` declarations in `.cpp` files that belong in headers.
- **Types the image doesn't show.** The sound items' classes differ in five slots, so a shared interface would need
  types the image doesn't show. MUSASHI's DirectInput views can't include the lower library's headers (the wrapper
  units define IsEqualIID behind its first user, for their order). g_soundSystem is three game views of MUSASHI's
  sound system whose slots are DWORD forwarders.
- **Data kept as words:** ModelShaders.cpp's words, which may be real shader constants.
- **Data-only files.** Some objects of the game hold tables and no code, and their files are named by what they hold
  (the song titles, the pause screen's goals, the key names, the trick names in `data_0021C9E0.cpp`). A `data_XXXXXXXX`
  file is one whose object isn't known. Two moves wait for the next solution of the fold, because they put functions
  elsewhere in the linker's array: `data_0020C750.cpp` (the talk registry with its constructor) is the end of
  TalkTriggers.cpp, and CPlayer::CreateCurves and ReleaseCurves are the code of PlayerParams.cpp's object. CModel.cpp is
  two objects, the save manager with `data_001F97A8.cpp` (its global, which comes last in an object's `.data`) and
  CModel with the draw tables of `data_001F97B4.cpp`. Whether CharacterGridMenu's move tables (`data_0020CC6C.cpp`) have
  code is open. Nothing reads g_effectQuads' padding and g_unusedBuffer (0x20 bytes), and they have no known owner.
- **Object cuts that aren't proven.** Some files are split from the one ahead where the emitted order seems to end. A
  cut is proven only by a call forward across it, a shared exception handler block, or an order one file can't give
  ([Object boundaries](layout.md#object-boundaries)). From the lowest address: CacheCarEndingFiles and EventFiles,
  PeopleFiles, SaveMenu and CSaveMenu, TalkTriggers, MotionFile and CSysPortalManager, PlayerHalfpipe, PlayerAnimation,
  PlayerSkate, PlayerSkateFrame and PlayerRumble, on to MUSASHI's AlertableThreadEvents. RiffReader's three classes each
  begin with their Release (0x173010, 0x173480, 0x173B80) and are probably three objects, but only the edge to the
  chunk's constructor is proven (0x173040 calls 0x174310 forward).
- **Aliases.** `src/JSRF/aliases.asm` gives second names to bodies the linker folded, which the units declare
  separately, each for a reason: the folded getters (IsActive and GetState), the empty and one-instruction bodies that
  each caller's class declares as its own member (the managers' SetMember* functions, CDrawFactory's empty parts,
  CMGameGL::ClearDefaultViewport, CSquadEnemy::MustStayDown, IsInRange, `_NoOp`), CGridCursor::SetState,
  `_CallMemberFunction0` with its three signatures, the `std::string` and `logic_error` names, and heap.c's Rtl critical
  section pointers (the `dllimport` form changes RtlAllocateHeap). `Language::Get` is the name of 0x43700, which lies in
  the graffiti soul list's object and is called with that list by 0x113E90: the list's `GetHead`, kept by the fold.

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

Its members are `/Gy`, with about 390 more functions than ours, and which of them the game's older library had isn't
known. The per-file `/Ob0` to `/Ob2` flags of CRI's units, and of the runtime's, carry no mark, since a vendor's library
has makefiles of its own, but they're unproven: some of CRI's files build with `/O2 /Ob0`, the others with `/O2`.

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
