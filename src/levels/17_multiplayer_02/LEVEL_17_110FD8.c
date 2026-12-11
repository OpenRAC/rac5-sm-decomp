/* LEVEL_17:0x110FD8 -- copy of the FRONTEND source at 0x0225B8, with this module's local names. */
typedef struct {
    int flag;
    unsigned int mode;
    int b;
    int c;
    int d;
    int e;
} Rec;

extern Rec *D_001A81A4;
extern unsigned int D_001A81AC;
extern unsigned int D_001A81B0;

extern void func_0FA138(unsigned int value);
extern void func_110B88(Rec *obj);
extern void func_110BF8(void);
extern void func_110CD8(void);
extern void func_110DE0(void);
extern void func_110ED8(void);

void func_0225B8(void)
{
    switch (D_001A81A4->mode) {
    case 2:
        if (D_001A81B0 != 0xFFFFFFFFu) {
            func_0FA138(D_001A81B0);
            D_001A81B0 = 0xFFFFFFFFu;
        }
        func_110B88(D_001A81A4);
        break;
    case 1:
        switch (D_001A81AC) {
        case 1:
            func_110BF8();
            break;
        case 2:
            func_110CD8();
            break;
        case 3:
            func_110DE0();
            break;
        case 4:
            func_110ED8();
            break;
        }
        break;
    case 0:
    default:
        if (D_001A81A4->c != 0) {
            D_001A81A4->mode = 1;
            D_001A81AC = 1;
        }
        break;
    }
}
