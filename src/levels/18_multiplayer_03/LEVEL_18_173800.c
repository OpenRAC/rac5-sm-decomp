typedef struct GDE_Sound GDE_Sound;

/* LEVEL_18:0x173800 -- placement copy of LEVEL_06_1B3740.c: stores the handle looked up for one fixed key. */
extern GDE_Sound *D_001BF828;
extern GDE_Sound *func_105B48(unsigned int hash);

void func_173800(void)
{
    D_001BF828 = func_105B48(0x28c985a4u);
}
