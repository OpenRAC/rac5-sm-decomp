/* LEVEL_02:0x1DB4D0 -- placement copy of LEVEL_01_1B9838.c: stores the lookup result for the constant key 0x2FD16502 in a global, then runs the shared handler for entry 14. */
typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *D_0021DEE8;
extern GDE_Sound *func_130418(unsigned int signature);
extern void func_0F58F8(int index);

void func_1DB4D0(void)
{
    D_0021DEE8 = func_130418(0x2FD16502u);
    func_0F58F8(14);
}
