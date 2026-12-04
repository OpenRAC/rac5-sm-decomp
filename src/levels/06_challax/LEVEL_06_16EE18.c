/* LEVEL_06:0x16EE18 -- resets slot 0 and stores the handle returned for a fixed hash into a global. */
extern int D_001F68AC;
extern void func_0E8808(int index);
extern struct GDE_Sound *func_1206C0(unsigned int value);

void func_16EE18(void)
{
    func_0E8808(0);
    {
        struct GDE_Sound *resolved_sound = func_1206C0(0xE5BB22E4u);
        D_001F68AC = (int)resolved_sound;
    }
}
