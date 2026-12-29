// CompileFlags: /O1 /Gy
// LinkBefore: JSRF/Player/HalfpipeSkate.cpp
// Layout: stand-in (unused functions the linker's sort of identical functions counts ahead of HalfpipeSkate.cpp; docs/layout.md, "The fold")
#include "../../fold.h"

UNUSED(250) NOP32 NOP16 NOP4 END
UNUSED(251) NOP64 NOP16 NOP8 NOP4 NOP2 END
UNUSED(252) REL(252) NOP32 NOP4 END
UNUSED(253) REL(253) NOP16 NOP4 END
