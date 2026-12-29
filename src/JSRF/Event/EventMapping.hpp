/* JSRF Decompilation: JSRF/Event/EventMapping.hpp
The table of the events: the file of each event and three numbers for its playing. The last row has the id -1.
*/

#ifndef EVENTMAPPING_HPP
#define EVENTMAPPING_HPP

struct EventMapping {
	int id;
	char * filename;
	DWORD values[3];   // [1] the frame the event starts on, [2] 0: its subtitles are not turned (StepSubtitles)
};
extern EventMapping g_eventMappings[];

#endif
