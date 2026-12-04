typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *D_001A3B08;
extern GDE_Sound *func_106E98(unsigned int signature);

void func_064FE8(void)
{
    D_001A3B08 = func_106E98(0x22493429u);
}
