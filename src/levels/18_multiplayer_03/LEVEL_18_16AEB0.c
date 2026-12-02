typedef struct GDE_Sound GDE_Sound;

/* LEVEL_18:0x16AEB0 -- placement copy of LEVEL_17_15E840.c: stores the lookup result for a fixed key in a global. */
extern GDE_Sound *D_001BF594;
extern GDE_Sound *func_105B48(unsigned int hash);

void func_16AEB0(void)
{
    D_001BF594 = func_105B48(0x4DF20ABAu);
}
