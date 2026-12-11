/* LEVEL_20:0x0E4848 -- copy of the FRONTEND source at 0x0225B8, with this module's local names. */
typedef struct {
    int flag;
    unsigned int mode;
    int b;
    int c;
    int d;
    int e;
} Rec;

extern Rec *D_00117264;
extern unsigned int D_0011726C;
extern unsigned int D_00117270;

extern void func_0D3988(unsigned int value);
extern void func_0E43F8(Rec *obj);
extern void func_0E4468(void);
extern void func_0E4548(void);
extern void func_0E4650(void);
extern void func_0E4748(void);

void func_0225B8(void)
{
    switch (D_00117264->mode) {
    case 2:
        if (D_00117270 != 0xFFFFFFFFu) {
            func_0D3988(D_00117270);
            D_00117270 = 0xFFFFFFFFu;
        }
        func_0E43F8(D_00117264);
        break;
    case 1:
        switch (D_0011726C) {
        case 1:
            func_0E4468();
            break;
        case 2:
            func_0E4548();
            break;
        case 3:
            func_0E4650();
            break;
        case 4:
            func_0E4748();
            break;
        }
        break;
    case 0:
    default:
        if (D_00117264->c != 0) {
            D_00117264->mode = 1;
            D_0011726C = 1;
        }
        break;
    }
}
