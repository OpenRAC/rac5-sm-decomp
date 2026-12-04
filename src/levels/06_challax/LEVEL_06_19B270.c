/* LEVEL_06:0x19B270 -- looks up the handles of two fixed keys and keeps them in globals. */
extern int D_001F7BD4;
extern int D_001F7BD8;
extern struct GDE_Sound *func_1206C0(unsigned int value);

void func_19B270(void)
{
    {
        struct GDE_Sound *resolved_sound = func_1206C0(0x7d175f5eu);
        D_001F7BD4 = (int)resolved_sound;
    }
    {
        struct GDE_Sound *resolved_sound = func_1206C0(0x82ab52a7u);
        D_001F7BD8 = (int)resolved_sound;
    }
}
