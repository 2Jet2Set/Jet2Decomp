# Where bytes land

Getting every function's bytes right isn't enough: they also have to land at the right addresses. Three things decide
where they land. The compiler emits an object's functions and data in an order of its own, which is rarely the order
of the source. The linker merges identical functions and keeps one copy, chosen by a sort. And `.data`, `.bss` and
commons are laid out by rules of their own. Everything here was measured with the original compiler and linker, or read
out of them in a debugger.

## Reading an object's order

The address order of an object's functions is what the compiler made of the source, and it follows one rule. A
function that refers to something defined further down the file is held back, or *waits*. The waiting functions come
out at the end of the object in source order, in passes: each pass emits the ones whose references are now all
compiled. So an object reads as a first run of functions that use nothing defined behind them, then one block per pass.

A file written from the top down (constructor, destructor, Exec, what Exec calls, small members last) therefore comes
out bottom first, in three or four blocks. 0x6FA70 is one example. In 0x432E0 to 0x4493D, fifteen functions are in place
and fifteen more follow in source order through four passes. CPlayer at 0x7E830 is written the same way: constructor,
destructor, the Exec and draw functions, then the small members, nine of them `inline`. Its destructor calls nothing and
comes first, `??_G` heads the waiting functions from its place behind the constructor, and the constructor and one other
function that stand ahead of waiting functions come out a pass later.

Signs to read an object by:

- **`??_G` first in its class.** The destructor is written in the class body. Move it out, `inline`, behind the
  constructor.
- **`??_G` in the middle of a run, with members behind it.** It heads the waiting functions, and those members were
  defined ahead of something they call (`AddTag` and `RemoveTag` ahead of `CSysTagManager::TransformTag` and `FindTag`).
- **A late member with a search or helper written out by hand.** It called an inline helper defined after it. Lines
  that several late functions share are one such helper (0xDC9F0: six states, one inline body, both orders of the x87
  operands). A sibling class that calls a member where another writes the lines out shows it (0x3E230 against
  0x41400). A destructor that repeats lines found in other members called an inline member defined behind it
  (stopSound), and a call written out by hand in a function that should wait is an `inline` member defined behind it
  (0x827B0's two arctangents). A plain store in a late constructor may be a setter (0x3E5F0, `setColour`;
  0x1067A0, whose file reads constructor, destructor, Exec, Draw, small members once `SetColour` is one of them).
- **A late member that only allocates.** `new T`, where T's constructor is written by the compiler, makes the caller
  wait.
- **`??_G` last although its constructor is first.** Its destructor is itself waiting. A constructor and destructor
  together in the middle of a run with `??_G` far behind means `??_G` follows the constructor in the list, waits for the
  destructor, and comes out a pass after both.
- **A class's first functions behind another class's.** The source began with that class's constructor.
- **States written in vtable order.** Those that call something come out late in a block and the rest in front
  (0xC7240, 0xF4C80, 0xDC9F0). States that call a helper which itself waits make a third block.
