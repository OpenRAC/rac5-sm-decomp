/* LEVEL_03:0x1330B8 -- copy of the FRONTEND source at 0x0225B8, with this module's local names. */
typedef struct {
    int flag;
    unsigned int mode;
    int b;
    int c;
    int d;
    int e;
} Rec;

extern Rec *D_0021F714;
extern unsigned int D_0021F71C;
extern unsigned int D_0021F720;

extern void func_1185A8(unsigned int value);
extern void func_132C68(Rec *obj);
extern void func_132CD8(void);
extern void func_132DB8(void);
extern void func_132EC0(void);
extern void func_132FB8(void);

void func_0225B8(void)
{
    switch (D_0021F714->mode) {
    case 2:
        if (D_0021F720 != 0xFFFFFFFFu) {
            func_1185A8(D_0021F720);
            D_0021F720 = 0xFFFFFFFFu;
        }
        func_132C68(D_0021F714);
        break;
    case 1:
        switch (D_0021F71C) {
        case 1:
            func_132CD8();
            break;
        case 2:
            func_132DB8();
            break;
        case 3:
            func_132EC0();
            break;
        case 4:
            func_132FB8();
            break;
        }
        break;
    case 0:
    default:
        if (D_0021F714->c != 0) {
            D_0021F714->mode = 1;
            D_0021F71C = 1;
        }
        break;
    }
}
