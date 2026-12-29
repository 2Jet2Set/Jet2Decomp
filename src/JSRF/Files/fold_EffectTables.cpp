// CompileFlags: /O1 /Gy
// LinkBefore: JSRF/Files/EffectTables.cpp
// Layout: stand-in (unused functions the linker's sort of identical functions counts ahead of EffectTables.cpp; docs/layout.md, "The fold")
#include "../../fold.h"

UNUSED(121) NOP8 NOP4 NOP2 NOP1 END
UNUSED(122) REL(122) REL(122) NOP256 NOP128 NOP32 END
UNUSED(123) NOP8 END
UNUSED(124) REL(124) NOP4 NOP2 NOP1 END
UNUSED(125) REL(125) NOP8 NOP4 NOP2 END
