/* LEVEL_23:0x126468 -- copy of the FRONTEND source at 0x0225B8, with this module's local names. */
typedef struct {
    int flag;
    unsigned int mode;
    int b;
    int c;
    int d;
    int e;
} Rec;

extern Rec *D_001DA494;
extern unsigned int D_001DA49C;
extern unsigned int D_001DA4A0;

extern void func_10B9A0(unsigned int value);
extern void func_126018(Rec *obj);
extern void func_126088(void);
extern void func_126168(void);
extern void func_126270(void);
extern void func_126368(void);

void func_0225B8(void)
{
    switch (D_001DA494->mode) {
    case 2:
        if (D_001DA4A0 != 0xFFFFFFFFu) {
            func_10B9A0(D_001DA4A0);
            D_001DA4A0 = 0xFFFFFFFFu;
        }
        func_126018(D_001DA494);
        break;
    case 1:
        switch (D_001DA49C) {
        case 1:
            func_126088();
            break;
        case 2:
            func_126168();
            break;
        case 3:
            func_126270();
            break;
        case 4:
            func_126368();
            break;
        }
        break;
    case 0:
    default:
        if (D_001DA494->c != 0) {
            D_001DA494->mode = 1;
            D_001DA49C = 1;
        }
        break;
    }
}
