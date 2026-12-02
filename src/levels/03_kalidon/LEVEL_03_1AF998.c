/* LEVEL_03:0x1AF998 -- placement copy of LEVEL_01_19C8C8.c: caches the keyed lookup 0xDA6F64B6 in a global and then loads the resource set. */
typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *D_00221924;
extern GDE_Sound *func_1282D0(unsigned int signature);
extern void func_1F0698(void);

void func_1AF998(void)
{
    D_00221924 = func_1282D0(0xDA6F64B6u);
    func_1F0698();
}
