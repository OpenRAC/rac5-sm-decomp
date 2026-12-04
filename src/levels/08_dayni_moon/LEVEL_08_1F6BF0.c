/* LEVEL_08:0x1F6BF0 -- placement copy of LEVEL_01_1B9838.c: stores the lookup result for the constant key 0x2FD16502 in a global, then runs the shared handler for entry 14. */
extern int D_00252770;
extern struct GDE_Sound *func_13B5A0(unsigned int value);
extern void func_0FB190(int index);

void func_1F6BF0(void)
{
    {
        struct GDE_Sound *resolved_sound = func_13B5A0(0x2FD16502u);
        D_00252770 = (int)resolved_sound;
    }
    func_0FB190(14);
}
