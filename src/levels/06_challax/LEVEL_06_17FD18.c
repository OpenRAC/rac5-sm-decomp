/* LEVEL_06:0x17FD18 -- looks up the handles of two fixed keys and keeps them in globals. */
extern int D_001F773C;
extern int D_001F7740;
extern struct GDE_Sound *func_1206C0(unsigned int value);

void func_17FD18(void)
{
    {
        struct GDE_Sound *resolved_sound = func_1206C0(0xFCEAA4B5u);
        D_001F773C = (int)resolved_sound;
    }
    {
        struct GDE_Sound *resolved_sound = func_1206C0(0x870043DEu);
        D_001F7740 = (int)resolved_sound;
    }
}
