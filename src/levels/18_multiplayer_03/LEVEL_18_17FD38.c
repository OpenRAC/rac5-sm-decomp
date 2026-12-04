typedef struct GDE_Sound GDE_Sound;

/* LEVEL_18:0x17FD38 -- placement copy of LEVEL_06_1B3740.c: stores the handle looked up for one fixed key. */
extern GDE_Sound *D_001BF910;
extern GDE_Sound *func_105B48(unsigned int hash);

void func_17FD38(void)
{
    D_001BF910 = func_105B48(0x28c985a4u);
}
