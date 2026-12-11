/* LEVEL_07:0x137CF0 -- copy of the FRONTEND source at 0x0225B8, with this module's local names. */
typedef struct {
    int flag;
    unsigned int mode;
    int b;
    int c;
    int d;
    int e;
} Rec;

extern Rec *D_0021B394;
extern unsigned int D_0021B39C;
extern unsigned int D_0021B3A0;

extern void func_11D488(unsigned int value);
extern void func_1378A0(Rec *obj);
extern void func_137910(void);
extern void func_1379F0(void);
extern void func_137AF8(void);
extern void func_137BF0(void);

void func_0225B8(void)
{
    switch (D_0021B394->mode) {
    case 2:
        if (D_0021B3A0 != 0xFFFFFFFFu) {
            func_11D488(D_0021B3A0);
            D_0021B3A0 = 0xFFFFFFFFu;
        }
        func_1378A0(D_0021B394);
        break;
    case 1:
        switch (D_0021B39C) {
        case 1:
            func_137910();
            break;
        case 2:
            func_1379F0();
            break;
        case 3:
            func_137AF8();
            break;
        case 4:
            func_137BF0();
            break;
        }
        break;
    case 0:
    default:
        if (D_0021B394->c != 0) {
            D_0021B394->mode = 1;
            D_0021B39C = 1;
        }
        break;
    }
}
