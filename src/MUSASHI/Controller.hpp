/* JSRF Decompilation: MUSASHI/Controller.hpp
What a controller hands out, and the lists of CController (CController.hpp).
*/

#ifndef CONTROLLER_HPP
#define CONTROLLER_HPP

#include "DirectInputWrapper.hpp"
#include "ClassFactory.hpp"
#include <list>

struct CController;
struct ControllerInit;
#include "ControllerItemTypes.hpp"
struct ControllerRecord;
typedef std::list<CControllerItem *> ItemList;
typedef ItemList::iterator ItemListIt;
typedef std::vector<ControllerRecord> RecordVector;
typedef std::vector<CInputDevice *> DeviceVector;


// The state of one item of a controller
struct ControllerRecord {
	int   value;       // the value of largest magnitude
	DWORD held;
	DWORD signal;
	DWORD doublePress;
	void * userData;
	DWORD userValue;
};

extern const IID IID_CController;


// What GetControllerStates is asked for: for each field of the records, whether masks shall have a bit for every
// controller where it is not 0
enum {
	CONTROLLER_REQUEST_VALUE = 1,
	CONTROLLER_REQUEST_HELD = 2,
	CONTROLLER_REQUEST_SIGNAL = 4,
	CONTROLLER_REQUEST_DOUBLE_PRESS = 8,
	CONTROLLER_REQUEST_RECORDS = 0x10,         // the records themselves
	CONTROLLER_REQUEST_LARGEST = 0x80000000,   // a controller's item with the largest value, else its first that is active
};
struct ControllerRequest {
	DWORD size;       // 0x00
	DWORD flags;      // 0x04
	DWORD masks[4];   // 0x08
	void * records;      // 0x18
};

#include "CController.hpp"

#include <xtl.h>

#endif
