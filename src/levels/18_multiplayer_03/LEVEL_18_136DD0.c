typedef struct GDE_Sound GDE_Sound;

/* LEVEL_18:0x136DD0 -- placement copy of LEVEL_01_159648.c: stores one hashed lookup result into two globals. */
extern GDE_Sound *D_001BEB9C;
extern GDE_Sound *D_001BEBB4;
extern GDE_Sound *func_105B48(unsigned int hash);

void func_136DD0(void)
{
    GDE_Sound *v = func_105B48(0x56B82993u);

    D_001BEB9C = v;
    D_001BEBB4 = v;
}
