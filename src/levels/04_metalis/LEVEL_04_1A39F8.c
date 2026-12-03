/* LEVEL_04:0x1A39F8 -- stores the lookup result for the packed key in a global. */
extern int D_00221FF4;
extern struct GDE_Sound *func_1364E8(unsigned int);

void func_1A39F8(void)
{
    {
        struct GDE_Sound *resolved_sound = func_1364E8(0xEF5C8277u);
        D_00221FF4 = (int)resolved_sound;
    }
}
