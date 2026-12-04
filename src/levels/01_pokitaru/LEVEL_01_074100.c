typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *D_001F60B8;
extern GDE_Sound *func_12A068(unsigned int signature);

void func_074100(void)
{
    D_001F60B8 = func_12A068(0x22493429u);
}
