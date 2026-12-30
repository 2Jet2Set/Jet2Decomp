// CompileFlags: /O1giy /Gz /Gy
/* The lists the controller walks: the tree of the interrupt endpoints, the control list
   and the bulk list, and the bandwidth reserved in them. */
#include "segments.h"
#include "ohcd.h"

/* The interrupt tree is kept in an array. Node 1 is run every frame, the nodes from p to
   2p - 1 every p frames, and node 0 above node 1 is the isochronous endpoints'. */
#define PARENT_NODE(Index)      ((Index) >> 1)
#define SIBLING_NODE(Index)     ((Index) ^ 1)
#define LEFT_CHILD(Index)       ((Index) << 1)
#define RIGHT_CHILD(Index)      (((Index) << 1) + 1)
#define INTERRUPT_NODES         64
#define MAXIMUM_PERIOD          32
#define PERIOD_BITS             5

#define INTERRUPT_NODE(Index)   (DeviceExtension->Schedule.InterruptSchedule[Index])

/* What a node and the busiest path below it take of a frame */
#define SUBTREE_BANDWIDTH(Node) ((Node)->Bandwidth + (Node)->BandwidthChildren)

/* Of the bit times of a frame, what the periodic endpoints may use, and where their part begins
   as the counter runs down */
#define PERIODIC_BANDWIDTH      9076
#define PERIODIC_START          10799

#pragma code_seg(".XPPCINIT")
// Address: 0x001BD50A
// Status: matching
extern "C" void __fastcall OHCD_ScheduleInitialize(OHCD_DEVICE_EXTENSION *DeviceExtension)
{
	POHCD_ENDPOINT_SCHEDULE schedule = &DeviceExtension->Schedule;

	DeviceExtension->OperationalRegisters->HcHCCA = OHCD_PoolGetPhysicalAddress(DeviceExtension->HCCA);
	DeviceExtension->OperationalRegisters->HcPeriodCurrentED = 0;
	DeviceExtension->OperationalRegisters->HcControlHeadED = 0;
	DeviceExtension->OperationalRegisters->HcControlCurrentED = 0;
	DeviceExtension->OperationalRegisters->HcBulkHeadED = 0;
	DeviceExtension->OperationalRegisters->HcBulkCurrentED = 0;
	DeviceExtension->OperationalRegisters->HcDoneHead = 0;
	schedule->BandwidthTotal = TOTAL_BANDWIDTH;
	DeviceExtension->OperationalRegisters->HcPeriodicStart = PERIODIC_START;
	schedule->BandwidthPeriodic = PERIODIC_BANDWIDTH;
	DeviceExtension->OperationalRegisters->HcLSThreshold = USBD_CalculateUsbBandwidth(8, USB_ENDPOINT_TYPE_INTERRUPT, TRUE);
}

#pragma code_seg(".XPPCODE")

