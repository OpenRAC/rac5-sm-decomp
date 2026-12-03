/* LEVEL_08:0x1CAB60 -- looks up the handle of a fixed key and keeps it in a global. */
extern int D_0025207C;
extern struct GDE_Sound *func_13B5A0(unsigned int value);

void func_1CAB60(void)
{
    {
        struct GDE_Sound *resolved_sound = func_13B5A0(0x534c93f3u);
        D_0025207C = (int)resolved_sound;
    }
}
