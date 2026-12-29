/* JSRF Decompilation: JSRF/Menu/CSystemPage.hpp
Declarations for the object at 0x0011FC00 (see CSystemPage.cpp): the members of the action
CSystemPage (vtable 0x001D9090), a page of the full garage menu (CRoboyMenuFull, page 1) that draws
two sprites, the title of the page and an animated background.
*/

#ifndef CSYSTEMPAGE_HPP
#define CSYSTEMPAGE_HPP

#include <string.h>
#include "../Event/Action.hpp"
#include "CharacterGridMenu.hpp" // Progress, Motion, FileGet, rint
#include "../Effect/CLensFlare.hpp" // Progress, LightStack
#include "../../MUSASHI/MMatrix.hpp"

void drawText(float x, float y, float z, D3DCOLOR colour, float scaleX, float scaleY, char * str);

#include "CRoboyMenuFull.hpp"

#include "SystemPage.hpp"

#endif
