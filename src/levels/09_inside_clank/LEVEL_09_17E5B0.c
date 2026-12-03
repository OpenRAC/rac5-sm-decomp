/* LEVEL_09:0x17E5B0 -- caches the keyed lookup 0xFB00F761 in a global. */
extern int D_001F2478;
extern struct GDE_Sound *func_123000(unsigned int key);

void func_17E5B0(void)
{
    {
        struct GDE_Sound *resolved_sound = func_123000(0xFB00F761u);
        D_001F2478 = (int)resolved_sound;
    }
}
