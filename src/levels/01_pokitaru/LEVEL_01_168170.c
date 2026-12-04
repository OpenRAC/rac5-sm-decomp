/* LEVEL_01:0x168170 -- looks up the handles of two fixed keys and keeps them in globals. */
extern int D_0020764C;
extern int D_00207650;
extern struct GDE_Sound *func_12A068(unsigned int value);

void func_168170(void)
{
    {
        struct GDE_Sound *resolved_sound = func_12A068(0x764b209au);
        D_0020764C = (int)resolved_sound;
    }
    {
        struct GDE_Sound *resolved_sound = func_12A068(0x15ada566u);
        D_00207650 = (int)resolved_sound;
    }
}
