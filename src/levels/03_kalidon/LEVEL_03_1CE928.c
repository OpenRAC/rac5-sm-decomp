/* LEVEL_03:0x1CE928 -- placement copy of LEVEL_01_1B9838.c: stores the lookup result for the constant key 0x2FD16502 in a global, then runs the shared handler for entry 14. */
typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *D_00221E30;
extern GDE_Sound *func_1282D0(unsigned int signature);
extern void func_0EDFE0(int index);

void func_1CE928(void)
{
    D_00221E30 = func_1282D0(0x2FD16502u);
    func_0EDFE0(14);
}
