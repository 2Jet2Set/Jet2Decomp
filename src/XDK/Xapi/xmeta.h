/* JSRF Decompilation: XDK/Xapi/xmeta.h
The files that hold a title's and a saved game's name and picture, and the words of the first two.
*/

#ifndef _XMETA_
#define _XMETA_

#define MAX_METADATA_LINE 141

static const OCHAR g_cszSaveMetaFileName[] = OTEXT("\\SaveMeta.xbx");
static const int   g_cchSaveMetaFileName   = ARRAYSIZE(g_cszSaveMetaFileName) - 1;

static const OCHAR g_cszTitleMetaFileName[] = OTEXT("\\TitleMeta.xbx");
static const int   g_cchTitleMetaFileName   = ARRAYSIZE(g_cszTitleMetaFileName) - 1;

static const OCHAR g_cszTitleImageFileName[] = OTEXT("\\TitleImage.xbx");
static const int   g_cchTitleImageFileName   = ARRAYSIZE(g_cszTitleImageFileName) - 1;

static const OCHAR g_cszSaveImageFileName[] = OTEXT("\\SaveImage.xbx");
static const int   g_cchSaveImageFileName   = ARRAYSIZE(g_cszSaveImageFileName) - 1;

static const WCHAR g_cszNameTag[] = L"Name";
static const WCHAR g_cszTitleNameTag[] = L"TitleName";

static const OCHAR g_cszStar[] = OTEXT("*");
static const int   g_cchStar   = ARRAYSIZE(g_cszStar) - 1;

static const WCHAR g_cszCRLF[] = L"\r\n";
static const WCHAR g_cszNoCopyTrue[] = L"NoCopy=1\r\n";

#define g_cchCRLF       (ARRAYSIZE(g_cszCRLF) - 1)
#define g_cchNoCopyTrue (ARRAYSIZE(g_cszNoCopyTrue) - 1)

static const WCHAR g_chEqual = L'=';
static const WCHAR g_chUnicodeSignature = 0xfeff;

#endif
