/* LEVEL_02:0x1A4148 -- stores the handle returned for a fixed hash into a global. */
typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *D_0021D60C;
extern GDE_Sound *func_130418(unsigned int signature);

void func_1A4148(void)
{
    D_0021D60C = func_130418(0xA8FFAB55u);
}
