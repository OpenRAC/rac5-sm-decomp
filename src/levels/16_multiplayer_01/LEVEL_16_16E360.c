/* LEVEL_16:0x16E360 -- looks up the handle of a fixed key and keeps it in a global. */
extern int D_001BE1F4;
extern struct GDE_Sound *func_106E98(unsigned int value);

void func_16E360(void)
{
    {
        struct GDE_Sound *resolved_sound = func_106E98(0x90161bffu);
        D_001BE1F4 = (int)resolved_sound;
    }
}
