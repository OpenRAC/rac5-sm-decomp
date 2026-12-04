/* LEVEL_17:0x164B00 -- placement copy of LEVEL_16_16E360.c: looks up the handle of a fixed key and keeps it in a global. */
extern int D_001B172C;
extern struct GDE_Sound *func_106410(unsigned int value);

void func_164B00(void)
{
    {
        struct GDE_Sound *resolved_sound = func_106410(0x90161bffu);
        D_001B172C = (int)resolved_sound;
    }
}
