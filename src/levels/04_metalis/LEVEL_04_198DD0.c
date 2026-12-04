/* LEVEL_04:0x198DD0 -- stores the handle looked up for a fixed key in a global, runs the shared setup on the object and selects entry 30. */
extern int D_00221E18;
extern struct GDE_Sound *func_1364E8(unsigned int value);
extern void func_035438(void);
extern void func_0F6C80(int index);

void func_198DD0(void *p)
{
    {
        struct GDE_Sound *resolved_sound = func_1364E8(0xA0B10063u);
        D_00221E18 = (int)resolved_sound;
    }
    ((void (*)(void *))func_035438)(p);
    func_0F6C80(0x1E);
}
