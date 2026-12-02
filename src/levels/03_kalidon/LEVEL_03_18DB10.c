/* LEVEL_03:0x18DB10 -- stores the result of a hashed lookup in a global. */
typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *D_0022120C;
extern GDE_Sound *func_1282D0(unsigned int signature);

void func_18DB10(void)
{
    D_0022120C = func_1282D0(0x2B073BA2u);
}
