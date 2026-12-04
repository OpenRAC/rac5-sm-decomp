typedef struct GDE_Sound GDE_Sound;

/* LEVEL_18:0x173058 -- placement copy of LEVEL_16_16E360.c: looks up the handle of a fixed key and keeps it in a global. */
extern GDE_Sound *D_001BF77C;
extern GDE_Sound *func_105B48(unsigned int hash);

void func_173058(void)
{
    D_001BF77C = func_105B48(0x90161bffu);
}
