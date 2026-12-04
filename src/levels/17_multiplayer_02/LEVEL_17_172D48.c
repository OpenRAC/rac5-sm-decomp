/* LEVEL_17:0x172D48 -- placement copy of LEVEL_06_1B3740.c: stores the handle looked up for one fixed key. */
extern int D_001B18C0;
extern struct GDE_Sound *func_106410(unsigned int);

void func_172D48(void)
{
    {
        struct GDE_Sound *resolved_sound = func_106410(0x28c985a4u);
        D_001B18C0 = (int)resolved_sound;
    }
}
