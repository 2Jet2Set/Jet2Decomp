// CompileFlags: /O1 /Gy
// LinkBefore: JSRF/Files/LogoFiles.cpp
// Layout: stand-in (unused functions the linker's sort of identical functions counts ahead of LogoFiles.cpp; docs/layout.md, "The fold")
#include "../../fold.h"

UNUSED(126) NOP256 NOP128 NOP32 NOP8 NOP4 NOP2 NOP1 END
UNUSED(127) REL(127) REL(127) NOP512 NOP256 NOP32 END
UNUSED(128) NOP2 NOP1 END
UNUSED(129) REL(129) REL(129) NOP32 NOP16 NOP4 NOP2 END
UNUSED(130) NOP64 NOP16 NOP8 NOP2 END
UNUSED(131) REL(131) REL(131) NOP512 NOP4 NOP1 END
