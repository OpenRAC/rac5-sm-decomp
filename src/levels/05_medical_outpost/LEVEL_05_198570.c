/* LEVEL_05:0x198570 -- placement copy of LEVEL_01_19C8C8.c: caches the keyed lookup 0xDA6F64B6 in a global and then loads the resource set. */
extern struct WAD_FILE_SOUND_BLOCK *D_001F7B0C;
extern struct WAD_FILE_SOUND_BLOCK *func_1259E0(unsigned int signature);
extern void func_1CACC0(void);

void func_198570(void)
{
    D_001F7B0C = func_1259E0(0xDA6F64B6u);
    func_1CACC0();
}
