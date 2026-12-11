/* LEVEL_19:0x112100 -- copy of the FRONTEND source at 0x0225B8, with this module's local names. */
typedef struct {
    int flag;
    unsigned int mode;
    int b;
    int c;
    int d;
    int e;
} Rec;

extern Rec *D_001B5D24;
extern unsigned int D_001B5D2C;
extern unsigned int D_001B5D30;

extern void func_0FAD50(unsigned int value);
extern void func_111CB0(Rec *obj);
extern void func_111D20(void);
extern void func_111E00(void);
extern void func_111F08(void);
extern void func_112000(void);

void func_0225B8(void)
{
    switch (D_001B5D24->mode) {
    case 2:
        if (D_001B5D30 != 0xFFFFFFFFu) {
            func_0FAD50(D_001B5D30);
            D_001B5D30 = 0xFFFFFFFFu;
        }
        func_111CB0(D_001B5D24);
        break;
    case 1:
        switch (D_001B5D2C) {
        case 1:
            func_111D20();
            break;
        case 2:
            func_111E00();
            break;
        case 3:
            func_111F08();
            break;
        case 4:
            func_112000();
            break;
        }
        break;
    case 0:
    default:
        if (D_001B5D24->c != 0) {
            D_001B5D24->mode = 1;
            D_001B5D2C = 1;
        }
        break;
    }
}
