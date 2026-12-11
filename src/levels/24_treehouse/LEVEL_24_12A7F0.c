/* LEVEL_24:0x12A7F0 -- copy of the FRONTEND source at 0x0225B8, with this module's local names. */
typedef struct {
    int flag;
    unsigned int mode;
    int b;
    int c;
    int d;
    int e;
} Rec;

extern Rec *D_001D7D14;
extern unsigned int D_001D7D1C;
extern unsigned int D_001D7D20;

extern void func_1106A0(unsigned int value);
extern void func_12A3A0(Rec *obj);
extern void func_12A410(void);
extern void func_12A4F0(void);
extern void func_12A5F8(void);
extern void func_12A6F0(void);

void func_0225B8(void)
{
    switch (D_001D7D14->mode) {
    case 2:
        if (D_001D7D20 != 0xFFFFFFFFu) {
            func_1106A0(D_001D7D20);
            D_001D7D20 = 0xFFFFFFFFu;
        }
        func_12A3A0(D_001D7D14);
        break;
    case 1:
        switch (D_001D7D1C) {
        case 1:
            func_12A410();
            break;
        case 2:
            func_12A4F0();
            break;
        case 3:
            func_12A5F8();
            break;
        case 4:
            func_12A6F0();
            break;
        }
        break;
    case 0:
    default:
        if (D_001D7D14->c != 0) {
            D_001D7D14->mode = 1;
            D_001D7D1C = 1;
        }
        break;
    }
}
