typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *D_001A4F88;
extern GDE_Sound *func_105B48(unsigned int signature);

void func_064838(void)
{
    D_001A4F88 = func_105B48(0x22493429u);
}
