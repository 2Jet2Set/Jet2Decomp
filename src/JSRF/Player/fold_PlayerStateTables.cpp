// CompileFlags: /O1 /Gy
// LinkBefore: JSRF/Player/PlayerStateTables.cpp
// Layout: stand-in (unused functions the linker's sort of identical functions counts ahead of PlayerStateTables.cpp; docs/layout.md, "The fold")
#include "../../fold.h"

UNUSED(265) NOP32 NOP16 NOP8 NOP4 NOP2 NOP1 END
UNUSED(266) REL(266) REL(266) REL(266) NOP128 NOP64 NOP32 NOP8 NOP4 NOP2 NOP1 END
UNUSED(267) REL(267) REL(267) NOP128 NOP32 NOP8 NOP4 NOP1 END
UNUSED(268) REL(268) REL(268) REL(268) NOP256 NOP64 NOP32 NOP16 NOP8 NOP4 END
UNUSED(269) NOP256 NOP64 NOP32 NOP8 NOP2 END
