// CompileFlags: /O1 /Gy
// LinkBefore: JSRF/Stage/CFallingStageObjects.cpp
// Layout: stand-in (unused functions the linker's sort of identical functions counts ahead of CFallingStageObjects.cpp; docs/layout.md, "The fold")
#include "../../fold.h"

UNUSED(281) NOP256 NOP128 NOP64 NOP16 NOP8 NOP4 END
UNUSED(282) REL(282) NOP32 NOP4 END
UNUSED(283) REL(283) REL(283) REL(283) NOP16 NOP8 NOP2 NOP1 END
