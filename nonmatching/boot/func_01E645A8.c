/*
 * Isolated SN link, pinned (-O2 -G0). 532 bytes for a 532-byte body.
 * 123 differing words, first at +0x0.
 * Recover the source alignment for the two 84-byte block copies and
 * their distinct storage addresses.
 */
/* USA boot: prepare, sign and select the multiplayer memory-card save. */
typedef struct { unsigned int words[21]; } SavePart;
typedef struct {
    SavePart part[2];
    unsigned int stamp;
} MultiplayerSave;

extern unsigned char g_McpGlobals[];
extern MultiplayerSave D_01F28300;
extern unsigned char D_01F4A640[];

extern unsigned int SIG_CalcSignature__FPCci(const unsigned char *, int);
extern void MEMCARD_SetMultiplayerSave__Fb(int);

void func_01E645A8(void)
{
    unsigned char *state = D_01F4A640;
    const unsigned char *globals = g_McpGlobals + 0x10000;
    unsigned int signature;

    D_01F28300.stamp = *(const unsigned int *)(globals + 20384);
    D_01F28300.part[0] = *(const SavePart *)(globals + 17188);
    D_01F28300.part[1] = *(const SavePart *)(globals + 18716);
    *(unsigned short *)(state + 70) = 1;
    signature = SIG_CalcSignature__FPCci((const unsigned char *)&D_01F28300, 172);
    state[27] = 2;
    *(unsigned int *)(state + 72) = signature;
    state[26] = 11;
    MEMCARD_SetMultiplayerSave__Fb(1);
}
