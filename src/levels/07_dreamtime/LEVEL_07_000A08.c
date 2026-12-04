/* LEVEL_07:0x000A08 -- placement copy of LEVEL_01_000A08.c: calls a helper for six table entries and stores each result in a second table. */

extern struct GDE_Sound *func_12D068(unsigned int signature);
extern void *D_00220628[];
extern int D_00203528[];

void func_000A08(void)
{
    unsigned int i;

    for (i = 0; i < 6; i++) {
        D_00203528[i] = ((int)func_12D068((unsigned int)(D_00220628[i])));
    }
}
