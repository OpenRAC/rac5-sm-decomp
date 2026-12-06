/* LEVEL_02:0x19FB40 -- stores the value looked up for a fixed hash into a global. */
typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *D_0021D5C4;
extern GDE_Sound *func_130418(unsigned int signature);

void func_19FB40(void)
{
    D_0021D5C4 = func_130418(0xE8D8E5A6u);
}
