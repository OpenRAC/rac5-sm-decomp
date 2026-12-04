typedef struct GDE_Sound GDE_Sound;

/* LEVEL_18:0x131E68 -- placement copy of LEVEL_01_14E098.c: stores the handle returned by the keyed lookup in the global. */
extern GDE_Sound *D_001BEAAC;
extern GDE_Sound *func_105B48(unsigned int hash);

void func_131E68(void)
{
    D_001BEAAC = func_105B48(0xB29AAD12u);
}
