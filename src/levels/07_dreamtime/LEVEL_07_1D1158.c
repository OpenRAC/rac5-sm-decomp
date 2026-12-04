/* LEVEL_07:0x1D1158 -- placement copy of LEVEL_01_1B9838.c: stores the lookup result for the constant key 0x2FD16502 in a global, then runs the shared handler for entry 14. */
extern int D_0021DB28;
extern struct GDE_Sound *func_12D068(unsigned int value);
extern void func_0F0548(int index);

void func_1D1158(void)
{
    {
        struct GDE_Sound *resolved_sound = func_12D068(0x2FD16502u);
        D_0021DB28 = (int)resolved_sound;
    }
    func_0F0548(14);
}
