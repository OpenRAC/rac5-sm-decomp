/* FRONTEND:0x0225B8 -- dispatch on the unsigned mode of the active record (2, 1,
 * then 0 and default), resetting the pending callback slot when it is set. */
typedef struct {
    int flag;
    unsigned int mode;
    int b;
    int c;
    int d;
    int e;
} Rec;

extern Rec *D_0003285C;
extern unsigned int D_00032864;
extern unsigned int D_00032868;

extern void func_01E570(unsigned int value);
extern void func_022168(Rec *obj);
extern void func_0221D8(void);
extern void func_0222B8(void);
extern void func_0223C0(void);
extern void func_0224B8(void);

void func_0225B8(void)
{
    switch (D_0003285C->mode) {
    case 2:
        if (D_00032868 != 0xFFFFFFFFu) {
            func_01E570(D_00032868);
            D_00032868 = 0xFFFFFFFFu;
        }
        func_022168(D_0003285C);
        break;
    case 1:
        switch (D_00032864) {
        case 1:
            func_0221D8();
            break;
        case 2:
            func_0222B8();
            break;
        case 3:
            func_0223C0();
            break;
        case 4:
            func_0224B8();
            break;
        }
        break;
    case 0:
    default:
        if (D_0003285C->c != 0) {
            D_0003285C->mode = 1;
            D_00032864 = 1;
        }
        break;
    }
}
