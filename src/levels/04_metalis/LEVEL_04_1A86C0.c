/* LEVEL_04:0x1A86C0 -- placement copy of LEVEL_01_19C8C8.c: caches the keyed lookup 0xDA6F64B6 in a global and then loads the resource set. */
extern int D_0022207C;
extern struct GDE_Sound *func_1364E8(unsigned int value);
extern void func_1F32B8(void);

void func_1A86C0(void)
{
    {
        struct GDE_Sound *resolved_sound = func_1364E8(0xDA6F64B6u);
        D_0022207C = (int)resolved_sound;
    }
    func_1F32B8();
}
