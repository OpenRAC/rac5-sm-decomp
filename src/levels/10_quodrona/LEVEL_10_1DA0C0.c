/* USA LEVEL_10.REL copy of the accepted LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_1B1DC8.c
   (LEVEL_01.REL 0x1B1DC8), placed at 0x1DA0C0..+96. Calls and data
   use this module's local addresses; the comments below describe the original. */
extern char D_001DAC98[];
extern char D_001DAAA8[];
extern void func_096CB8(void *out, unsigned int mode, const void *data,
                        int size, int first, int second, const void *extra);
extern int func_096E90(void *out);

void func_1B1DC8(unsigned int value) {
    char local[16];
    unsigned int mode = (value & 0xFFFFFFC3u) | 4u;
    mode &= 0xFFFFFFFCu;
    func_096CB8(local, mode | 1u, D_001DAC98, 60, 0, -1, D_001DAAA8);
    func_096E90(local);
}