// Address: 0x001C253A
// Status: matching
extern "C" USBD_STATUS __fastcall OHCD_ScheduleAddEndpointPeriodic(POHCD_DEVICE_EXTENSION DeviceExtension, POHCD_ENDPOINT Endpoint)
{
	POHCD_ENDPOINT_SCHEDULE schedule = &DeviceExtension->Schedule;
	POHCD_INTERRUPT_SCHEDULE_NODE node;
	UCHAR period, best, index, first, last, sibling, parent;
	USHORT bandwidth, lowest;

	if (Endpoint->EndpointType == USB_ENDPOINT_TYPE_INTERRUPT) {
		period = MAXIMUM_PERIOD;
		while (period > Endpoint->PollingInterval) {
			period >>= 1;
		}
		/* the least loaded node of the period */
		lowest = FRAME_BIT_TIMES;
		last = LEFT_CHILD(period) - 1;
		for (index = period; index <= last; index++) {
			bandwidth = schedule->InterruptSchedule[index].Bandwidth + schedule->InterruptSchedule[index].BandwidthParents + schedule->InterruptSchedule[index].BandwidthChildren;
			if (bandwidth < lowest) {
				lowest = bandwidth;
				best = index;
			}
		}
	} else {
		lowest = SUBTREE_BANDWIDTH(&INTERRUPT_NODE(0));
		best = 0;
	}

	if (lowest + Endpoint->Bandwidth > DeviceExtension->Schedule.BandwidthPeriodic) {
		return USBD_STATUS_NO_BANDWIDTH;
	}

	node = &INTERRUPT_NODE(best);
	Endpoint->ScheduleIndex = best;
	node->Bandwidth += Endpoint->Bandwidth;

	if (best == 0) {
		first = last = 1;
	} else {
		first = LEFT_CHILD(best);
		last = RIGHT_CHILD(best);
	}
	for (; last <= INTERRUPT_NODES; first = LEFT_CHILD(first), last = RIGHT_CHILD(last)) {
		for (index = first; index <= last; index++) {
			INTERRUPT_NODE(index).BandwidthParents += Endpoint->Bandwidth;
		}
	}

	index = best;
	while (index > 1) {
		sibling = SIBLING_NODE(index);
		if (SUBTREE_BANDWIDTH(&schedule->InterruptSchedule[index]) <= SUBTREE_BANDWIDTH(&schedule->InterruptSchedule[sibling])) {
			break;
		}
		parent = PARENT_NODE(index);
		schedule->InterruptSchedule[parent].BandwidthChildren = SUBTREE_BANDWIDTH(&schedule->InterruptSchedule[index]);
		index = parent;
	}
	if (index == 1) {
		INTERRUPT_NODE(0).BandwidthChildren = SUBTREE_BANDWIDTH(&INTERRUPT_NODE(1));
	}

	if (node->EndpointHead == NULL) {
		/* the node's list goes on with the first list above it */
		for (index = PARENT_NODE(best); INTERRUPT_NODE(index).EndpointHead == NULL && index != 0; index = PARENT_NODE(index)) {
		}
		if (INTERRUPT_NODE(index).EndpointHead != NULL) {
			Endpoint->HcEndpointDescriptor.NextED = INTERRUPT_NODE(index).EndpointHead->PhysicalAddress;
		}
		node->EndpointHead = Endpoint;
		node->EndpointTail = Endpoint;
		Endpoint->Next = NULL;
	} else {
		Endpoint->Next = node->EndpointHead;
		node->EndpointHead = Endpoint;
		Endpoint->HcEndpointDescriptor.NextED = Endpoint->Next->PhysicalAddress;
	}
	OHCD_HookNewEndpointToChildren(DeviceExtension, Endpoint->PhysicalAddress, best);
	return USBD_STATUS_SUCCESS;
}

// Address: 0x001C2716
// Status: matching
extern "C" void __fastcall OHCD_ScheduleRemoveEndpointPeriodic(POHCD_DEVICE_EXTENSION DeviceExtension, POHCD_ENDPOINT Endpoint)
{
	POHCD_ENDPOINT_SCHEDULE schedule = &DeviceExtension->Schedule;
	POHCD_INTERRUPT_SCHEDULE_NODE node;
	POHCD_ENDPOINT current;
	USHORT bandwidth = Endpoint->Bandwidth;
	POHCD_ENDPOINT previous = NULL;
	UCHAR position = Endpoint->ScheduleIndex;
	UCHAR index, first, last, sibling, parent;
	ULONG nextED;

	node = &INTERRUPT_NODE(position);
	current = node->EndpointHead;
	do {
		if (current == Endpoint) {
			break;
		}
		previous = current;
		current = current->Next;
	} while (current != NULL);

	if (current->Next != NULL) {
		nextED = current->Next->PhysicalAddress;
	} else {
		node->EndpointTail = previous;
		nextED = 0;
		if (position != 0) {
			for (index = PARENT_NODE(position); INTERRUPT_NODE(index).EndpointHead == NULL && index != 0; index = PARENT_NODE(index)) {
			}
			if (INTERRUPT_NODE(index).EndpointHead != NULL) {
				nextED = INTERRUPT_NODE(index).EndpointHead->PhysicalAddress;
			}
		}
	}
	if (previous == NULL) {
		node->EndpointHead = current->Next;
		OHCD_HookNewEndpointToChildren(DeviceExtension, nextED, position);
	} else {
		previous->Next = current->Next;
		previous->HcEndpointDescriptor.NextED = nextED;
	}

	node->Bandwidth -= bandwidth;

	if (position == 0) {
		first = last = 1;
	} else {
		first = LEFT_CHILD(position);
		last = RIGHT_CHILD(position);
	}
	for (; last <= INTERRUPT_NODES; first = LEFT_CHILD(first), last = RIGHT_CHILD(last)) {
		for (index = first; index <= last; index++) {
			INTERRUPT_NODE(index).BandwidthParents -= Endpoint->Bandwidth;
		}
	}

	while (position > 1) {
		sibling = SIBLING_NODE(position);
		parent = PARENT_NODE(position);
		if (SUBTREE_BANDWIDTH(&schedule->InterruptSchedule[position]) <= SUBTREE_BANDWIDTH(&schedule->InterruptSchedule[sibling])) {
			if (SUBTREE_BANDWIDTH(&schedule->InterruptSchedule[sibling]) == schedule->InterruptSchedule[parent].BandwidthChildren) {
				break;
			}
			position = sibling;
		}
		schedule->InterruptSchedule[parent].BandwidthChildren = SUBTREE_BANDWIDTH(&schedule->InterruptSchedule[position]);
		position = parent;
	}
	if (position == 1) {
		INTERRUPT_NODE(0).BandwidthChildren = SUBTREE_BANDWIDTH(&INTERRUPT_NODE(1));
	}
}

