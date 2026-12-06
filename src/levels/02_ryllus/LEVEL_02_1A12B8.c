/* LEVEL_02:0x1A12B8 -- stores the result of func_130418 for a fixed key (0x462A168B) in a global. */
typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *D_0021D5D4;
extern GDE_Sound *func_130418(unsigned int signature);

void func_1A12B8(void)
{
    D_0021D5D4 = func_130418(0x462A168Bu);
}
