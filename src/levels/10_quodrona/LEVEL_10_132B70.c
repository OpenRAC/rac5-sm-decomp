/* LEVEL_10:0x132B70 -- copy of the FRONTEND source at 0x0225B8, with this module's local names. */
typedef struct {
    int flag;
    unsigned int mode;
    int b;
    int c;
    int d;
    int e;
} Rec;

extern Rec *D_0020FCF4;
extern unsigned int D_0020FCFC;
extern unsigned int D_0020FD00;

extern void func_118650(unsigned int value);
extern void func_132720(Rec *obj);
extern void func_132790(void);
extern void func_132870(void);
extern void func_132978(void);
extern void func_132A70(void);

void func_0225B8(void)
{
    switch (D_0020FCF4->mode) {
    case 2:
        if (D_0020FD00 != 0xFFFFFFFFu) {
            func_118650(D_0020FD00);
            D_0020FD00 = 0xFFFFFFFFu;
        }
        func_132720(D_0020FCF4);
        break;
    case 1:
        switch (D_0020FCFC) {
        case 1:
            func_132790();
            break;
        case 2:
            func_132870();
            break;
        case 3:
            func_132978();
            break;
        case 4:
            func_132A70();
            break;
        }
        break;
    case 0:
    default:
        if (D_0020FCF4->c != 0) {
            D_0020FCF4->mode = 1;
            D_0020FCFC = 1;
        }
        break;
    }
}
