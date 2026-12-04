/* LEVEL_06:0x1B1E98 -- resets the first slot and caches two hashed handles in globals. */
extern int D_001F7E3C;
extern int D_001F7E40;
extern void func_0E8808(int index);
extern struct GDE_Sound *func_1206C0(unsigned int value);

void func_1B1E98(void)
{
    func_0E8808(0);
    {
        struct GDE_Sound *resolved_sound = func_1206C0(0x4E5D6E69U);
        D_001F7E3C = (int)resolved_sound;
    }
    {
        struct GDE_Sound *resolved_sound = func_1206C0(0xB3CE430FU);
        D_001F7E40 = (int)resolved_sound;
    }
}
