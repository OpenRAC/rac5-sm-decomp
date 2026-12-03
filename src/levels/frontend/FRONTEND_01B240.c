extern int D_00030574;
extern int D_00030580;
extern char D_000309F0[];

extern void func_016200(void);
extern int func_001B20(int a);
extern void func_01B158(void);
extern void func_012A18(void *p);
extern void func_00BC88(void);
extern void func_00E4A8(int a, int b, int c, int d, unsigned int e);

void func_01B240(void)
{
    unsigned int v;

    switch (D_00030574) {
    case 47:
        func_016200();
        break;
    case 5:
        v = D_00030580;
        if (v != 4) {
            if (v < 4) {
                v = 0;
            } else if (v >= 0xD) {
                v = 0;
            } else if (v >= 0xB) {
                func_01B158();
                func_012A18(D_000309F0);
                break;
            } else {
                v = 0;
            }
            func_00E4A8(v, 0, 0x1E0, 0x110, 0xFF000000);
        }
        break;
    case 11:
    case 12:
    case 30:
        if (func_001B20(7) == 0) {
            func_01B158();
            func_012A18(D_000309F0);
        }
        break;
    case 22:
    case 28:
    case 34:
    case 35:
    case 36:
        func_01B158();
        func_012A18(D_000309F0);
        break;
    case 1:
    default:
        break;
    }
    func_00BC88();
}
