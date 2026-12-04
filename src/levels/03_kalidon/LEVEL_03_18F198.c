/* LEVEL_03:0x18F198 -- stores the lookup result for a constant key in a global. */
typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *D_00221318;
extern GDE_Sound *func_1282D0(unsigned int signature);

void func_18F198(void)
{
    D_00221318 = func_1282D0(0x0B406745u);
}
