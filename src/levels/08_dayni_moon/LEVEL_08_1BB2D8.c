/* LEVEL_08:0x1BB2D8 -- placement copy of LEVEL_04_19A5A8.c: stores the id looked up for a fixed hash into a global. */
extern int D_00251E0C;
extern struct GDE_Sound *func_13B5A0(unsigned int value);

void func_1BB2D8(void)
{
    {
        struct GDE_Sound *resolved_sound = func_13B5A0(0x8BE62A0Bu);
        D_00251E0C = (int)resolved_sound;
    }
}
