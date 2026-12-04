/* LEVEL_17:0x16ADA8 -- stores the lookup result for the packed key in a global. */
extern int D_001B1814;
extern struct GDE_Sound *func_106410(unsigned int);

void func_16ADA8(void)
{
    {
        struct GDE_Sound *resolved_sound = func_106410(0x2037B766u);
        D_001B1814 = (int)resolved_sound;
    }
}
