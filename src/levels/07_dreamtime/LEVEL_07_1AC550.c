/* LEVEL_07:0x1AC550 -- looks up two fixed ids and stores the handles in two consecutive globals. */
extern int D_0021D55C;
extern int D_0021D560;
extern struct GDE_Sound *func_12D068(unsigned int id);

void func_1AC550(void)
{
    {
        struct GDE_Sound *resolved_sound = func_12D068(0x3C51D819u);
        D_0021D55C = (int)resolved_sound;
    }
    {
        struct GDE_Sound *resolved_sound = func_12D068(0xCF9217BAu);
        D_0021D560 = (int)resolved_sound;
    }
}
