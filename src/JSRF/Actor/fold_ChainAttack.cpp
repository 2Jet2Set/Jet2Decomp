// CompileFlags: /O1 /Gy
// LinkBefore: JSRF/Actor/ChainAttack.cpp
// Layout: stand-in (unused functions the linker's sort of identical functions counts ahead of ChainAttack.cpp; docs/layout.md, "The fold")
#include "../../fold.h"

UNUSED(378) NOP128 NOP64 NOP4 NOP2 END
UNUSED(379) REL(379) NOP32 NOP2 END
UNUSED(381) NOP128 NOP64 NOP32 NOP8 NOP2 NOP1 END
UNUSED(383) NOP128 NOP64 NOP32 NOP16 NOP1 END
