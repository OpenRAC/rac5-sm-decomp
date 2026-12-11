/* LEVEL_05:0x130668 -- copy of the FRONTEND source at 0x0225B8, with this module's local names. */
typedef struct {
    int flag;
    unsigned int mode;
    int b;
    int c;
    int d;
    int e;
} Rec;

extern Rec *D_001F6114;
extern unsigned int D_001F611C;
extern unsigned int D_001F6120;

extern void func_116458(unsigned int value);
extern void func_130218(Rec *obj);
extern void func_130288(void);
extern void func_130368(void);
extern void func_130470(void);
extern void func_130568(void);

void func_0225B8(void)
{
    switch (D_001F6114->mode) {
    case 2:
        if (D_001F6120 != 0xFFFFFFFFu) {
            func_116458(D_001F6120);
            D_001F6120 = 0xFFFFFFFFu;
        }
        func_130218(D_001F6114);
        break;
    case 1:
        switch (D_001F611C) {
        case 1:
            func_130288();
            break;
        case 2:
            func_130368();
            break;
        case 3:
            func_130470();
            break;
        case 4:
            func_130568();
            break;
        }
        break;
    case 0:
    default:
        if (D_001F6114->c != 0) {
            D_001F6114->mode = 1;
            D_001F611C = 1;
        }
        break;
    }
}
