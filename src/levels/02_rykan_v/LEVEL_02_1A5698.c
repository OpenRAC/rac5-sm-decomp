/* LEVEL_02:0x1A5698 -- placement copy of LEVEL_02_1A4DE8.c: stores the lookup results for two packed ids in globals. */
typedef struct GDE_Sound GDE_Sound;

extern unsigned int D_002AF378;
extern int D_0021D62C;
extern GDE_Sound *D_0021D630;
extern int func_108830(unsigned int value);
extern GDE_Sound *func_130418(unsigned int signature);

void func_1A5698(void)
{
    D_0021D62C = func_108830((D_002AF378 << 16) | 0xa00010c1u);
    D_0021D630 = func_130418(0x4c41081bu);
}
