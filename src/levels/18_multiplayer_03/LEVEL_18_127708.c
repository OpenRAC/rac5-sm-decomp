typedef struct GDE_Sound GDE_Sound;

/* LEVEL_18:0x127708 -- placement copy of LEVEL_01_143950.c: looks up the handles of two fixed keys and keeps them in globals. */
extern GDE_Sound *D_001BE9AC;
extern GDE_Sound *D_001BE9B0;
extern GDE_Sound *func_105B48(unsigned int hash);

void func_127708(void)
{
    D_001BE9AC = func_105B48(0x4172c8a9u);
    D_001BE9B0 = func_105B48(0x58482e4eu);
}
