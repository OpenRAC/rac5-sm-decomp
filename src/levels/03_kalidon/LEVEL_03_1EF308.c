/* LEVEL_03:0x1EF308 -- placement copy of LEVEL_01_1BF8A8.c: stores the result of a hashed lookup in a global. */
typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *D_00222514;
extern GDE_Sound *func_1282D0(unsigned int signature);

void func_1EF308(void)
{
    D_00222514 = func_1282D0(0xFC17ADFFu);
}
