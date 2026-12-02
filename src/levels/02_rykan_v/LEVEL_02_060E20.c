typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *D_00209864;
extern GDE_Sound *func_130418(unsigned int signature);

void func_060E20(void)
{
    if (D_00209864 == 0)
        D_00209864 = func_130418(0xC81E4D83u);
}
