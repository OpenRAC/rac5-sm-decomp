/* LEVEL_02:0x13B0A0 -- copy of the FRONTEND source at 0x0225B8, with this module's local names. */
typedef struct {
    int flag;
    unsigned int mode;
    int b;
    int c;
    int d;
    int e;
} Rec;

extern Rec *D_0021C054;
extern unsigned int D_0021C05C;
extern unsigned int D_0021C060;

extern void func_120780(unsigned int value);
extern void func_13AC50(Rec *obj);
extern void func_13ACC0(void);
extern void func_13ADA0(void);
extern void func_13AEA8(void);
extern void func_13AFA0(void);

void func_0225B8(void)
{
    switch (D_0021C054->mode) {
    case 2:
        if (D_0021C060 != 0xFFFFFFFFu) {
            func_120780(D_0021C060);
            D_0021C060 = 0xFFFFFFFFu;
        }
        func_13AC50(D_0021C054);
        break;
    case 1:
        switch (D_0021C05C) {
        case 1:
            func_13ACC0();
            break;
        case 2:
            func_13ADA0();
            break;
        case 3:
            func_13AEA8();
            break;
        case 4:
            func_13AFA0();
            break;
        }
        break;
    case 0:
    default:
        if (D_0021C054->c != 0) {
            D_0021C054->mode = 1;
            D_0021C05C = 1;
        }
        break;
    }
}
