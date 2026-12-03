/* LEVEL_04:0x19A5A8 -- stores the id looked up for a fixed hash into a global. */
extern int D_00221E24;
extern struct GDE_Sound *func_1364E8(unsigned int value);

void func_19A5A8(void)
{
    {
        struct GDE_Sound *resolved_sound = func_1364E8(0x8BE62A0Bu);
        D_00221E24 = (int)resolved_sound;
    }
}
