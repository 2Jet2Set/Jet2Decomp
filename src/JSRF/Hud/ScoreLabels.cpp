/* JSRF Decompilation: JSRF/Hud/ScoreLabels.cpp
The labels of the score screen by language (score, HP, spray can, item). No code reads them.
*/

#include <xtl.h>

// Address: 0x0022178C
char * g_scoreLabelsJapanese[4] = {
	"\203X\203R\203A",
	"\203^\203C\203\212\203\207\203N",
	"\203X\203v\203\214\201[\203J\203\223",
	"\203A\203C\203e\203\200"
};

// Address: 0x0022179C
char * g_scoreLabelsEnglish[4] = {
	"score", "HP", "spray can", "item"
};

// Address: 0x002217AC
char * g_scoreLabelsFrench[4] = {
	"score(Fr)", "HP(Fr)", "spray can(Fr)", "item(Fr)"
};

// Address: 0x002217BC
char * g_scoreLabelsGerman[4] = {
	"score(Gr)", "HP(Gr)", "spray can(Gr)", "item(Gr)"
};

// Address: 0x002217CC
char * g_scoreLabelsSpanish[4] = {
	"score(Esp)", "HP(Esp)", "spray can(Esp)", "item(Esp)"
};

// Address: 0x002217DC
char ** g_scoreLabels[5] = {
	g_scoreLabelsJapanese, g_scoreLabelsEnglish, g_scoreLabelsFrench, g_scoreLabelsGerman, g_scoreLabelsSpanish
};
