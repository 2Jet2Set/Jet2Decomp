/* The cipher of the effects' DSP code. */
#ifndef DSOUND_CIPHER_H
#define DSOUND_CIPHER_H

#define KEY_SIZE 8

void __stdcall XAudiopUtility_GenerateKey(PUCHAR key);
int __stdcall XAudiopUtility_Decode(PUCHAR key, PUCHAR src, DWORD size, PUCHAR dst, BOOL isKeyEmbedded);

#endif
