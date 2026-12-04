/* LEVEL_04:0x1CC6F8 -- placement copy of LEVEL_01_1B9838.c: stores the lookup result for the constant key 0x2FD16502 in a global, then runs the shared handler for entry 14. */
extern int D_002226C8;
extern struct GDE_Sound *func_1364E8(unsigned int value);
extern void func_0F6C80(int index);

void func_1CC6F8(void)
{
    {
        struct GDE_Sound *resolved_sound = func_1364E8(0x2FD16502u);
        D_002226C8 = (int)resolved_sound;
    }
    func_0F6C80(14);
}
