/* LEVEL_17:0x1652A8 -- placement copy of LEVEL_06_1B3740.c: stores the handle looked up for one fixed key. */
extern int D_001B17D8;
extern struct GDE_Sound *func_106410(unsigned int);

void func_1652A8(void)
{
    {
        struct GDE_Sound *resolved_sound = func_106410(0x28c985a4u);
        D_001B17D8 = (int)resolved_sound;
    }
}
