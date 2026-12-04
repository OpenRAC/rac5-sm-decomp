/* LEVEL_10:0x1563C0 -- placement copy of LEVEL_06_14DF70.c: selects state 0x16 and stores the lookup result for a fixed id in a global. */
extern int D_0039CCE8;
extern void func_0EF088(int);
extern struct GDE_Sound *func_127EC8(unsigned int);

void func_1563C0(void)
{
    func_0EF088(0x16);
    {
        struct GDE_Sound *resolved_sound = func_127EC8(0xFC17ADFFu);
        D_0039CCE8 = (int)resolved_sound;
    }
}
