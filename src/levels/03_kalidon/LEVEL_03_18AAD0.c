/* LEVEL_03:0x18AAD0 -- stores the lookup result for a constant key in a global. */
typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *D_0022118C;
extern GDE_Sound *func_1282D0(unsigned int signature);

void func_18AAD0(void)
{
    D_0022118C = func_1282D0(0xD0E658AFu);
}
