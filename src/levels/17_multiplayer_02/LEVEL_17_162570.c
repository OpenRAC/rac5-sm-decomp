/* LEVEL_17:0x162570 -- placement copy of LEVEL_01_19C8C8.c: caches the keyed lookup 0xDA6F64B6 in a global and then loads the resource set. */
extern int D_001B15DC;
extern struct GDE_Sound *func_106410(unsigned int value);
extern void func_1816F8(void);

void func_162570(void)
{
    {
        struct GDE_Sound *resolved_sound = func_106410(0xDA6F64B6u);
        D_001B15DC = (int)resolved_sound;
    }
    func_1816F8();
}
