/* JSRF Decompilation: JSRF/Hud/RepeatTimer.hpp
RepeatTimer, a direction or button in the menus that repeats while it is held.
*/
#ifndef REPEATTIMER_HPP
#define REPEATTIMER_HPP

// The timers of a menu, for the d-pad and the left stick
enum eREPEAT {
	eREPEAT_UP,
	eREPEAT_DOWN,
	eREPEAT_RIGHT,
	eREPEAT_LEFT,
	eREPEAT_STICKUP,
	eREPEAT_STICKDOWN,
	eREPEAT_STICKRIGHT,
	eREPEAT_STICKLEFT
};

// The frames held and the frames between two repeats: 15 at first, one less at each repeat, down to 10
struct RepeatTimer {
	int count;
	int delay;
};

#endif
