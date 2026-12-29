/* JSRF Decompilation: JSRF/Actor/MissionComponent.hpp
The abstract base of the walks and machines a mission object (CMissionObject) runs as its walker.
*/

#ifndef MISSIONCOMPONENT_HPP
#define MISSIONCOMPONENT_HPP

// The abstract base: slot 0 is pure, 1 to 3 do nothing
struct CMissionComponent {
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
