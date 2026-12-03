/* LEVEL_23:0x19BDF0 -- placement copy of LEVEL_01_1B9838.c: stores the lookup result for the constant key 0x2FD16502 in a global, then runs the shared handler for entry 14. */
extern int D_001DC268;
extern struct GDE_Sound *func_11AEE0(unsigned int value);
extern void func_0E2630(int index);

void func_19BDF0(void)
{
    {
        struct GDE_Sound *resolved_sound = func_11AEE0(0x2FD16502u);
        D_001DC268 = (int)resolved_sound;
    }
    func_0E2630(14);
}
