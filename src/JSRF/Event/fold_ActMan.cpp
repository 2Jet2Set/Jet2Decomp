// CompileFlags: /O1 /Gy
// LinkBefore: JSRF/Event/ActMan.cpp
// Layout: stand-in (unused functions the linker's sort of identical functions counts ahead of ActMan.cpp; docs/layout.md, "The fold")
#include "../../fold.h"

UNUSED(1) REL(1) REL(1) NOP8 NOP2 END
UNUSED(2) REL(2) NOP32 NOP16 NOP2 NOP1 END
UNUSED(3) NOP32 NOP16 NOP8 NOP2 NOP1 END
UNUSED(4) REL(4) REL(4) REL(4) REL(4) REL(4) REL(4) REL(4) REL(4) REL(4) REL(4) REL(4) REL(4) REL(4) REL(4) REL(4) REL(4) REL(4) NOP512 NOP64 NOP32 NOP16 NOP4 NOP1 END
