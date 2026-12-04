/* LEVEL_17:0x15E840 -- stores the lookup result for a fixed key in a global. */
extern int D_001B1584;
extern struct GDE_Sound *func_106410(unsigned int);

void func_15E840(void)
{
    {
        struct GDE_Sound *resolved_sound = func_106410(0x4DF20ABAu);
        D_001B1584 = (int)resolved_sound;
    }
}
