/* LEVEL_16:0x16BDD0 -- placement copy of LEVEL_01_19C8C8.c: caches the keyed lookup 0xDA6F64B6 in a global and then loads the resource set. */
extern int D_001BE0A4;
extern struct GDE_Sound *func_106E98(unsigned int value);
extern void func_18E0B0(void);

void func_16BDD0(void)
{
    {
        struct GDE_Sound *resolved_sound = func_106E98(0xDA6F64B6u);
        D_001BE0A4 = (int)resolved_sound;
    }
    func_18E0B0();
}
