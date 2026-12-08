/* LEVEL_02:0x16F018 -- stores the result of a keyed lookup into a global. */
typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *D_0021C534;
extern GDE_Sound *func_130418(unsigned int signature);

void func_16F018(void)
{
    D_0021C534 = func_130418(0x4FEC2174u);
}
