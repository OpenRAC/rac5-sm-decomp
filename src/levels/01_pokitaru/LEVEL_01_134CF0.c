/* LEVEL_01:0x134CF0 -- copy of the FRONTEND source at 0x0225B8, with this module's local names. */
typedef struct {
    int flag;
    unsigned int mode;
    int b;
    int c;
    int d;
    int e;
} Rec;

extern Rec *D_00207094;
extern unsigned int D_0020709C;
extern unsigned int D_002070A0;

extern void func_11A438(unsigned int value);
extern void func_1348A0(Rec *obj);
extern void func_134910(void);
extern void func_1349F0(void);
extern void func_134AF8(void);
extern void func_134BF0(void);

void func_0225B8(void)
{
    switch (D_00207094->mode) {
    case 2:
        if (D_002070A0 != 0xFFFFFFFFu) {
            func_11A438(D_002070A0);
            D_002070A0 = 0xFFFFFFFFu;
        }
        func_1348A0(D_00207094);
        break;
    case 1:
        switch (D_0020709C) {
        case 1:
            func_134910();
            break;
        case 2:
            func_1349F0();
            break;
        case 3:
            func_134AF8();
            break;
        case 4:
            func_134BF0();
            break;
        }
        break;
    case 0:
    default:
        if (D_00207094->c != 0) {
            D_00207094->mode = 1;
            D_0020709C = 1;
        }
        break;
    }
}
