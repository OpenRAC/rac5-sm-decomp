/* LEVEL_07:0x1AEA38 -- placement copy of LEVEL_01_19C8C8.c: caches the keyed lookup 0xDA6F64B6 in a global and then loads the resource set. */
extern int D_0021D584;
extern struct GDE_Sound *func_12D068(unsigned int value);
extern void func_1EA080(void);

void func_1AEA38(void)
{
    {
        struct GDE_Sound *resolved_sound = func_12D068(0xDA6F64B6u);
        D_0021D584 = (int)resolved_sound;
    }
    func_1EA080();
}
