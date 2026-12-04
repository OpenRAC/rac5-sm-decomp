/* LEVEL_09:0x18BF28 -- caches the keyed lookup 0x95AEB7FA in a global. */
extern int D_001F272C;
extern struct GDE_Sound *func_123000(unsigned int key);

void func_18BF28(void)
{
    {
        struct GDE_Sound *resolved_sound = func_123000(0x95AEB7FAu);
        D_001F272C = (int)resolved_sound;
    }
}
