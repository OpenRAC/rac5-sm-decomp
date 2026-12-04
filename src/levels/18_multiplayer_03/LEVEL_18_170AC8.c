typedef struct GDE_Sound GDE_Sound;

/* LEVEL_18:0x170AC8 -- placement copy of LEVEL_01_19C8C8.c: caches the keyed lookup 0xDA6F64B6 in a global and then loads the resource set. */
extern GDE_Sound *D_001BF62C;
extern GDE_Sound *func_105B48(unsigned int hash);
extern void func_18F550(void);

void func_170AC8(void)
{
    D_001BF62C = func_105B48(0xDA6F64B6u);
    func_18F550();
}
