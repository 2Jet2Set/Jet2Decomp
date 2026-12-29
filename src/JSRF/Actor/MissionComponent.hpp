/* JSRF Decompilation: JSRF/Actor/MissionComponent.hpp
The abstract base of the walks and machines a mission object (CMissionObject) runs as its walker.
*/

#ifndef MISSIONCOMPONENT_HPP
#define MISSIONCOMPONENT_HPP

struct CMissionObject;

// The abstract base (0x30 bytes): slot 0 is pure, 1 to 3 do nothing
struct CMissionComponent {
	CMissionObject * owner;         // 0x04
	int              state;         // 0x08, index in the table of the component's states
	BYTE             pad_0x0C[4];
	int              counter;       // 0x10
	D3DVECTOR        position;      // 0x14
	D3DVECTOR        direction;     // 0x20
	float            light;         // 0x2C, from LightStack::LightValue

	CMissionComponent() {}
	virtual void Update() = 0;
	virtual void LateUpdate();
	virtual void Draw(unsigned phase) {}
	virtual void DrawFreezeCam(unsigned phase);
	virtual ~CMissionComponent();                                             // scalar deleting destructor 0x000CC600
};

inline CMissionComponent::~CMissionComponent() {
}

#endif
