// CompileFlags: /O1 /Gy
// LinkBefore: JSRF/Stage/CSysBoxRegionManager.cpp
// Layout: stand-in (unused functions the linker's sort of identical functions counts ahead of CSysBoxRegionManager.cpp; docs/layout.md, "The fold")
#include "../../fold.h"

UNUSED(164) NOP32 NOP16 NOP8 NOP2 END
UNUSED(165) REL(165) NOP16 NOP8 END
UNUSED(166) REL(166) NOP32 NOP2 NOP1 END
UNUSED(167) NOP8 NOP2 END
UNUSED(168) REL(168) REL(168) REL(168) REL(168) NOP64 NOP16 NOP4 NOP2 NOP1 END
UNUSED(169) REL(169) REL(169) REL(169) REL(169) REL(169) REL(169) REL(169) REL(169) REL(169) REL(169) NOP64 NOP8 NOP1 END
UNUSED(170) NOP16 NOP8 NOP2 END
RAW(171) BYTE(0xF1) BYTE(0xAB) STOP
