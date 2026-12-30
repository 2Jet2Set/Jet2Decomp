// CompileFlags: /O1 /Gy
// LinkBefore: JSRF/Event/ActMan.cpp
// Layout: stand-in (two unused unwind blocks the linker's sort of identical blocks counts ahead of ActMan.cpp; docs/layout.md, "The fold")
#include "../fold.h"
#pragma code_seg(".text$x")
RAW(5001) REL(5001) REL(5001) REL(5001) NOP2 NOP1 STOP
UNUSED(5002) REL(5002) REL(5002) REL(5002) REL(5002) NOP4 NOP2 END
