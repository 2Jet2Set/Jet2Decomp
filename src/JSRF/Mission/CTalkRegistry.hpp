/* JSRF Decompilation: JSRF/Mission/CTalkRegistry.hpp
CTalkRegistry, the lists of talk characters and talk triggers. The game's one is g_talkRegistry; the methods
are in TalkTriggers.cpp.
*/

#ifndef CTALKREGISTRY_HPP
#define CTALKREGISTRY_HPP

#include <xtl.h>
#include <stddef.h>

struct TalkCharacter;
struct TalkCharacterNode;
struct TalkTrigger;

struct CTalkRegistry {
	int                   count;        // 0x00
	TalkCharacterNode *   characters;   // 0x04
	TalkCharacterNode * * charactersTail; // 0x08
	TalkTrigger *     triggers;     // 0x0C
	TalkTrigger * *   triggersTail; // 0x10

	int  AddTalkCharacter(TalkCharacter * talkChar, int talkCharIndex, int talkEvent);
	TalkCharacterNode * FindTalkCharacter(int id);
	void AddTalkTrigger(TalkTrigger * trigger, int talkPressed, int talking, int canStart, int characterId);
	BOOL IsTriggerEntered(int trigger, int talkCharIndex);
	void ClearTriggers();
	void RemoveTalkCharacter(int id); // defined in TalkCharLive
	TalkCharacterNode * GetCharacters();
	CTalkRegistry() : count(1), characters(NULL), charactersTail(&characters), triggers(NULL), triggersTail(NULL) { }
	~CTalkRegistry() { }
	void TestTriggers();
};
extern CTalkRegistry g_talkRegistry;

#endif
