typedef struct {
    int state;
    int pad4;
    int f8;
} S;

typedef struct {
    char pad0[0x1C6C];
    int f1C6C;
} Q;

extern S D_0022FBE8;
extern int D_001EF3F8;
extern int D_001EF400;
extern int D_001EF404;
extern unsigned char D_001EF41C;
extern int D_001EF414;
extern Q *D_001F3FAC;

extern void func_0BB5D8(void);
extern void func_0BB658(int a);
extern void func_02C198(int a);
extern void func_01AFF8(void);
extern void func_028038(void);
extern void func_1332A0(int a);
extern void func_027C68(void);
void func_01AA20(void)
{
    int g;
    long f; int t;

    switch (D_0022FBE8.state) {
    case 1:
        func_0BB5D8();
        break;
    case 2:
    case 3:
    case 4:
        break;
    case 5:
        func_02C198(D_001EF414);
        func_01AFF8();
        break;
    case 6:
        func_0BB658(D_0022FBE8.f8);
        break;
    case 7:
        g = D_001EF3F8;
        D_001EF400 = 0;
        D_001EF404 = 5;
        if (g == -1)
            D_001EF3F8 = D_0022FBE8.f8;
        f = 0;
        if (D_001EF3F8 != 0)
            { t = (D_001EF41C != 0); f = t; }
        if (f & 0xFF) {
            func_028038();
            func_1332A0(D_001F3FAC->f1C6C);
        }
        func_027C68();
        func_027CD8();
        break;
    case 8:
    case 9:
    case 10:
        break;
    }
    D_0022FBE8.f8 = 0;
}
