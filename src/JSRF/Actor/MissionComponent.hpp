/* JSRF Decompilation: JSRF/Actor/MissionComponent.hpp
The abstract base of the walks and machines a mission object (CMissionObject) runs as its walker.
*/

#ifndef MISSIONCOMPONENT_HPP
#define MISSIONCOMPONENT_HPP

struct CMissionObject;

// The base of all of them
struct CMissionComponent {
	CMissionObject * owner;         // 0x04
	int              state;         // 0x08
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
	virtual ~CMissionComponent();
};

inline CMissionComponent::~CMissionComponent() {
}

#endif