- **A method that seems to need a file of its own behind its class.** It calls a member that is defined further down and
  folded away, so it waited (CFadeManager's Exec0Default 0x24700, behind the constructor and `??_G`, calls PackColour).
- **Chains of waiting.** A function calling a waiting function waits with it. So count only the functions that need a
  reason of their own, and prefer the reading where those are exactly the ones with a helper written out in them. One
  constructor defined ahead of the members it calls carries every function that makes the object and everything that
  calls those. In 0x5F6B0 the four members that call nothing behind them are exactly the four that use the blend, angle
  and particle-freeing helpers, which stand at the end of the file.
- **Rings of calls.** In a ring, the original's functions come out callee before caller, except across the one call that
  is let through ([The back end's walk](#the-back-ends-walk), step 4).
- **A run of constructors and `??_G`s at the end of an object** is a list of classes, one per entry.
- **A constructor that waits can be kept in place by writing it first.** CCopSpawnView's constructor matches only when
  it comes first, because it waits for the implicit `~CDrawBase`, which then compiles at once.
- **`??_G` with an EBP frame behind the constructor and none behind the destructor** (0xEDB00, 0xE3720). It lies inside
  a `#pragma optimize("y", off)` around the constructor, and the constructor's own frame has another cause.

## The front end's list

The compiler's front end hands the back end the function bodies in one order:

- A function sits at its definition. Bodies written in a class sit at the end of the class, in declaration order. An
  out-of-class `inline` sits at its definition.
- The `??_G` of a class with a virtual destructor sits right behind the first constructor or destructor of its class
  that has a body. One written in the class counts, whether it's used or not, and puts `??_G` at the class, ahead of
  the `.cpp`. A destructor defined first in the `.cpp` with nothing in the class
  keeps `??_G` in place, and an unused constructor written in the class sends `??_G` to the waiting list, where it waits
  for the `.cpp`'s destructor. MUSASHI's factories define `CreateInstance` and `LockServer` inline below the class for
  the same reason: in the class body they come out ahead of `??_G`.
- A constructor or destructor that only the compiler writes sits right behind its first user (`??_G` first, then the
  implicit destructor), and later users find it already made. A member whose type has a constructor gives every struct
  holding it one: `D3DXVECTOR3() {}` in d3dx8math.h gives `DS3DLISTENER` and `DS3DLISTENERPARAMS` implicit
  constructors, each waiting for the next, so `CDirectSoundSettings`' constructor comes out two passes late (dsapi).
  `/OPT:REF` throws them away afterwards. A derived constructor that is in place although it's first in its file says
  the base's constructor is written in the class (0xF2710).
- A class that derives from its interface (pure members, no constructor written) has its constructor one pass late: the
  interface's constructor is the compiler's, and the class's constructor is its first user. An interface that derives
  from another costs one pass more. So the end of a MUSASHI object shows the bases. CControllerItem, from
  IControllerItem, ends in QueryInterface, constructor, `??_G`. CWindowedStream ends in QueryInterface, `??_G`,
  constructor (0x177190, 0x177220, 0x177280), which is what two interfaces give when the constructor and the destructor
  are written in that order: `??_G` waits one pass for the destructor, the constructor two for an interface on
  IBufferedFile, whose slots are the first ten of CWindowedStream's.
- The `??_G` of a class without a virtual destructor sits behind the first parsed function that deletes one, and
  `this->~T(); operator delete(this);` counts the same (CDrawFactory::Release). A deleter that is compiled waits a pass
  for that `??_G` wherever it stands. A virtual destructor would place `??_G` too, but it adds a vtable slot, and the
  vtables of MUSASHI's graphics classes are full.
- An inline member defined ahead of its caller is also emitted out of line, whether it's in the class or the `.cpp`,
  and so are `__forceinline` and `static __forceinline` ones. That unreferenced COMDAT takes a place in the linker's
  sort for the whole image ([The fold](#the-fold)). Defined behind its caller, the caller waits for it instead.
- Template instances sit at the end of the unit, in waves: first the members the unit's code names, then those their
  bodies use, and so on. Within a wave, each class's in-class members come in declaration order, then out-of-class
  members and function templates by first use. `??_9` thunks come last. The compiler gives a function template's
  instance the name of a plain function (`?WhichBit@@YGEK@Z`), so in a library object a small select-any function
  behind the first pass is a template, where the header's plain inline functions stand at the top (disk.cpp).
- The two groups of adjustor thunks in CMGameSound8 come out in an order set by the lengths of the paths given to the
  compiler, which is why every unit is built from the build drive
  ([The build drive](building.md#the-build-drive)).
  The place of a type ahead of the class counts as well: with the enum `SOUND_STATE_*` in SoundCreationEntry.hpp every
  function matches, but `QueryInterface`'s thunk goes ahead of `AddRef`'s; in ISoundSystem.hpp the order is the
  original's. Only a comparison of the objects shows it.

Placement `operator new(size_t, void *)` (`??2@YAPAXIPAX@Z`, which every `_Construct` calls) decides the order of the
vector helpers in the objects that hold a vector. In MUSASHI's sound, thread and input libraries a precompiled header
with the vector and the string in it gives the order ([Under a precompiled header](#under-a-precompiled-header)). In
CMGameInput8 it does too, but turns the string's functions round, so PlacementNew.h stands in for what puts placement
new at the end of the front end's list there, behind every `_Construct`. Its place isn't moved by defining it at the
end, `__forceinline`, `static`, `throw()`, `/Ob2`, `/Zi`, `/Gm` or the 9210 and 9466 compilers. The headers are
Dinkumware 3.10; the older 3.09 set breaks matching functions.

## The back end's walk

1. A function is compiled at its place if every function of the unit that its body refers to is already compiled.
   Otherwise it waits. References are the source's: a call that was inlined or optimized away still counts, and so does
   one inside `__asm`. Only a unit built without `/Og` keeps every function in its place.
2. At the end of the unit the waiting functions are passed over in order, again and again, and each is compiled when it
   is ready. A member comes out in the pass after its last callee, and a callee that stands behind it in the list costs
   one pass more.
3. A function the object doesn't have to define (static, inline, in-class, an unnamed template instance, anything the
   compiler writes) is compiled only if it's needed. It's needed if it's reached through the bodies of functions the
   object must define, from plain data (tables, initializer lists), or through a vtable once a compiled function stores
   that vtable. A function that is ready but not needed is set aside, and compiled right behind the first compiled
   function whose code or vtable refers to it. Several are compiled in the order they were set aside, each followed by
   what it brings in. A function that is expanded inline everywhere and has no reference left is never compiled: an
   inline destructor expanded into `??_G` leaves no copy, even though `??_G` waited for it.
4. Recursion is cut first, by a depth-first walk of the call graph from the last function backwards, with callees in
   call order. A call that reaches a function already on the walk's stack holds nobody back. In a ring, the call let
   through is the one that closes the ring on that walk, decided by which function entering the ring is defined last.
   In 0x6FA70, `CCharacterGrid::SearchCellUp` comes last, which lets through `SearchCellDown`'s call to
   `SearchNextRow`. The callees of a function are taken in the order the unit declares them: in the USB stack's
   tree.cpp, the calls of `AddComplete` in another order move nothing, and with `USBD_DeviceEnumNextPending` declared
   ahead of `USBD_DeviceAbortEnum` most of the object comes out in another order.
5. Without `/Gy`, the plain functions share one section where the first was compiled, and `??_G`, thunks and inline
   functions come out behind all of them. The units keep `/Gy`.

The form of a call can move the order without changing a byte:

- `resize(n)`, which forwards to `resize(n, T())`, waits a pass longer than `resize(n, v)` (Thread,
  CMGameInput8::CreateControllers, 0x16F8F0).
- `*(v.begin() + i)` doesn't wait for `operator[]` (0x169E90).
- `it++` waits a pass longer than `++it` (CMGameInput8).
- A loop over a const list names `begin() const`, which pulls the const iterator's constructor into the second wave and
  readies every walker a pass sooner. CRiffChunk's const enumeration at 0x174060 puts `erase` (0x1741E0) behind the
  walkers.
- `iterator it(NULL)` costs that pass again, and `iterator it;` costs nothing (0x174760).
- A static inline helper defined behind its first user makes that user wait.

Padding a unit with unused declarations after its includes moves no function.

## What follows from the rule

- **A forward call proves an object edge.** A caller never lies below a callee of its own object. RotateCoord (0x1BAC50)
  calls RotateX, RotateY and RotateZ (0x1BB2E0 to 0x1BB380) in its `__asm`, so MUSASHI's matrix library is two objects.
  The exceptions are `??_G` ahead of an inline destructor and a call bound to a different declaration. D3D declares its
  API globally in `d3d8.h` and defines it in `namespace D3D`, so a call to a function defined further down finds only
  the global declaration and doesn't wait (`D3DDevice_Reset`, `SetRenderTarget` and `SetViewport`, as in the XDK's
  d3dbase.obj). Repeating the declaration inside the namespace would make them wait. Any library that defines `extern
  "C"` entry points inside a namespace behaves this way.
- **A backward call proves an edge** when the caller neither expands a small callee nor knows its registers, because it
  hasn't seen it compiled. The curves lie in three objects for this reason: the cubic curve's constructor calls its
  base's constructor 0x15F1C0 as a function it hasn't seen, so objects start at 0x15F1F0 and 0x15F390.
- Users of a template instance, of a `??_9` thunk or of `new T` with a compiler-written constructor wait until the end
  of the unit. An original that has such users in place didn't use the template there.
- The `??_9` thunks of a table of member pointers stand at the end of the first pass. In the middle of one class's run
  they say it's one object and where pass one ends (0xCBCD0 to 0xCD1DF), and a function behind them waited (`MakeArmed`,
  0xD4F40).
- An `inline` member held late is an ordinary member defined ahead of something it calls (0x86FA0). A function the
  object both expands and keeps out of line is an `inline` defined behind its callers, which wait for it (CPlayer
  0x7E830, 0x827B0's arctangents). Its header can declare it `inline` as well: an object that sees no body calls the one
  copy (TextLength, 0xFE690). It can also stand where a plain function would, ahead of its callers: FindTalkCharacter
  (0x6C610) lies among CTalkRegistry's functions, and TalkCharLive's behind it expand it, which makes the two classes
  one object. A forced-inline copy wrapped by the real function hides the reference. `/Ob2` gives the same shape.
- An `inline` destructor that `??_G` expands leaves its own copy under `/Ob1` only when the same object also uses it
  directly: in the constructor or destructor of a derived class, for a local, a global or an array, or in a `throw`.
  g_stageRegions keeps ~CStageRegions's that way. A derived class that is only declared, or whose bodies stand unused in
  a header, doesn't count. ~CPeople (0xC2470) and ~CModel (0x48180) are expanded and kept in objects that show no such
  use, so these are built with `/Ob2`, where a plain destructor is expanded and kept.
- Under `/Ob2` (MUSASHI's libraries but graphics and curves) a plain destructor is expanded in `??_G`, and the link
  throws its own copy away, so only the order shows it. Compiled at its place and first to store the vtable, it puts
  `??_G` right behind it (0x176D30). Behind the constructor, it makes `??_G` wait a pass (0x163410, 0x164C00, 0x1655A0,
  0x166CA0). In the class or `inline` it's expanded too, under either flag, while it's short enough ([Inline
  expansion](compiler.md#inline-expansion)), and leaves no copy (the factories', 0x167E70 and 0x176150). A longer one is
  compiled behind `??_G`, which calls it.
- A destructor defined right behind the constructor waits for the `??_G` that calls it, and comes out where the image
  has it (gpdsp). A destructor that calls a member defined behind it waits for that member, and `??_G`, behind the
  constructor, waits for the destructor, so a file written constructor, destructor, members takes three passes. A
  template instance that the destructor's pass brings in lies between the destructor and `??_G` (0x179A50: clearing
  member, destructor, the vector's `_Xlen`, `??_G`).
- A class that leaves its destructor to the compiler has `??_G` waiting and then that destructor. Several such classes
  give `??_G`, destructor, `??_G`, destructor, and identical pairs fold. A compiler-written destructor that is only a
  jump to the base's lies in another object than the base, where it would otherwise be expanded (0xC23D0). In a derived
  class that leaves its destructor to the compiler, that destructor is a jump the linker folds away, so `??_G` looks
  like the last function of the object (the CModel subclasses).
- A virtual member between the destructor and `??_G` is inline, set aside until the destructor stores the vtable
  (QueryInterface 0x173370, 0x173A40). A member written in the class comes out only behind the first function that
  stores the vtable, so a twin pair kept at an address among a class's own functions has to be defined out of line
  there. CAlertableThread's slots 5 and 8 (0x17B840 and 0x17B6D0) are defined among its members, and CMThread's twins
  fold into them.
- A MUSASHI COM class derives from a `novtable` interface whose constructor only the compiler writes. The class's
  constructor waits a pass with `??_G` behind it (0x1667D0, 0x1766A0, 0x1772C0, 0x178C40), and a member that makes an
  object of its own class comes out later still, behind `??_G` (0x1663E0). Eleven of MUSASHI's sound and input objects
  are written this way.
- Nothing of an object follows a `??_G` that waited for a plain destructor unless it waited too. A function there that
  calls nothing and has a member of the next object's class is the next object's first function, with the earlier copy
  folded into it (`Release` 0x165570, the handle getter 0x179A20).
- An empty destructor folded into a twin elsewhere still places `??_G`: defined behind the constructor it puts `??_G`
  last (0xCD890). A kept empty destructor behind a waiting function was written by the compiler behind the first
  function that stores the vtable (0xE7EB0).
- A class defined in the `.cpp` ahead of the object's own members puts its vtable out ahead of all the code, in
  definition order. CSurface.cpp defines its surface classes ahead of their methods for this reason.

## Fixing an object's order

Replayed from the front end's list and each body's references, the rules above reproduce the emitted order of every
function of every C++ unit in the tree. Moving one entry of the list, or dropping one reference, and replaying predicts
the new order exactly. So the single change that puts a function in place can be found by trying each such edit and
then reading it back into source (CSoundBuffer needed its constructor ahead of its destructor).

Suspect things in this order: where the destructor is and what's written in the class, a helper written out by hand
that was an inline function defined later (try the block as an inline member and keep the form that gives the bytes),
constructors and destructors written by the compiler, which overload or iterator form a call names, and where the
object ends. Bytes move with definitions (symbol numbers, callee order), so while some functions don't match, order and
bodies are one problem.

- A library unit takes its library object's order, with its declarations where the library headers have them. A header
  `__inline` function is inline in our shared header too, and each unit that calls it without expanding it keeps a copy
  ahead of its own functions (mcpbuf's GetStatus, BytesToSamples). A constructor the library defines but the image
  lacks was `__inline` at its place, which sends `??_G` to the waiting functions there (dsapi's voice and buffer
  settings). With no constructor in the class, `??_G` follows the destructor at once. Six of CDirectSoundBuffer's
  setters are inline behind the class in the XDK header, and they wait for the voice's methods defined further down.
  DSound's precompiled header doesn't order its code: the same file compiled with or without `/Yc` or `/Yu` gives the
  image's order only in the library file's own order. XDK 4361's own objects show the emission order and what the link
  drops, for example `??0DS3DLISTENERPARAMS` as `mov eax, ecx; ret` in its dsapi.obj.
- A `static __forceinline` function of a header leaves a copy in each object that calls it. The copy stands at the
  function's definition, ahead of the file's own code, when the header is compiled with the file. When the header is a
  precompiled one (`// Pch:`) it waits for its first caller, but only so long: once enough code has gone by, the
  compiler writes the waiting copies out there. XAPI's own thread.obj and launch.obj have KeGetCurrentThread and DmTell
  right ahead of their first callers, so XAPI was built with a precompiled header. The tree's copies stand ahead of
  the code: with `xapip.h` precompiled, thread.c's KeGetCurrentThread comes out ahead of RaiseException, which
  doesn't call it.
- A copy that several units carry is claimed in the unit whose functions lie around the kept address (hrtf's
  FloatToLong). The other units keep copies without an address, where their callers need them to wait. Claimed in the
  wrong unit, a helper leaves that unit a function short.
- Members of two classes with one body: the kept copy is the class's that surrounds it, defined there
  (CAlertableThread's slots 5 and 8). CMGameInput8's shared AddRef is CFileStream's copy and the first function of
  CFileStream's object: the library's shared AddRef, written inline, comes out behind the constructor in CFileStream and
  behind the destructor in CLoopingStream, so the kept copy is CFileStream's, defined out of line ahead of the rest of
  FileStream.cpp.
- Template instances with the same code: the place names the instance (`erase` 0x16E2C0 is the queue list's, `fill`
  0x179B60 the children vector's, CMGameInput8's `??_G` length_error's and `_Xlen` the device vector's). Vector helpers
  of other element types fold across objects: 0x17AB10, 0x17AB40 and 0x17ABC0 are called from ten objects, and the
  instance whose address is kept has to be named first. `??_Glength_error` (0x160E80) and `??_Glogic_error` are twins:
  `~logic_error` stores the vtable, so `??_Glogic_error` is emitted behind `what` and `??_Glength_error` at its own
  place, and the claim names length_error's.
- A kept `??_G` behind the kept destructor of a pair run is a later class's twin, claimed with `// Symbol:` (0x862B0,
  0xC4CF0, 0xC6B90).

Correct the claims before reading the order.

## Object boundaries

A file named `unit_XXXXXXXX` is a range not proved to be one object. The tree has none, but most cuts between files are
unproven ([Files](open.md#files)).

A cut placed where the emitted order seems to end is unreliable, because the waiting half of an object can be most of
it. A function behind such a cut that looks like a fresh start is usually one that waited: 0x432E0 to 0x4493D is one
object even though its order seems to end three times. Before cutting, lay the whole run of addresses out class by
class and ask whether one file gives it.

What shows a cut:

- A late function. Waiting ends with the unit, so the object ends behind its last waiting function, and a function that
  calls nothing behind the last block starts the next object (0xDF1F0).
- A caller below its callee, or a caller treating a callee as one it hasn't seen.
- Identical code that doesn't merge inside the range.
- An order one file can't give. LoadEffectsImage (0x168130) calls DirectSound's methods, inline functions of the
  precompiled header, so in the file of CMGameSound8 it would come out behind the members that name none (0x168230 to
  0x168310), and in the factory's ahead of them. It lies between the two objects as one of its own.
- Table strings behind another run of function constants (FileManager's readers, and CRI's adx_tlk2, adx_inis, adx_baif,
  adx_bwav, adx_bsps, lsc_crs, lsc_err, lsc_svr, mw_rnatm and sj_utl).
- Interface ids right behind one vtable (CMRIFFFile, Event, Thread).

What shows one object:

- Members of one class on both sides.
- A caller whose registers match only with the callee in its unit.
- An exception handler block pushed from both sides, since the linker folds handler blocks only inside an object. In the
  original, 117 handler blocks are pushed by more than one function, and all but two lie inside one object of the tree.
  CMission (0x4A910 to 0x5BCDF) is proved this way: 0x1872E8 is pushed by eight functions from CMission's constructor on
  plus the character-select constructor 0x58240, and 0x18744B by seven from 0x4C200 on plus StartCanFlight and
  StartCanCatch (0x56830, 0x568F0). Written as one object it emits in the original's order, and `.text` has the
  original's size.
- A function claimed in one file lying among the other file's functions, nearly always a waiting `??_G`. Join the
  constructor and destructor first. CEndingPictures, CLensFlare, CArmKaijin, the ADX stream manager, CSoundSources and
  MUSASHI's class factories are whole this way.
- A constructor that waits for a member defined behind it: CCharacterSelectOverlay at 0x11AC40 (InitCells),
  CGraffitiCreator at 0x127E60, and CStageObjectManager with CStageSpawnGroup at 0xBAC20 (an inline member that frees
  the manager's slots).

Joining a cut that isn't proven changes no byte (measured on 30 pairs that compile as one), so bytes don't decide a cut.

MUSASHI's graphics library has an object for each class, which ends in the member of the factory that makes the class or
in the class's `Release`. The drawing objects (0x156D60 to 0x15EB70) are 21 of them, and the linker by itself gives
their order: linked from a library with a root that names only CreateDrawFactory, they load as the image has them.
CDrawFactory's vtable brings the seven classes in the reverse of their `Create` slots, then `Setup`; `Setup`'s object
brings the interface ids, an object without code; and the classes' vtables bring the derived classes' own slots, whose
objects therefore lie behind `Setup` in the order of the classes (CTextQuadDraw to CBufferEntryListMesh).

The graphics object (0x14CDB0 to 0x1564A0) is 21 objects, and they load as the image has them from MGameGLCreate alone.
CMGameGL's 122 slots, read from the last one back, name the frame's object first (0x1E0), then the buffers (WrapBuffers,
0x1D8), the vertex shader (0x1D4), the textures (0x1D0), the light of the scene (0x1CC), the texture stages (0x1C8), the
render states (0x1C4), the materials (0x1BC), the points (0x1B4), the stencil (0x1A0), the font (0xF4), the gamma ramp
(0xF0), the surfaces (0xE8), the light object (0xE4), the pixel shader (0xE0), the view volume (0xA4) and the projection
(0x94). So CreateBuffers (0xD8) and CreateVertexShader (0xDC) come early, because a later slot of their object is named
ahead of them. Slot 0xEC, folded into 0x167CB0, is in the surfaces' object or ahead of it: defined in DeviceSetup.cpp it
loads that object six places early. The data agrees: each object's `.data` and `.bss` lie in the same order
([`.bss` and commons](#bss-and-commons)), and g_minusOne (0x22E608) is the end of MMath's.

## The fold

Every game function is its own COMDAT (`/Gy`), and the link is `/OPT:REF` with its default folding of identical code.
The linker keeps one copy of each set of identical functions, and the others take its address. Which copy it keeps
looks arbitrary from outside, but it is fully determined, and this is how Link.Exe 7.00.9290 decides it.
`tools/icfsim.py` models it over the last link's objects in load order and compares the keepers it predicts with the
linker's listing; a change that adds or drops a COMDAT can be tried against the model before the fold is solved again.

### The arrays and the sort

- There is one array per section name (`.text`, `.text$x`, `DSOUND`, `.XPPCODE` and so on). COMDATs are appended to it
  object by object as objects are read in link order, each object's in its emission order. A public name that an
  earlier object already defined stays out, so the first object to define a name keeps it in every build. `_$E` names
  and empty sections stay out too, and static COMDATs stay in. A library member brings every one of its COMDATs, used
  or not.
- The fold (the function at 0x4487D0, run by `/OPT:REF`) makes up to two passes over the arrays of code (0x49342C holds
  the 2). In a pass, an array is sorted and folded, and sorted and folded again while the last round folded something,
  twice at most. The sort is `msvcr70`'s `qsort`, keyed on the relocation count and the size alone. Sizes include
  padding, so game functions step by 16 and there are few keys: 1,480 distinct keys for 8,638 entries, and 1,277 entries
  of 240 different bodies all under the key (0, 16).
- The function at 0x4496B0 folds a run of equal keys. Each entry that is live (flag 0x2000 in its contribution) and not
  already folded (0x4000) takes every later live twin. The comparison at 0x449790 checks size, flags, the COMDAT
  checksum when both have one, the bytes and the relocations, comparing a relocation's targets the same way, with marks
  against cycles. From the second pass on, each entry gets a hash of what its relocations reach (0x448700, leaving out
  `.debug` and `.pdata`), and only entries with equal hashes are compared.
- The survivor is the first live twin in sorted order. Dead entries, which `/OPT:REF` discards afterwards, take places
  in the sort and so move other entries, but a dead copy that sorts first never takes a live twin's references: only
  live twins compete. A body kept at the place of an object that never calls it is that object's external definition,
  not a folded static (ds_alog is called only in i3dl2 but kept at 0x1A27AE, in dsmath's place).
- Nothing outside the twins' keys and places matters. Swapping neighbours or making a function longer moves almost no
  keeper. One COMDAT more or fewer anywhere moves about 40 to 50 of the 120 to 130 kept copies, because it moves every
  midpoint of the sort, so the "folded functions kept elsewhere" row of a single link says nothing about any one unit.
  The count of extra entries alone predicts nothing (anywhere from 0 to 900 entries, with no peak over the noise).
- A perfect set of keepers decides only 5 to 16% of `.text`'s bytes at their original addresses; the order of objects
  and the sizes of slots hold the rest. But an array that gives the right keepers gives the right bytes.

### Three classes

The first two pivots cut the array of `.text` into three classes that are sorted apart: the small entries (keys up to
(0, 108)), the middle ones (up to (4, 58), the key of the array's last entry, which is the first pivot) and the large
ones. A class sees nothing of the others but how many of their entries stand among its own, so each is solved alone
with the other two held.

The classes stay apart as long as three things hold: each keeps its count, the last slot keeps its key, and the slot in
the middle of the array, a sample of the first partition, holds a small entry. A change that adds small entries behind
the middle and takes as many out ahead of it moves the middle. Taking two large entries from behind it for each small
one ahead of it puts it back: the array is then two slots shorter and its middle one slot earlier, on the entry it held.

### How qsort places a twin

`qsort` leaves a range of all-equal keys as it is, so the order of a run of twins comes only from swaps made while it
still shared a partition with other keys. A partition takes its pivot from the range's first, middle and last slots
(the top one clamped between the keys of the array's first and last entries), and makes a two-pointer pass: counting up
from the bottom, the i-th entry above the pivot trades places with the i-th entry at or below it counting down from the
top.

What that means for a run of twins: the entries below a crossing receive a descending stream from just under the
previous crossing, lowest slots first. A run's front is made of the heads of those streams, so a keeper is usually the
highest twin below some boundary, and rarely the array's first. A stream swapped at two levels comes back in ascending
order. The keepers read off the image therefore give the crossings: the graphics objects' seven keepers from 0x14D080 to
0x1532F0 all agree on a crossing between indexes 6150 and 6254, and 0xAECC0 and 0xAEE80 put another at 2621 to 2631,
0xB3DE0 at 2675 to 2705.

A partition only asks whether an entry is at most its pivot, so a range can be solved on its own. An entry whose key is
inside the interval a range was handed, and which stands in that range's span, stays on its side of every pivot above,
unless a pivot sample of a range above lies among them. That is how the fold's stand-ins are found: a range is sorted
alone (a few hundred entries), scored by how far the wanted copy stands behind each rival ahead of it, and stand-ins
are slid along one boundary at a time. Where a range has no stand-in in its span, one is added together with whatever
single edit elsewhere (usually removing another stand-in) leaves every other set as it was. Ranges are solved from the
top down, each settled range staying settled; searching the whole array at once reaches only about 99 of 129 sets.

### The stubs' range

The range of the key (0, 16), where the empty functions and one-instruction stubs live, is sorted in two steps. First,
the stubs behind the count of stubs pour into the slots of larger functions ahead of them, last first. Then the
functions smaller than a stub leave in stages. Each stage's pivot is the larger key of the two rightmost smaller
functions still in the range (when the range's middle slot holds a stub), and each stub in the first slots, as many as
the stage has functions, trades with one behind it, the last stub with the leftmost. A stub past the last stage's slots
stays where it is.

0x11C80 shows the arithmetic. Its wanted copies stand at slots 26 to 30, 0x11C90's at 31 to 40 and 0x1434B0's at 42, and
they have to land ahead of a rival that stays at slot 328. That takes a first stage that ends exactly at slot 43, whose
17 leftmost functions behind it stand ahead of the rival. A pivot of (0, 5) or more can't do it, because the 39 real
functions of five bytes or less stand behind the rival. A pivot of (0, 4) can: seven real functions and 36 stand-ins, 17
of them between the end of the stages and the rival. The range's middle slot must hold a stub, since a five-byte thunk
there would make the first pivot (0, 5). The stand-ins behind the last real small function get their keys in pairs from
the right: (0, 4) twice, then each later stage's pivot twice.

0x167CB0 is the hardest case. Its dropped copy stands at slot 351 and the wanted copy is poured in at slot 773. The only
move that reaches a stub that far is the stub in the middle of a stage's range going to the slot of the second-last
smaller function. Twice the copy's slot, less the functions taken out before that stage, must exceed the wanted copy's
slot, and every real small function behind it must be gone by then (at least 97). So the copy is defined behind
CMGameGL's last members (DeviceSetup.cpp, slot 446), with 19 stand-ins at the last gap ahead of the dropped one. The
stages are then (0, 4), (0, 5) and (0, 8), 132 real small functions in all, and the next stage's range ends at a (0, 10)
stand-in placed at the gap whose slot is twice the copy's less 132. The set-up has to stay clear of a few things: a far
landing slot in the first stage (the real (0, 9) function at slot 2 would land far right and stay there), dead small
functions of nine bytes or more inside the first three stages' slots, one on the middle slot of a range that only trims
stubs (it is pulled into the next pivot), and any small function of nine bytes or more behind the target. The stages end
at slot 186, ahead of four rivals of 0xB3DE0 at slots 194 to 208.

### What the original's array held

The original's array held functions the image can't show: every unused COMDAT of each library member the link pulled in,
and one unreferenced out-of-line copy of every used `inline` function of the game and MUSASHI (1,255 entries of ours).
With the XDK's library entries in, the top pivot is (5, 112), the key of the array's first entry, and its crossing lands
where the kept copies of the graphics objects' stubs put it. The keys between (0, 576) and (1, 9) are all library
functions, which aren't padded to 16.

Declaring a helper `static` doesn't take its copy out: it stays in the sort as a static COMDAT (measured with
ApproachVector and ReadLastModelKind as `static inline`). Only an unreferenced function that isn't inline disappears
when it's made `static`. A static function with a folded body still
competes in the sort without appearing in the map (CRI's empty table entries took the place of 0x11C90).

The library units define their members' unused functions in member order. The XDK 4361 members match the game's
library in size for 315 of the 318 functions both have, and hold 114 unused functions in xapilib, 121 in libcmt and 10
in xgraphics. heap.obj's RtlpCheckBusyBlockTail is left out, because it reads a name nothing in the link defines. A
member that holds only discarded code is a unit of its own (compstr.c). XAPI's lcompat and the runtime's vswprint,
vsnprint, wcsicmp, wcscat, towlower and iswctype are such members, pulled in by XAPI's unused code. A library search
loads each one somewhere among its library's other members, the image doesn't show where, and each stands where the
sort keeps the original's copies (lcompat as the last of XAPI's).

The rest are stand-ins ([The stand-ins](open.md#the-stand-ins)): unused naked functions, one per line, built with
`src/fold.h`. Each is a unique `mov ecx`, one `mov eax, OFFSET self` per relocation, `nop`s up to the size and a `ret`
(no `ret` under six bytes, raw bytes under five), and each file is marked `// Layout: stand-in`. The game's are
`fold_<object>.cpp` files beside the object that say `// LinkBefore: UNIT` in their first lines, and `tools/link.py`
places such a unit right ahead of that object, several in the order of their names. One can stand ahead of another.
Because they sit at object boundaries, no matched unit is touched. A library member's stand-ins are part of the member,
as its unused functions were: a `fold_<object>.h` beside it, which the member includes ahead of everything else, so a
library search that loads the member loads them too. The header ends by including `src/foldend.h`, which takes back
fold.h's names and the size optimization fold.h turns on, because a member built for speed (CRI's `/O2`, MUSASHI's
`/Ogityb1`) pads each function to 16 bytes and the sort counts the padded size. Compiled and linked for real, the
stand-ins give the array the model builds and the keepers it predicts, for every set that can be named.

### Moving an object without solving again

An object can move in the load order without the sort being solved again. The sort's result stays the same as long as
every partition sees the same pattern of smaller and larger keys, slot by slot. So the object's entries are landed on a
run of stand-ins between two objects of its new neighbourhood, and the slots they leave stay behind as stand-ins of the
same keys. An entry that lands on a different key costs the sets under the deepest partition both keys pass through.
To repair that, a stand-in elsewhere whose key goes the same way takes the displaced key, chosen so that the sets that
rest on one sample keep it (a copy that reaches its place only as a partition's middle element, such as 0x3E210), and a
search over the remaining stand-ins repairs the rest. Objects are moved one at a time: seven members holding only
unused functions were moved this way from the array's end into their libraries' runs. The array's last slot is a sample
of the first partition and has to keep its key, so the stand-ins behind SseHelpers' entries
(`fold_SseHelpers_end.h`, included last) hold those slots.

### Repairing the stand-ins after a change

A slot added or dropped inside an object (a helper written out or turned into a macro, a getter given a body) moves
every slot behind it by one and changes 40 to 98 sets. The stand-ins are repaired for it without solving the ranges
again, in three steps scored by the model, which sorts the array in 0.4 ms.

1. **The length.** For a dropped entry, a stand-in of its key goes in at a gap near it; for an added one, a stand-in
   comes out. Every slot outside the stretch between the two then holds what it held. How much the stretch costs
   depends on its length: over 120 random drops, a slot of the same key put back one place away kept every set 93
   times in 100, five places away 73 times, twelve 57, twenty 40 and eighty 8. A stand-in can stand only at an object
   boundary, so a few sets are usually left wrong.
2. **The partition that departs.** Each partition on the way to a set's key (298 of the sort's 1,296) is described by
   its range, its pivot and the three entries it samples. The shallowest one that differs from the solved array's
   names the key interval where something moved. It is nearly always a middle sample that became its neighbour,
   because the stretch pushed a stream of poured entries along by one.
3. **One edit at a time.** Every stand-in whose key lies in that interval is tried at every other gap and under every
   other key, every other stand-in is tried under the interval's keys, and so are the stand-ins near the change and
   near the wrong sets' copies. Keys are tried one per cell, a cell being the keys that no pivot on the way to a set
   tells apart. An edit is scored by the sets it leaves wrong, then by the partitions that still differ, and the best
   is kept until no set is wrong.

BatchDrawRecord::DrawBatch's `SET_TEXTURE` macro is the example. As an inline helper it held a (10, 160) slot in
CBatchBuffer's run, three places ahead of CPlayer's stand-ins. A stand-in of that key at the head of
`fold_Pickups.cpp` leaves one set wrong, 0x3E210: the partition of the keys from (2, 24) to (2, 35) samples
CSquadEnemy's deleting destructor in the middle where it sampled `length_error`'s constructor. Moving one (2, 33)
stand-in from `fold_CMarquee.cpp` to `fold_MissionOverlay.cpp` brings the sample back, and the real link keeps every
set.

A change of several library members at once puts hundreds of slots under another key, and laid on the stand-ins of
before it leaves half of the sets wrong, which is what chance gives. Then the keys are searched for again:

- The array is first given its shape: each class has the count it had, and the middle and the last slot hold what they
  held. A class that is an entry short gets one more of the library's own unused functions.
- The first two partitions pour the entries of one class into the places of another, so an entry of another class shifts
  every pour behind it, and a class of the right count still gets its entries in another order. Stand-ins near the
  change take another class until each class's range gets the solved array's keys place by place; then each stand-in
  takes the key of its place. Only the functions that are new or moved stay off, and a large class closes from there in
  seconds.
- From there every stand-in keeps its place and its class and only its key changes. The classes don't touch one another,
  so each is searched alone.
- The keys of the stand-ins of every library may change, not only those near the change or in its library. With the
  game's and XAPI's alone the small class can't be closed; with MUSASHI's and the runtime's it takes minutes.
- The search starts from an arrangement with a few sets wrong, aims at one of them, puts right what that breaks, and
  keeps the best few arrangements. The count of entries stays as it is: one stand-in more, at any object's edge,
  leaves fifty sets or more wrong.
- An arrangement with one set wrong is common and often can't close. The pivots above a set's range decide it: which
  stand-ins lie on each side of them fixes the order in which the range gets its entries, and no key inside the range
  changes that. Stand-ins change sides until every set can come right by itself, and only then are the keys searched.
- The solved array of before shows what a class's passes have to look like. At a depth where the two arrays have the
  same range, the lines take, in the order of their places there, the keys that the solved array's lines have; most
  sets are then right, and a cold search does the rest. A pass whose pivot differs from the solved one's keeps the
  class open however long the search: bring its first, middle and last entry to the solved keys first.
- The range is closed in pieces, cut at its pivots. A key that stays on its side of a cut leaves the other pieces as
  they are, and with one piece closed a third to a half of all changes across the cut keep it closed, so the piece
  beside it can be tried from ever new arrangements.
- A kept copy that is far from its range's ends gets ahead of its twins as the middle sample of a range whose two ends
  hold a smaller and a larger key, or when each twin ahead of it is thrown back. Such a set is held by the slots that
  place the range's middle, not by the stand-ins beside it.
- In a block of equal keys, such as the 452 functions of (2, 32), most of them deleting destructors, the functions
  change places in two ways only. A pass with a smaller pivot takes the first slots of the block, as many as smaller
  entries stand behind them, to those entries' slots, last first. And the middle entry of a pass goes to its end when
  the entries at both ends are smaller, or to its front when the first is larger and the last isn't smaller. So the
  count of smaller entries says how far into the block the twins ahead of a kept copy are moved, and the block's two
  ends say which slot is the middle. A pass takes the entries up to its pivot out, so there are no more passes than
  smaller keys. The counts are set first, by giving stand-ins keys on the other side of the block; a search of single
  keys rarely moves twenty of them together. A set that stays wrong wants a search that measures how far its twins are
  from those slots, in the passes that still hold the kept copy. One that counts wrong sets alone gives it no direction.

### Other arrays

- **`DSOUND`** has an array of its own and four live sets of twins: the `__AddRef` thunks, `??_GCRefCount` with
  `??_GCDirectSoundSettings`, CDirectSound's and CDirectSoundBuffer's AddRef, and FloatToLong. FloatToLong is `static`
  in hrtf and i3dl2. The private headers alone give all four keepers: each object's copies are the header functions it
  uses, so what a header declares `static` decides the sort. `operator new` and `delete`, dsmath.h's helpers and
  KeIsExecutingDpc are static in each object, as in XDK 4361. The list helpers are the 4361 library's, where
  RemoveEntryList returns the entry and an empty list is seen from `RemoveEntryList(list.Flink)`. KeGetCurrentIrql is
  one public `__inline`, which XAPI's object defines first; 4361 has it static too, and with both static the `__AddRef`
  thunk is kept from mcpvoice.
- **`.XPPCODE`** has its own array of about 240 entries. The body at 0x1BDF3C is xid.cpp's XID_SyncComplete, into
  which usbdev's USBD_SubmitSynchronousRequestComplete folds. The linker keeps xid's copy when the USB objects have
  the inline functions and the unused members that the 4361 library's have: ohcd.h's pool functions, usbd.h's
  accessors of IUsbDevice, the watchdog clears, the getters of usbdev and mu that nothing calls, and mountmu's two
  public functions from a drive letter to a port and a slot. hub.cpp's data lands ahead of typeinfo.cpp's in
  `.XPP$Data` by object order.

### Things the fold does that a model has to get right

- Aliases can measure a fold but not solve one. An `ALIAS` of the kept copy for every unwanted copy (707 of them) puts
  `.text` in place up to 0x121D0, but it takes written functions out of the source, can't cover what the compiler
  writes (template instances, `??_G`, implicit destructors, adjustor thunks: 43 sets), nor a member that is expanded or
  waited for, and a static with a folded body still competes, unseen in the map.
- Twins with one name never reach the sort, because the first object to define a public name keeps it. A twin defined
  right behind the other in one object lands in place whichever the sort keeps (CSquadEnemy's slots 36 and 38).
- A public inline function in one library's object keeps the same function of every later object out of the array, and a
  static one doesn't. The XDK's libraries have the kernel header's inline functions static (KeGetCurrentIrql in seven
  of dsound's objects), so each object that calls one has a slot for it.
- `/verbose` names some twins by an alias, a `??_E` or a bare section name, so a model that looks a set's members up by
  name alone leaves ten of the 149 `.text` sets out. The twins are found by the object and the section's bytes.
- `DSOUND` is sorted as an array of its own, which has no stand-ins. Two functions of dsound.lib that the image has no
  use for, IDirectSound_QueryInterface and CMemoryManager::DumpMemoryUsage, stand in it and count.
- The `??_G` and destructor pairs of classes made in turn are two sets of twins, picked apart. The kept destructor can
  be another class's than the kept `??_G`: Shot keeps CTankShell's (0xC5800 and 0xC5820), and the original's
  bytes need the destructor of the first or second class with that `??_G`, or the fourth class's `??_G` with that
  destructor. Only the array changes that; no source order does.
- `??_9` thunks are named by vtable offset alone (`??_9@$BLI@AE` is 0xB8), so the first object's is kept by name. A lone
  thunk is the one slot its object's tables use that no earlier object's do (0xF5E60, slot 46, puts CArmed's
  tables at the end of CPlacedEnemy).
- A system header's inline functions come out at the top of a unit, in the header's order, wherever the unit uses them,
  and their places count. CVertexBuffer has d3d8.h's two buffer methods and D3DResource::Release there. Every unit that
  sets a state has a copy of d3d8.h's D3DDevice_SetRenderState at its top (464 bytes with 36 relocations: SceneLights,
  TextureStages, RenderStates, PointSprites, StencilShadows and DeviceSetup) or of D3DDevice_SetTextureStageState (176
  with 11: TextureStages, PointSprites and DeviceSetup), and one that reads it has D3DDevice_GetRenderState or
  D3DDevice_GetTextureStageState (RenderStates, PointSprites). All of them count in the fold. Defining `D3DINLINE` as a
  plain `__forceinline` keeps the copy (public) and moves the unit's code.

To check a model against the real thing, break Link.Exe at the `qsort` in 0x4487D0 and read the array before and
after. A `/verbose` link lists each fold with the survivor first, and names a folded `??_G` by its `??_E` alias.
`/verbose:icf` is a syntax error in this linker.

## Exception handler blocks

A function with unwind actions gets a COMDAT of its own in `.text$x`: the funclets, then `mov eax, offset funcinfo; jmp
__CxxFrameHandler`, which the function's prolog pushes. The funcinfo, in `.xdata$x`, points back. `.text$x` has its own
array, 654 live entries from our objects, built in each object's emission order. A block is appended when the linker
reaches its own symbols, and only where its object's copy of the function is the one the link takes.

Twin blocks reach different funcinfos, and funcinfos are data, which never fold. So twins fold in the first sort of the
first pass or never, and only inside one object: 135 sets fold, and none of the 38 sets across objects do. Each block
kept apart costs `.text` its 0x20 slot. The keys are few ((2,10) 14 times, (3,18) 351, (3,21) 167, and a tail up to
(15,153)), and the first partitions decide whole stretches of the array at once: each sends a stretch of blocks into
the slots of others, last first, which turns every pair in it round. One entry more or fewer ahead of the middle turns
the first pivot from (3,21) to (3,18) and every (3,21) pair behind the crossing round.

The original's kept copy is read from the funcinfo its block loads, not from where the block lies. Funcinfos are laid
out in emission order, so the `mov eax` operand names the twin. Twin blocks that stand side by side in an object leave
the block where it is whichever copy is kept, and differ only in that operand; judging by a block's neighbours gets 3
of 134 sets wrong. The original's extra entries can only be unused functions with unwind code. The
`src/JSRF/unwind_*.cpp` files hold them as naked functions in section `.text$x`, with `// LinkBefore:`: (3,18) and
(4,32) ahead of ActMan, (3,27) ahead of CFullScreenView and VersusModeSelect, (3,24) ahead of TutorialPage, (3,21)
ahead of VersusMenu. No arrangement of four or fewer is known that gives every set. A change to the order of functions
with unwind code moves the sets: when only handler blocks and the addresses the prologs push are off, these places are
what to solve again. An entry swapped for a nameless one is no twin, and its set falsely looks solved.

Of the libraries the game links, only libcpmt has unwind blocks at all (its string.obj holds the two the tree has), and
in the XDK's libraries every block follows its function. The June 2001 linker keeps the same copies in every set and
lays out every function alike: its `qsort` is different code with the same sort.

## Data inside an object

Objects keep one order across all sections, so data addresses rise with code addresses. Data used everywhere and with no
code of its own is a data-only object (`src/*/data_*.cpp`). `match.py` checks every `// Address:` definition, and a
data note is read from the `data` rows of `match.py UNIT --json`.

- `.data` is contiguous and in definition order, so a symbol slightly off is a gap in that object. All-zero
  initializers go to `.bss`, so a run of zeros inside `.data` is padding or the tail of a table.
- Data of 0x40 bytes or more is aligned to 8 whatever its type, and so is the `.data` of its object. A table like that
  at an address not divisible by 8 belongs to two objects. Small definitions ahead of it that don't fit are another
  object's, and the gap is padding (0x20CC6C). A step of 4 in the shift ahead of such a table, or one starting on 8 in a
  run not aligned to 8, opens the next object (0x221A48, 0x2259B0, 0x1F7088, 0x1FA1D8). An object whose `.bss` holds
  such a table starts its `.bss` on 8: svm.obj's opens at 0x2615E8, behind mw_sdds.obj's single word, with its 0xE0-byte
  table 0x10 in.
- A table belongs to the object that its neighbours, its alignment and the place of its strings leave, and then to the
  one whose class reads it. `.data` and `.bss` have the same order of objects, so one settles the other: the player's
  parameters (0x215790) and the zero ones among the combo lists they end with (0x257C68) are one object with
  CPlayer::CreateCurves, and the word ahead of those in `.bss` is the last of CPlayerInput's.
- Tables with equal counts, one behind the other, are parallel tables of one index: 18 glyphs, their 18 places and
  their 18 sizes (HudLayout.cpp). The 8-byte alignment shows where each begins, also where the code reads it only
  through later elements.
- The two-corner quads that the screen is faded with are `align(32)` (0x1EBFE0, 0x215740). One leaves a gap ahead of
  itself inside its object, and puts the whole `.data` of its object on 32: the zeros between CEventPlayer's last
  vector and CEventCamera's viewports (0x1EBF08) are that gap, not the tail of an array.
- A definition inside another's extent is a member read as a global (`g_fontSheets[0].cellHeight`). Overlapping
  definitions are one table of the wider type. A loop's end pointer (`cmp edi, 0x2259ac`) counts as a use.
- An inline constructor folds into `.data`, including any constant stores ahead of a call, and a vtable pointer in
  `.data` means one (`g_SaveData`, the region managers). The global's bytes come from that constructor, so a pinned copy
  of them (the vtable written as a string literal, list heads as self pointers) is a stand-in. CSysRacePathManager has
  the other managers' inline constructor and folds to the same 0x14 bytes. `#pragma bss_seg(".data")` stops the fold and
  is wrong for uninitialized storage. Such a global comes last in its object's plain `.data`, followed by function
  statics, each a COMDAT made when its function compiles (g_ResourceManager at 0x1FA05C, then 0x50690's and 0x51780's).
- Where a zero initializer is visible, the compiler may fold reads of a static, and that shows in the code. When
  retyping a definition to make it data, `int`-to-`float` casts add code, so cast only pointers and enums.
- State tables are arrays of member pointers filled by `.text$yc`. Most entries are virtual members reached through
  `??_9` thunks, so a table can hide functions nothing calls directly.
- A global whose class has a destructor and either no constructor, an aggregate zero or a zero-only inline constructor
  gets an initializer of `push; call atexit`. An empty destructor makes both 16-byte stubs and leaves an unreferenced
  `??1` COMDAT in `.text` (g_unusedObject, g_XboxSaveManager, `??1GraffitiSoulList`, `??1LightStack`), which is one
  more entry in the code array and 0x20 more `.text`.
- `.CRT$XCU` is a list of objects. Pair the original's initializers with ours by what their finalizers touch to learn
  which object a global belongs to. Where no function of an entry's object is known, the count of initializers still
  pins the order: the start of `.data` (`g_drawFuncArgs` at 0x1EB880) lies at the original's address only with the
  original's 50 initializers. Initializer 12 (0x18ADC0, between CPlayer's and LightStack's) is CLensFlare's
  `g_unusedObject`, in `.bss`. Initializer 14 (0x18AE00, between LightStack's and CMission's) is `g_XboxSaveManager` at
  0x1F97A8: members {0, -1, 0} from an inline constructor folded into `.data`, plus an empty destructor. Both register a
  finalizer that is a bare `ret` (0x18C9E0, 0x18CA00). Language's initializer at 0x18AEB0 registers one too (0x18CA90),
  so it has an empty destructor, and its constructor stores a member ahead of the call that gives `videoMode`, as the
  constant stores folded into `.data` show.
- The linker starts each group of a section on the largest alignment any object contributes to it, so the `align(32)`
  scratch pad puts g_lpActMan, the first word of `.bss`, at 0x22FCE0. An assembly unit can't give its segment that
  alignment, so such data is written in C++ (Globals.cpp, with explicit zeros in address order). An empty section
  still aligns what follows. In code the linker fills the gap behind a contribution with `int3`, but behind an empty one
  it leaves zeros: the six bytes between the kernel jumps and MUSASHI's first function are all `int3`, so no object with
  an empty `.text` was loaded between them. MASM's `.model flat` gives every object `.text` and `.data`, aligned by the
  processor directive in force at `.model`: 4 under `.386`, 16 under `.486` and later. An empty paragraph-aligned
  `.data` still pads what follows (ulldvrm's, with crt386.inc's `.386` ahead of `.model flat`), and a data-only member
  follows its user (constpow behind tenpow) so that it pads nothing.
- `.rdata`'s own group opens at 0x1C4160 with d3d8.h's tables, which are aligned to 8. So some constant is `align(32)`:
  a select-any one the link drops would do. The image does not show which it is (InputStateTables.cpp has the mark).
- D3D's initialized data is plain `.data`, in link order with the game's (g_SlotMapping, then math.cpp's 0.47f and
  1.47f, at 0x22E554). d3dver.h, included behind D3D's section pragmas, puts the build stamp in `.XBLD$V` and ends with
  `#pragma data_seg()`, and the XDK's own objects have no `D3D_RW`. D3D's uninitialized globals are `D3D_URW`, written
  as plain definitions, qualified in the namespaces `D3D8` and `D3D`. `precomp.hpp` stands for both headers.
- Interface ids from the system headers are uuid.lib's (`src/XDK/Uuid`). An object's own ids lying right behind the
  previous object's vtable open the next object (CMRIFFFile, Event, Thread).

`.rdata` comes out in the order the back end compiles whatever puts it out:

- A constant or string comes out with its first user, and a vtable with the first function that stores it, so vtables
  among constants show where constructors and destructors compiled. A class defined ahead of the code puts its vtable
  ahead of all of it, classes in definition order (VertexFormat, a base of the buffers and of the shader's declaration,
  has a header of its own so that the buffer classes stay ahead of CVertexShader). Under `/Ob2` a plain destructor stores
  the vtable at its own place (CPlayerStandIn's vtable). A compiler-written `novtable` base constructor delays the
  derived vtable, so give the base an empty constructor and destructor.
- Global data comes out last definition first, with each initializer's strings last first, ahead of the functions'
  constants. A string two definitions share is made by the first that names it, so two tables' strings can interleave,
  which two objects can't (KeyNames.cpp). A run of table strings in an order one object can't give belongs to two
  objects (the retry and continue prompts are CMissionEndMenu's own table, the pause menu's entries
  CUncoveredPauseMenu's).
- A function's statics come out when it compiles, ahead of its constants, in reverse of the order its code names them (a
  table naming others puts those first), and their `.data` likewise behind the plain data. A table behind an object's
  constants is a static of the function compiled just before (getVoiceLinePath's voice directories, behind SetVolumes's
  -300.0f; the versus page's tables; the digits of 0x12F4D0) or the next object's data (the save tables at 0x12C9D0, the
  tag sizes and digits at 0x132D60, the sound file names behind CStageSoundQueue's vtable). `.data` tells which: statics
  lie behind the object's plain data, and a function's several tables come out in reverse order where plain definitions
  keep theirs.
- A constant ahead of an earlier function's constants was first used by an inline helper's own copy, compiled at its
  place when needed and thrown away by the link (CBall::Spin's 546.0f ahead of EnterLaunchAtPlayer's constants,
  CPlayer::LoseSpeed's two thirds, the brush's centre 48.0f ahead of DrawScrollingText's). A constant later than a
  helper would put it isn't in that helper: the particle systems' angle helper takes 90.0f as an argument, so it comes
  out with ParticleColour, behind the constructor's vtable.
- A `static const` structure or array at file scope stays in the object's plain data when code reads a field of it, even
  if the compiler folds every read, so the image has data that nothing refers to (DSound's ADPCM block shapes,
  0x1B9F18). One that no code reads leaves nothing, nor does a scalar or a function's own `static const` once folded.
- The first object to define a constant keeps it, used or not. A constant kept where no function uses it was held by a
  function the link threw away, and is held here by a marked stand-in function or, for a string, by an unreferenced
  `extern __declspec(selectany) const char * const name = "...";`. The declspec has to come first: written after
  `const` in C++ it makes a plain word that the link keeps. The pointer is a COMDAT the link drops, and its string stays
  among the object's global strings, first if the pointer is defined last ("%s %d" at 0x1CA3DC). When the library's
  function is known it is written, and the constant stands in it: lsc.c's E0004 in LSC_EntryFname, mw_rna's E1205 in
  mwRnaFlush.
- `extern const __declspec(selectany)` tables are a COMDAT each and come out in reverse definition order, ahead of the
  plain data, with a string literal right behind the definition that names it (adx_fini.c). The gate checks the base of
  every section of one name, and each COMDAT is a base of its own, so only the link shows their order. Defining them
  last first is the rule (math.cpp, pixeljar.cpp, present.cpp, dxgcreate.cpp, vshader.cpp).
- A class factory's registration names and interface ids head its object's `.rdata`, ahead of the factory's vtable,
  and their three-pointer table, which no code reads, opens its `.data`. This holds for every MUSASHI class
  (DirectInput8, MGameInput8, MGameSound8, MRIFFFile, MemStream, MFile2, MEvent, MThread). Where that object is two
  files, the names and ids go in the file that makes the vtable.
- Library data files say which object owns a datum (0x22F150 nlsdata1 and nlsdata2, 0x22F198 winxfltr, 0x22EE68 util.c).
  XDK 4361's objects settle the rest: `_tls_index` is xapitls', the memory unit words pathmisc's, `_newmode` and
  `__lc_handle`/`__lc_codepage` nlsdata2's, all of crt0dat's `.bss` its own, and `_amblksiz` heapinit's. USBHUB_INFO
  ends with EndpointMemory (hub.obj's `.bss` is 0x238), and `_getbuf` counts in file.c's `_cflush`. The 0x14 zero bytes
  ahead of `g_drawFuncArgs` are the runtime's `.CRT$XTZ` and its padding.
- Two constant tables nothing reads sit between MMath's and MMatrix's constants: 0x1E0EC8 holds 182.04445f and 0.5f, and
  0x1E0ED0 holds the 16 zero bytes that open MMatrix's section, which is aligned to 16.
- A vertex shader's header word 0xNNNN2078 gives its length, 8 + NNNN * 16.

## Under a precompiled header

The XDK's D3D objects are built with one (`precomp.hpp`; [Flags](building.md#flags)), and their symbol tables show what
it does:

- The inline functions of the header form a wave of their own. First come the functions of the unit that name none of them,
  in order, then the header's inline functions the unit names (the link drops those copies), then the rest, in order. So
  a function that stands behind its neighbours names an inline function of a header, even where no code is left of it:
  D3DDevice_DeleteVertexShader comes late because it tests `IsVertexProgram(Handle)` for a debug message, FindFence
  because it takes `Age()`. A test the preprocessor makes a constant (`if (FALSE)`) names nothing. An inline function of
  the unit itself, defined ahead of its users, does not make them wait.
- Materials.cpp of MUSASHI's graphics library shows that wave whole. AllocZeroedMemory (0x150EA0), an inline function of
  Memory.hpp that the image keeps for the objects that call it, lies behind the eight functions that name no inline
  function and ahead of AllocMaterials, which expands it, and FreeMaterialSlots, which expands FreeMemory. The library's
  other objects are in order without the header.
- MUSASHI's sound and thread libraries are built with one (stdafx.h: xtl.h, vector, list, string and stdexcept).
  Functions out of the image's order without the header and with it: CSoundBuffer 5 and 1 (a twin whose kept copy is
  another object's), CStreamSound 3 and 0, SoundManager 1 and 0, CMGameSound8 1 and 0, Thread 3 and 0. The other objects
  of the two libraries are in order either way.
- What a library's own header adds shows in the functions that wait for its inlines. In the input library QueryInterface
  of the three classes with a vector (0x160080, 0x162A20, 0x163DB0) waits for IsSameIID, so SameIID.h is in the header
  (stdafx_input.h): Controller 4 and 0, CInputDevice 1 and 0. In the sound library QueryInterface doesn't wait, and with
  SameIID.h in the header the class factories of all libraries are out of order.
- A header that holds the string's class, which every container's header does through `<stdexcept>`, brings the functions
  of the string a pass sooner. CMGameInput8 and CEventGroup (1 out of order without a header, 2 with it) have them a pass
  later. Of CMGameInput8 five functions are out of order either way, and not the same ones: without a header
  QueryInterface and the vector's helpers that reach placement new, under stdafx_input.h the string's and `_Ucopy`. Of
  the standard headers `<vector>`, `<ostream>` and `<string>` put the helpers right, with or without `vector<bool>`; a
  function of the header that uses placement new or `_Construct` doesn't. So its header has what those three do to
  placement new, and not the string.
- An object under the header keeps its order while the unused functions in it are few: with stand-in lines
  ([The fold](#the-fold)) of 8,000 bytes in all CStreamSound and Controller are in order, with 9,500 they aren't, and
  CSoundBuffer and SoundManager bear less than 5,000.
- `D3DCONST` data (`extern CONST DECLSPEC_SELECTANY`) of the header goes only into the objects whose code names it, dead
  code included (D3DDevice_SetTile's check of the pitch puts `g_TilePitches` into d3dbase). The object that makes the
  header has all of them, the last defined first. The link keeps the first object's copy, so D3D's read-only data runs
  d3dbase's own, then what is left of precomp.obj's (g_MinFilter, g_BytesPerUnit, g_UnitsOfElement, g_IdentityMatrix),
  then state's.
- A unit's own select-any tables come out in the reverse of their definition order, and static constants of the header
  ahead of all of them (the guard band's, at 0x19A040).
- Uninitialized data comes out in the reverse of the order the unit first names it, so the definitions stand at the
  top of the file, the last in memory first. 0x40-byte tables still lie on 8.
- `/Yl` with `/Z7` puts a word with the name `__@@_PchSym_...@d3d8` into the `.bss` of the object that makes the header.
  Every object built with the header asks for the name, so precomp.obj loads right behind the first member of the
  library, and its word is the one at 0x264B7C between the USB stack's `.bss` and MUSASHI's.

## `.bss` and commons

- The XBE has no `.bss` section. It is the zero tail of `.data`.
- A plain `T x;` in C++ is placed by a hash of its name, so reordering definitions changes nothing and renaming does
  (the state tables of CSquadEnemy's five subclasses only order as `g_<class>StateTable` and
  `g_<class>AnimationStateTable`). An explicit zero (`= 0`, `= { 0 }`, `static` ones too) keeps definition order. A
  class with a constructor can't take one, and a global made by a dynamic initializer comes behind its object's explicit
  zeros. Two zeroed `BYTE x[22]` lie 24 bytes apart, and the two 16-character save names, into which the code writes 12
  characters each, lie 0x20 apart with the next word 0x20 behind the second. A zeroed array of 0x40 bytes or more starts
  on 8 even when its elements need 4, so four bytes between two arrays are alignment. A smaller one follows its type, so
  what looks like a quad of four vertices 4 bytes behind a word is two arrays of two: the colour picker's cursor box
  (0x25900C) is declared with two corners and written with four, over the palette's two at 0x25903C. A global with only
  an empty destructor gets no `.data`.
- [Under a precompiled header](#under-a-precompiled-header) plain definitions come out in the reverse of the order the
  unit first names them.
- A static places its object's `.bss`, up to the next object's static or alignment. MUSASHI's block from 0x264C14 has
  the objects of its graphics in their order, each with what it uses: FrameDrawing's three words, the scratch of
  CVertexShader's constants (0x264C20), the scene's light (0x264CA0), the materials (0x264D48), the shadow colour
  (0x264D54), the font's text (0x264D68), the saved gamma ramp (0x264E68), the light table (0x264E6C), the view volume
  (0x264E78), DeviceView from g_viewSphere on (0x264EA0), and GraphicsInitialize from its two statics (0x264FF8, then
  g_caps on 8, to 0x2650EC). An object's `.bss` starts on its largest alignment, which is 32 for the scratch and for
  g_viewSphere, so the view volume with its static, which ends at 0x264E9C, is another object's than g_viewSphere.
- A tentative definition in a `.c` file is a COMMON. Link.Exe puts commons behind every object's `.bss`, one run per
  library in search order (the command line's objects make one run ahead of them), each run in the reverse of the order
  the definitions were read: the member loaded last comes first, and each member's commons are in the reverse of its
  symbol table, where the compiler writes them in an order of its own that depends on the names (two that tie keep the
  order they are defined in). This was measured with four objects of two commons each, linked as objects and from two
  libraries. A common is aligned on the smallest power of two that holds it, 32 at most. `/OPT:REF` drops one that no
  live code names (crt0dat's `__env_initialized`), and a name that another object defines with a value is no common
  (crt0dat's `_FPinit`). The librarian lists a common as it lists any definition, so a member can be loaded for one. A
  C++ unit can't make a common.
- The image's runs follow the rule: CRI's in the reverse of its members' load order (adx_xpnd.obj's adxpd_obj first,
  adx_tlk.obj's last), xapilib's from pool.obj to thread.obj, and libcmt's from `__piob` to `__ptd_glob`. The runtime's
  are written where the 4361 library's members have them: `__ptd_glob` in tidtable, `__mbctype_initialized`,
  `__onexitbegin` and `__onexitend` in crt0dat (mbctype and onexit only use them), `__active_heap` in heapinit,
  `__pioinfo` and `_nhandle` in ioinit, the multibyte tables in mbctype, and `__piob` and `_nstream` in file. CRI's are
  written in the members the SDK library's symbol tables name. XAPI's stand in one object, `COMM` lines last address
  first ([The release link](open.md#the-release-link)).
- Since the compiler orders a member's commons by their names, the order is evidence for the names. CRI's are the SDK
  library's wherever it has them, and every member comes out in the image's order but adx_mwin, whose thread handles
  can't be the SDK's `_thrdhn` words: `adxm_safe_hThread` and its kind fit the order beside the SDK's `_tid` words.
  mw_sdds's `mwg_ds_wait_time` and adx_mwin's `adxm_v2_` words, which the SDK lacks, are ours and fit too.
- CRI's object-local variables lie in each object's `.bss` in link order (0x25ED30 to 0x261794), written `= {0}`. The
  SDK library's objects name them and say which are static (svm.obj's lock, unlock, server table and callbacks).
- The game's globals from 0x251DD8 are the `.bss` of the objects behind CParticleSystem: PadHost's four (explicit zeros,
  since the hash of their names gives another order), CProgressObject's, FRNG's and Rumble's. g_fRng has no initializer
  although FRNG has a constructor: the constructor is `inline`, so it is expanded into the initializer, which folds into
  zero storage, and it is still compiled out of line for CTumblingStageObjects's g_stageObjectRng.
- The game's globals object (g_effectQuads at 0x251DB0, g_unusedBuffer) comes right behind CPlayer in link order.
  Nothing lies between CPlayer's `.bss` and the scratch pad, aligned to 32 at 0x231D40, and the scratch pad gives the
  first `.bss` object an 8-byte lead-in.
- An unused `static int x = 0;` keeps its `.bss` slot in definition order, and an unused `static int x;` is dropped.
- A library object keeps data no code reads: read the gap off its own object's symbol table (adx_crs.obj's
  adxcrs_msk, hub.obj's 0x188-byte GLOBAL_HubInfo). Unread bytes between two objects that show no owner are an unread
  definition of their size, marked, on one side: 4 bytes at 0x230D98, 12 at 0x257BF8, 16 behind the viewports at
  0x2588E0, 12 at 0x258C7C, 4 behind IsrEntryCount, and 0x14 between file.c's `_cflush` (0x2653C0) and the first of
  s3_quant's statics (data_002653C4.c). A data-only library member follows its user (constpow behind tenpow).
- The same global declared under two types gets two storages, which `truth.py` counts as "globals stored at several
  addresses". The fix is one declaration with one type, in the header of the object that defines it.
