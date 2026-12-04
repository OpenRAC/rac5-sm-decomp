/* LEVEL_03:0x000A08 -- placement copy of LEVEL_01_000A08.c: calls a helper for six table entries and stores each result in a second table. */

typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *func_1282D0(unsigned int signature);
extern unsigned int D_00224828[];
extern GDE_Sound *D_002078A8[];

void func_000A08(void)
{
    unsigned int i;

    for (i = 0; i < 6; i++) {
        D_002078A8[i] = func_1282D0(D_00224828[i]);
    }
}
