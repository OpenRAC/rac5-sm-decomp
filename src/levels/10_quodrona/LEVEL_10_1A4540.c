/* LEVEL_10:0x1A4540 -- placement copy of LEVEL_01_19C8C8.c: caches the keyed lookup 0xDA6F64B6 in a global and then loads the resource set. */
extern int D_00211884;
extern struct GDE_Sound *func_127EC8(unsigned int value);
extern void func_1E1730(void);

void func_1A4540(void)
{
    {
        struct GDE_Sound *resolved_sound = func_127EC8(0xDA6F64B6u);
        D_00211884 = (int)resolved_sound;
    }
    func_1E1730();
}
