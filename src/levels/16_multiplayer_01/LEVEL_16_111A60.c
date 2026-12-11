/* LEVEL_16:0x111A60 -- copy of the FRONTEND source at 0x0225B8, with this module's local names. */
typedef struct {
    int flag;
    unsigned int mode;
    int b;
    int c;
    int d;
    int e;
} Rec;

extern Rec *D_001B4BA4;
extern unsigned int D_001B4BAC;
extern unsigned int D_001B4BB0;

extern void func_0FAB28(unsigned int value);
extern void func_111610(Rec *obj);
extern void func_111680(void);
extern void func_111760(void);
extern void func_111868(void);
extern void func_111960(void);

void func_0225B8(void)
{
    switch (D_001B4BA4->mode) {
    case 2:
        if (D_001B4BB0 != 0xFFFFFFFFu) {
            func_0FAB28(D_001B4BB0);
            D_001B4BB0 = 0xFFFFFFFFu;
        }
        func_111610(D_001B4BA4);
        break;
    case 1:
        switch (D_001B4BAC) {
        case 1:
            func_111680();
            break;
        case 2:
            func_111760();
            break;
        case 3:
            func_111868();
            break;
        case 4:
            func_111960();
            break;
        }
        break;
    case 0:
    default:
        if (D_001B4BA4->c != 0) {
            D_001B4BA4->mode = 1;
            D_001B4BAC = 1;
        }
        break;
    }
}
