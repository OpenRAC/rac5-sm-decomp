typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *D_001B979C;
extern GDE_Sound *func_105B48(unsigned int hash);

void func_112610(void)
{
    D_001B979C = func_105B48(0x97A6D9B1u);
}
