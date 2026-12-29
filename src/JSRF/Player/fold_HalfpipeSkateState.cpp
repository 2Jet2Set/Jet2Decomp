// CompileFlags: /O1 /Gy
// LinkBefore: JSRF/Player/HalfpipeSkateState.cpp
// Layout: stand-in (unused functions the linker's sort of identical functions counts ahead of HalfpipeSkateState.cpp; docs/layout.md, "The fold")
#include "../../fold.h"

UNUSED(254) NOP16 NOP8 NOP4 NOP1 END
UNUSED(255) REL(255) NOP256 NOP128 NOP32 NOP16 NOP8 NOP4 NOP2 NOP1 END
UNUSED(256) NOP256 NOP64 NOP32 NOP16 NOP8 NOP2 END
