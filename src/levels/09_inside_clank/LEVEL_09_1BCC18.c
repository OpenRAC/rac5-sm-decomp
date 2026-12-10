/* USA LEVEL_09.REL copy of the accepted LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_1B1DC8.c
   (LEVEL_01.REL 0x1B1DC8), placed at 0x1BCC18..+96. Calls and data
   use this module's local addresses; the comments below describe the original. */
extern char D_001BD7F0[];
extern char D_001BD600[];
extern void func_0930A0(void *out, unsigned int mode, const void *data,
                        int size, int first, int second, const void *extra);
extern int func_093278(void *out);

void func_1B1DC8(unsigned int value) {
    char local[16];
    unsigned int mode = (value & 0xFFFFFFC3u) | 4u;
    mode &= 0xFFFFFFFCu;
    func_0930A0(local, mode | 1u, D_001BD7F0, 60, 0, -1, D_001BD600);
    func_093278(local);
}
