/* LEVEL_02:0x1A3938 -- stores the result of the shared lookup for a fixed key in a global. */
typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *D_0021D604;
extern GDE_Sound *func_130418(unsigned int signature);

void func_1A3938(void)
{
    D_0021D604 = func_130418(0x995215FAu);
}
