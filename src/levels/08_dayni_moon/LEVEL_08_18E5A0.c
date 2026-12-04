/* LEVEL_08:0x18E5A0 -- looks up the handle of a fixed key and keeps it in a global. */
extern int D_00250BF4;
extern struct GDE_Sound *func_13B5A0(unsigned int);

void func_18E5A0(void)
{
    {
        struct GDE_Sound *resolved_sound = func_13B5A0(0xD54A1F13u);
        D_00250BF4 = (int)resolved_sound;
    }
}
