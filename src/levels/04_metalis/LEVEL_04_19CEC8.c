/* LEVEL_04:0x19CEC8 -- stores the lookup result for a constant key in a global. */
extern int D_00221E4C;
extern struct GDE_Sound *func_1364E8(unsigned int value);

void func_19CEC8(void)
{
    {
        struct GDE_Sound *resolved_sound = func_1364E8(0x1110E251u);
        D_00221E4C = (int)resolved_sound;
    }
}
