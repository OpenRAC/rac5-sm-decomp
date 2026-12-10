/* LEVEL_18:0x110710 -- copy of the FRONTEND source at 0x0225B8, with this module's local names. */
typedef struct {
    int flag;
    unsigned int mode;
    int b;
    int c;
    int d;
    int e;
} Rec;

extern Rec *D_001B6024;
extern unsigned int D_001B602C;
extern unsigned int D_001B6030;

extern void func_0F9360(unsigned int value);
extern void func_1102C0(Rec *obj);
extern void func_110330(void);
extern void func_110410(void);
extern void func_110518(void);
extern void func_110610(void);

void func_0225B8(void)
{
    switch (D_001B6024->mode) {
    case 2:
        if (D_001B6030 != 0xFFFFFFFFu) {
            func_0F9360(D_001B6030);
            D_001B6030 = 0xFFFFFFFFu;
        }
        func_1102C0(D_001B6024);
        break;
    case 1:
        switch (D_001B602C) {
        case 1:
            func_110330();
            break;
        case 2:
            func_110410();
            break;
        case 3:
            func_110518();
            break;
        case 4:
            func_110610();
            break;
        }
        break;
    case 0:
    default:
        if (D_001B6024->c != 0) {
            D_001B6024->mode = 1;
            D_001B602C = 1;
        }
        break;
    }
}
