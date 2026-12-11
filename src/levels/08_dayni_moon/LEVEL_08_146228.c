/* LEVEL_08:0x146228 -- copy of the FRONTEND source at 0x0225B8, with this module's local names. */
typedef struct {
    int flag;
    unsigned int mode;
    int b;
    int c;
    int d;
    int e;
} Rec;

extern Rec *D_0024FF54;
extern unsigned int D_0024FF5C;
extern unsigned int D_0024FF60;

extern void func_12ABD8(unsigned int value);
extern void func_145DD8(Rec *obj);
extern void func_145E48(void);
extern void func_145F28(void);
extern void func_146030(void);
extern void func_146128(void);

void func_0225B8(void)
{
    switch (D_0024FF54->mode) {
    case 2:
        if (D_0024FF60 != 0xFFFFFFFFu) {
            func_12ABD8(D_0024FF60);
            D_0024FF60 = 0xFFFFFFFFu;
        }
        func_145DD8(D_0024FF54);
        break;
    case 1:
        switch (D_0024FF5C) {
        case 1:
            func_145E48();
            break;
        case 2:
            func_145F28();
            break;
        case 3:
            func_146030();
            break;
        case 4:
            func_146128();
            break;
        }
        break;
    case 0:
    default:
        if (D_0024FF54->c != 0) {
            D_0024FF54->mode = 1;
            D_0024FF5C = 1;
        }
        break;
    }
}
