typedef struct GDE_Sound GDE_Sound;

/* LEVEL_18:0x1539A8 -- looks up the handle of a fixed key and keeps it in a global. */
extern GDE_Sound *D_001BF0AC;
extern GDE_Sound *func_105B48(unsigned int hash);

void func_1539A8(void)
{
    D_001BF0AC = func_105B48(0x6D8744B1u);
}
