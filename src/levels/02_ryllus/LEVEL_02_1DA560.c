/* LEVEL_02:0x1DA560 -- placement copy of LEVEL_01_1B7DA8.c: caches the keyed lookup 0x5E9BA7E8 in a global and then runs the follow-up step. */
typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *D_0021DECC;
extern GDE_Sound *func_130418(unsigned int signature);
extern void func_07C280(void);

void func_1DA560(void)
{
    D_0021DECC = func_130418(0x5E9BA7E8u);
    func_07C280();
}
