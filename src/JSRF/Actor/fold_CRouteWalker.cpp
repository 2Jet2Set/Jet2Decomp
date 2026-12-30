// CompileFlags: /O1 /Gy
// LinkBefore: JSRF/Actor/CRouteWalker.cpp
// Layout: stand-in (unused functions the linker's sort of identical functions counts ahead of CRouteWalker.cpp; docs/layout.md, "The fold")
#include "../../fold.h"

RAW(404) BYTE(0xF1) BYTE(0x94) BYTE(0x01) BYTE(0x00) STOP
UNUSED(405) REL(405) REL(405) REL(405) REL(405) REL(405) REL(405) REL(405) NOP32 NOP16 NOP4 NOP2 NOP1 END
UNUSED(9093) NOP64 NOP32 NOP8 NOP2 END
UNUSED(9094) REL(9094) REL(9094) REL(9094) REL(9094) REL(9094) REL(9094) REL(9094) REL(9094) REL(9094) REL(9094) REL(9094) REL(9094) NOP64 NOP32 NOP16 NOP8 NOP4 END
