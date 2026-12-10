/* LEVEL_04:0x141170 -- copy of the FRONTEND source at 0x0225B8, with this module's local names. */
typedef struct {
    int flag;
    unsigned int mode;
    int b;
    int c;
    int d;
    int e;
} Rec;

extern Rec *D_002204B4;
extern unsigned int D_002204BC;
extern unsigned int D_002204C0;

extern void func_1259A0(unsigned int value);
extern void func_140D20(Rec *obj);
extern void func_140D90(void);
extern void func_140E70(void);
extern void func_140F78(void);
extern void func_141070(void);

void func_0225B8(void)
{
    switch (D_002204B4->mode) {
    case 2:
        if (D_002204C0 != 0xFFFFFFFFu) {
            func_1259A0(D_002204C0);
            D_002204C0 = 0xFFFFFFFFu;
        }
        func_140D20(D_002204B4);
        break;
    case 1:
        switch (D_002204BC) {
        case 1:
            func_140D90();
            break;
        case 2:
            func_140E70();
            break;
        case 3:
            func_140F78();
            break;
        case 4:
            func_141070();
            break;
        }
        break;
    case 0:
    default:
        if (D_002204B4->c != 0) {
            D_002204B4->mode = 1;
            D_002204BC = 1;
        }
        break;
    }
}
