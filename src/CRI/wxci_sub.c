// CompileFlags: /O2 /Gy
/* CRI wxCi's settings, the folder that file names are relative to and the way of reading: wxci_sub.obj of the CRI ADX
   library. */
#include <xtl.h>
#include "cri_cvfs.h"

// Address: 0x00276C00
char wxci_root_dir[256];

// Address: 0x00140110
// Status: matching
void wxCiSetRootDir(char *s)
{
	if (s == 0) {
		wxci_root_dir[0] = 0;
		return;
	}
	lstrcpyA(wxci_root_dir, s);
}

// Address: 0x002615C0
Sint32 wxci_rdmode = 0;
