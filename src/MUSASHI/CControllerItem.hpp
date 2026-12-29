/* JSRF Decompilation: MUSASHI/CControllerItem.hpp
An input of a controller (ControllerItemTypes.hpp): a button, or an axis made from up to eight objects of a device. On
every update it reads its objects, scales the value between a dead zone and a limit and gives a signal for a press, a
release and the auto repeat.
*/

#ifndef CCONTROLLERITEM_HPP
#define CCONTROLLERITEM_HPP

#include "ClassFactory.hpp"

#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)

extern LONG g_inputObjectCount;          // the objects of the input library alive

#include "ControllerItemTypes.hpp"

#endif
