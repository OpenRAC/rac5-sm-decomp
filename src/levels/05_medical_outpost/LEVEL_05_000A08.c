/* LEVEL_05:0x000A08 -- placement copy of LEVEL_01_000A08.c: calls a helper for six table entries and stores each result in a second table. */

extern struct GDE_Sound *func_1259E0(unsigned int signature);
extern void *D_001FA828[];
extern int D_001DE5A8[];

void func_000A08(void)
{
    unsigned int i;

    for (i = 0; i < 6; i++) {
        D_001DE5A8[i] = (int)((struct WAD_FILE_SOUND_BLOCK *)func_1259E0((unsigned int)D_001FA828[i]));
    }
}
