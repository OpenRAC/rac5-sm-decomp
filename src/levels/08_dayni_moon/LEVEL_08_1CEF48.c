/* LEVEL_08:0x1CEF48 -- placement copy of LEVEL_01_19C8C8.c: caches the keyed lookup 0xDA6F64B6 in a global and then loads the resource set. */
extern int D_002520EC;
extern struct GDE_Sound *func_13B5A0(unsigned int value);
extern void func_21D628(void);

void func_1CEF48(void)
{
    {
        struct GDE_Sound *resolved_sound = func_13B5A0(0xDA6F64B6u);
        D_002520EC = (int)resolved_sound;
    }
    func_21D628();
}
