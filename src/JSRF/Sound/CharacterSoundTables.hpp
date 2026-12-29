/* JSRF Decompilation: JSRF/Sound/CharacterSoundTables.hpp
Declarations for the object at 0x000FB280 (see CharacterSoundTables.cpp): four accessors
of two small tables.
*/

#ifndef CHARACTERSOUNDTABLES_HPP
#define CHARACTERSOUNDTABLES_HPP

#include <xtl.h>

// The voice bank of a character and the cues of its name before a line and after
// it; out of range gives 0xB, 0x18 and 0x19
UINT CharacterSoundFile(UINT character);
UINT CharacterNameSoundIndex(UINT character);
UINT CharacterEndNameSoundIndex(UINT character);
// The voice line, and the row of its text, that says how many flags are left (up to 7);
// out of range gives 0xB
UINT FlagsLeftLine(UINT flagsLeft);

#endif
