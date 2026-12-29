/* JSRF Decompilation: JSRF/Sound/CharacterSoundTables.hpp
See CharacterSoundTables.cpp.
*/

#ifndef CHARACTERSOUNDTABLES_HPP
#define CHARACTERSOUNDTABLES_HPP

#include <xtl.h>

// The sound file of a character's voice, and the sounds of its name before and after a line
UINT CharacterSoundFile(UINT character);
UINT CharacterNameSoundIndex(UINT character);
UINT CharacterEndNameSoundIndex(UINT character);
// The line that says how many flags are left, up to 7
UINT FlagsLeftLine(UINT flagsLeft);

#endif
