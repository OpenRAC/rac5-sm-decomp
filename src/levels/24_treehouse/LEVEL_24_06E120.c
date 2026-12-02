typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *D_001C6D38;
extern GDE_Sound *func_11FB68(unsigned int signature);

void func_06E120(void)
{
    D_001C6D38 = func_11FB68(0x22493429u);
}
