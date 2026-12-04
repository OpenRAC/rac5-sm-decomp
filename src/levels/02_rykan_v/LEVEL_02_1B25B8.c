/* LEVEL_02:0x1B25B8 -- placement copy of LEVEL_01_19C8C8.c: caches the keyed lookup 0xDA6F64B6 in a global and then loads the resource set. */
typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *D_0021D9AC;
extern GDE_Sound *func_130418(unsigned int signature);
extern void func_1F0560(void);

void func_1B25B8(void)
{
    D_0021D9AC = func_130418(0xDA6F64B6u);
    func_1F0560();
}
