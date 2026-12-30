// CompileFlags: /O1 /Gy
// LinkBefore: JSRF/Player/PlayerDamage.cpp
// Layout: stand-in (unused functions the linker's sort of identical functions counts ahead of PlayerDamage.cpp; docs/layout.md, "The fold")
#include "../../fold.h"

UNUSED(236) NOP32 NOP8 NOP2 NOP1 END
UNUSED(237) NOP64 NOP32 NOP16 NOP8 NOP2 NOP1 END
UNUSED(238) REL(238) REL(238) REL(238) NOP64 NOP16 NOP4 NOP1 END
