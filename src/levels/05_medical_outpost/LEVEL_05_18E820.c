/* LEVEL_05:0x18E820 -- calls a helper for the first two table entries and stores each result in a second table. */

extern struct GDE_Sound *func_1259E0(unsigned int signature);
extern unsigned int D_00211DA8[];
extern struct WAD_FILE_SOUND_BLOCK *D_0038E4A0[];

void func_18E820(void)
{
    unsigned int i;

    for (i = 0; i < 2; i++) {
        D_0038E4A0[i] = ((struct WAD_FILE_SOUND_BLOCK *)func_1259E0(D_00211DA8[i]));
    }
}
