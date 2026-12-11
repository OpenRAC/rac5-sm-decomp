/* LEVEL_15:0x0F3BB8 -- copy of the FRONTEND source at 0x0225B8, with this module's local names. */
typedef struct {
    int flag;
    unsigned int mode;
    int b;
    int c;
    int d;
    int e;
} Rec;

extern Rec *D_0015B9F4;
extern unsigned int D_0015B9FC;
extern unsigned int D_0015BA00;

extern void func_0DE798(unsigned int value);
extern void func_0F3768(Rec *obj);
extern void func_0F37D8(void);
extern void func_0F38B8(void);
extern void func_0F39C0(void);
extern void func_0F3AB8(void);

void func_0225B8(void)
{
    switch (D_0015B9F4->mode) {
    case 2:
        if (D_0015BA00 != 0xFFFFFFFFu) {
            func_0DE798(D_0015BA00);
            D_0015BA00 = 0xFFFFFFFFu;
        }
        func_0F3768(D_0015B9F4);
        break;
    case 1:
        switch (D_0015B9FC) {
        case 1:
            func_0F37D8();
            break;
        case 2:
            func_0F38B8();
            break;
        case 3:
            func_0F39C0();
            break;
        case 4:
            func_0F3AB8();
            break;
        }
        break;
    case 0:
    default:
        if (D_0015B9F4->c != 0) {
            D_0015B9F4->mode = 1;
            D_0015B9FC = 1;
        }
        break;
    }
}
