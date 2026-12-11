/* LEVEL_22:0x10C1C0 -- copy of the FRONTEND source at 0x0225B8, with this module's local names. */
typedef struct {
    int flag;
    unsigned int mode;
    int b;
    int c;
    int d;
    int e;
} Rec;

extern Rec *D_00166074;
extern unsigned int D_0016607C;
extern unsigned int D_00166080;

extern void func_0F48F8(unsigned int value);
extern void func_10BD70(Rec *obj);
extern void func_10BDE0(void);
extern void func_10BEC0(void);
extern void func_10BFC8(void);
extern void func_10C0C0(void);

void func_0225B8(void)
{
    switch (D_00166074->mode) {
    case 2:
        if (D_00166080 != 0xFFFFFFFFu) {
            func_0F48F8(D_00166080);
            D_00166080 = 0xFFFFFFFFu;
        }
        func_10BD70(D_00166074);
        break;
    case 1:
        switch (D_0016607C) {
        case 1:
            func_10BDE0();
            break;
        case 2:
            func_10BEC0();
            break;
        case 3:
            func_10BFC8();
            break;
        case 4:
            func_10C0C0();
            break;
        }
        break;
    case 0:
    default:
        if (D_00166074->c != 0) {
            D_00166074->mode = 1;
            D_0016607C = 1;
        }
        break;
    }
}
