// CompileFlags: /O1 /Gy
// LinkBefore: JSRF/Actor/ChainAttack.cpp
// Layout: stand-in (unused functions the linker's sort of identical functions counts ahead of ChainAttack.cpp; docs/layout.md, "The fold")
#include "../../fold.h"

UNUSED(378) NOP64 NOP16 NOP2 END
UNUSED(379) REL(379) REL(379) REL(379) NOP128 NOP32 NOP1 END
UNUSED(381) NOP4 NOP2 NOP1 END
UNUSED(383) REL(383) REL(383) NOP128 END