// Address: 0x001C2420
// Status: matching
extern "C" void __fastcall OHCD_ScheduleAddEndpointControlOrBulk(OHCD_DEVICE_EXTENSION *DeviceExtension, OHCD_ENDPOINT *Endpoint)
{
	OHCD_ENDPOINT **head;
	ULONG *headED;

	if (Endpoint->EndpointType == USB_ENDPOINT_TYPE_CONTROL) {
		head = &DeviceExtension->Schedule.ControlHead;
		headED = &DeviceExtension->OperationalRegisters->HcControlHeadED;
	} else {
		head = &DeviceExtension->Schedule.BulkHead;
		headED = &DeviceExtension->OperationalRegisters->HcBulkHeadED;
	}

	Endpoint->Next = *head;
	*head = Endpoint;
	if (Endpoint->Next == NULL) {
		Endpoint->HcEndpointDescriptor.NextED = 0;
	} else {
		Endpoint->HcEndpointDescriptor.NextED = Endpoint->Next->PhysicalAddress;
	}
	*headED = Endpoint->PhysicalAddress;
}

// Address: 0x001C245D
// Status: matching
extern "C" void __fastcall OHCD_ScheduleRemoveEndpointControlOrBulk(OHCD_DEVICE_EXTENSION *DeviceExtension, OHCD_ENDPOINT *Endpoint)
{
	OHCD_ENDPOINT **head;
	ULONG *headED;
	OHCD_ENDPOINT *previous;
	OHCD_ENDPOINT *current;

	if (Endpoint->EndpointType == USB_ENDPOINT_TYPE_CONTROL) {
		head = &DeviceExtension->Schedule.ControlHead;
		headED = &DeviceExtension->OperationalRegisters->HcControlHeadED;
	} else {
		head = &DeviceExtension->Schedule.BulkHead;
		headED = &DeviceExtension->OperationalRegisters->HcBulkHeadED;
	}

	current = *head;
	previous = NULL;
	do {
		if (Endpoint == current) {
			break;
		}
		previous = current;
		current = current->Next;
	} while (current != NULL);
	if (previous != NULL) {
		previous->Next = current->Next;
		previous->HcEndpointDescriptor.NextED = current->HcEndpointDescriptor.NextED;
	} else {
		*head = current->Next;
		*headED = current->HcEndpointDescriptor.NextED;
	}
}

// Address: 0x001C24C3
// Status: matching
extern "C" void __fastcall OHCD_HookNewEndpointToChildren(OHCD_DEVICE_EXTENSION *DeviceExtension, ULONG PhysicalAddress, UCHAR Index)
{
	POHCD_INTERRUPT_SCHEDULE_NODE node;
	UCHAR child, i;

	if (Index >= MAXIMUM_PERIOD) {
		/* a leaf is a slot of the table in the HCCA, which the controller takes in reverse bit order */
		DeviceExtension->HCCA->InterruptTable[OHCD_ReverseBits(PERIOD_BITS, Index - MAXIMUM_PERIOD)] = PhysicalAddress;
		return;
	}
	child = RIGHT_CHILD(Index);
	for (i = 0; i < 2; i++) {
		node = &INTERRUPT_NODE(child);
		if (node->EndpointHead == NULL) {
			OHCD_HookNewEndpointToChildren(DeviceExtension, PhysicalAddress, child);
		} else {
			node->EndpointTail->HcEndpointDescriptor.NextED = PhysicalAddress;
		}
		child = LEFT_CHILD(Index);
		if (child == 0) {
			break;
		}
	}
}

// Address: 0x001C24AD
// Status: matching
extern "C" ULONG __fastcall OHCD_ReverseBits(ULONG Count, ULONG Value)
{
	ULONG result = 0;

	for (; Count > 0; Count--) {
		result = result * 2 + (Value & 1);
		Value >>= 1;
	}
	return result;
}
