/* USA LEVEL_18.REL copy of the accepted LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_1B1DC8.c
   (LEVEL_01.REL 0x1B1DC8), placed at 0x18B028..+96. Calls and data
   use this module's local addresses; the comments below describe the original. */
extern char D_0018BC00[];
extern char D_0018BA10[];
extern void func_086E78(void *out, unsigned int mode, const void *data,
                        int size, int first, int second, const void *extra);
extern int func_087050(void *out);

void func_1B1DC8(unsigned int value) {
    char local[16];
    unsigned int mode = (value & 0xFFFFFFC3u) | 4u;
    mode &= 0xFFFFFFFCu;
    func_086E78(local, mode | 1u, D_0018BC00, 60, 0, -1, D_0018BA10);
    func_087050(local);
}
