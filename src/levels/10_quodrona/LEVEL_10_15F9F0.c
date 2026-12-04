/* LEVEL_10:0x15F9F0 -- looks up the resource for a fixed id and stores its handle. */
extern int D_00210294;
extern struct GDE_Sound *func_127EC8(unsigned int signature);
void func_15F9F0(void)
{
    {
        struct GDE_Sound *resolved_sound = func_127EC8((unsigned int)((void *)0x6A3FD16E));
        D_00210294 = (int)resolved_sound;
    }
}
