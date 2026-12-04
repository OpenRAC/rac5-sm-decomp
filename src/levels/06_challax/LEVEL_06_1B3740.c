/* LEVEL_06:0x1B3740 -- stores the handle looked up for one fixed key. */
extern int D_001F7E6C;
extern struct GDE_Sound *func_1206C0(unsigned int);

void func_1B3740(void)
{
    {
        struct GDE_Sound *resolved_sound = func_1206C0(0x28c985a4u);
        D_001F7E6C = (int)resolved_sound;
    }
}
