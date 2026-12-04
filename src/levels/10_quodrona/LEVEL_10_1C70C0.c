/* LEVEL_10:0x1C70C0 -- placement copy of LEVEL_01_1B9838.c: stores the lookup result for the constant key 0x2FD16502 in a global, then runs the shared handler for entry 14. */
extern int D_00211CC8;
extern struct GDE_Sound *func_127EC8(unsigned int value);
extern void func_0EF088(int index);

void func_1C70C0(void)
{
    {
        struct GDE_Sound *resolved_sound = func_127EC8(0x2FD16502u);
        D_00211CC8 = (int)resolved_sound;
    }
    func_0EF088(14);
}
