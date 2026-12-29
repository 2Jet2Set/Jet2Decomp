// CompileFlags: /O1 /Gy
// LinkBefore: JSRF/Input/RoboyMenuInput.cpp
// Layout: stand-in (unused functions the linker's sort of identical functions counts ahead of RoboyMenuInput.cpp; docs/layout.md, "The fold")
#include "../../fold.h"

UNUSED(191) NOP64 NOP16 NOP4 NOP2 END
UNUSED(192) NOP32 NOP8 NOP4 END
UNUSED(193) REL(193) NOP16 NOP8 NOP2 END
UNUSED(194) NOP128 NOP64 NOP4 NOP1 END
UNUSED(195) REL(195) REL(195) NOP256 NOP128 NOP32 NOP16 END
UNUSED(196) REL(196) REL(196) REL(196) NOP32 NOP8 NOP1 END
UNUSED(197) STOP
