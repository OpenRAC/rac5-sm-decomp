/* LEVEL_09:0x12DC88 -- copy of the FRONTEND source at 0x0225B8, with this module's local names. */
typedef struct {
    int flag;
    unsigned int mode;
    int b;
    int c;
    int d;
    int e;
} Rec;

extern Rec *D_001F0B94;
extern unsigned int D_001F0B9C;
extern unsigned int D_001F0BA0;

extern void func_113828(unsigned int value);
extern void func_12D838(Rec *obj);
extern void func_12D8A8(void);
extern void func_12D988(void);
extern void func_12DA90(void);
extern void func_12DB88(void);

void func_0225B8(void)
{
    switch (D_001F0B94->mode) {
    case 2:
        if (D_001F0BA0 != 0xFFFFFFFFu) {
            func_113828(D_001F0BA0);
            D_001F0BA0 = 0xFFFFFFFFu;
        }
        func_12D838(D_001F0B94);
        break;
    case 1:
        switch (D_001F0B9C) {
        case 1:
            func_12D8A8();
            break;
        case 2:
            func_12D988();
            break;
        case 3:
            func_12DA90();
            break;
        case 4:
            func_12DB88();
            break;
        }
        break;
    case 0:
    default:
        if (D_001F0B94->c != 0) {
            D_001F0B94->mode = 1;
            D_001F0B9C = 1;
        }
        break;
    }
}
