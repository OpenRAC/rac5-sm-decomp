/* LEVEL_06:0x12B3C0 -- copy of the FRONTEND source at 0x0225B8, with this module's local names. */
typedef struct {
    int flag;
    unsigned int mode;
    int b;
    int c;
    int d;
    int e;
} Rec;

extern Rec *D_001F5C94;
extern unsigned int D_001F5C9C;
extern unsigned int D_001F5CA0;

extern void func_110A08(unsigned int value);
extern void func_12AF70(Rec *obj);
extern void func_12AFE0(void);
extern void func_12B0C0(void);
extern void func_12B1C8(void);
extern void func_12B2C0(void);

void func_0225B8(void)
{
    switch (D_001F5C94->mode) {
    case 2:
        if (D_001F5CA0 != 0xFFFFFFFFu) {
            func_110A08(D_001F5CA0);
            D_001F5CA0 = 0xFFFFFFFFu;
        }
        func_12AF70(D_001F5C94);
        break;
    case 1:
        switch (D_001F5C9C) {
        case 1:
            func_12AFE0();
            break;
        case 2:
            func_12B0C0();
            break;
        case 3:
            func_12B1C8();
            break;
        case 4:
            func_12B2C0();
            break;
        }
        break;
    case 0:
    default:
        if (D_001F5C94->c != 0) {
            D_001F5C94->mode = 1;
            D_001F5C9C = 1;
        }
        break;
    }
}
