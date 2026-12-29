/* JSRF Decompilation: JSRF/Menu/SongTitles.cpp
Data only: the titles and the credits of the songs of the garage's music page. An object of its own: the
strings lie behind CCharacterSelectOverlay's constants, where only another object's can lie, and ahead of the
strings of MainPage's tables, which one object would put first (the last table's strings come out first).
*/

#include <xtl.h>
#include "GarageMusicPage.hpp"

// Address: 0x002254B0
char * g_songTitles[30] = {
	"HUMMING THE BASSLINE $n(D.S.Remix)",
	"AISLE 10",
	"THE ANSWER $n(Latch Bros Remix)",
	"BABY-T",
	"BIRTHDAY CAKE",
	"BOKFRESH",
	"LATCH BROTHER BOUNCE",
	"FLY LIKE A BUTTERFLY",
	"THE CONCEPT OF LOVE",
	"FUNKY DEALER",
	"SHAPE DA FUTURE",
	"STATEMENT OF INTENT",
	"KOTO STOMP",
	"COUNT LATCHULA",
	"LET MOM SLEEP $n(No Sleep Remix)",
	"I LOVE LOVE YOU $n(Love Love Super $nDimension Mix)",
	"ROCKIN' THE MIC $n(Latch Bros Remix)",
	"I'M NOT A MODEL",
	"OLDIES BUT HAPPIES",
	"ME LIKEY$n THE POOM POOM",
	"ROCK IT ON $n(D.S.Remix)",
	"THE SCRAPPY $n(Latch Bros Remix)",
	"SNEAKMAN $n(Toronto Mix)",
	"ILL VICTORY BEAT",
	"WHAT ABOUT $nTHE FUTURE",
	"TEKNOPATHETIC",
	"LIKE IT LIKE THIS $nLIKE THAT",
	"SWEET SOUL BROTHER $n(B.B.Rights Mix)",
	"THAT'S ENOUGH $n(B.B.Rights Mix)",
	"GRACE & GLORY $n(B.B.Rights Mix)"
};

// Address: 0x00225528
char * g_songCredits[30] = {
	"HIDEKI NAGANUMA $nremixed by $nDEAVID SOUL",
	"SCAPEGOAT WAX",
	"BRAN VAN 3000 $nremixed by $nTHE LATCH BROTHERS",
	"GUITAR VADER",
	"CIBO MATTO",
	"RICHARD JACQUES",
	"THE LATCH BROTHERS",
	"HIDEKI NAGANUMA",
	"HIDEKI NAGANUMA",
	"HIDEKI NAGANUMA",
	"HIDEKI NAGANUMA",
	"BIS",
	"THE LATCH BROTHERS",
	"THE LATCH BROTHERS",
	"HIDEKI NAGANUMA $nremixed by $nRICHARD JACQUES",
	"GUITAR VADER $nremixed by $nHIDEKI NAGANUMA",
	"THE PRUNES $nremixed by $nTHE LATCH BROTHERS",
	"RUSSELL SIMINS",
	"HIDEKI NAGANUMA",
	"THE LATCH BROTHERS",
	"HIDEKI NAGANUMA $nremixed by $nDEAVID SOUL",
	"BS 2000 $nremixed by $nTHE LATCH BROTHERS",
	"HIDEKI NAGANUMA $nremixed by $nTORONTO",
	"THE LATCH BROTHERS",
	"RICHARD JACQUES",
	"HIDEKI NAGANUMA",
	"HIDEKI NAGANUMA",
	"HIDEKI NAGANUMA $nremixed by $nB.B.RIGHTS",
	"HIDEKI NAGANUMA $nremixed by $nB.B.RIGHTS",
	"HIDEKI NAGANUMA $nremixed by $nB.B.RIGHTS"
};
