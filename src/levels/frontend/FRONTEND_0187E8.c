/* FRONTEND:0x0187E8, 348 bytes. Memory card menu state selection: runs a check, then picks a menu state from the card status. */
struct S;

extern unsigned int D_00030424;
extern unsigned char D_00030438;

extern int func_0207B0(int unused);
extern unsigned char func_0212B0(unsigned int slot);
extern int func_0205B8(int unused);
extern int func_0208A8(int unused);
extern int func_0210C0(void);
extern int func_0208C8(void);
extern int func_0207D0(int unused);
extern void func_022988(struct S *menu, int state);
extern void func_0229A0(int *menu, int state);
extern void func_0229D0(int *menu);

void func_0187E8(int *menu)
{
    unsigned status;

    if (func_0207B0(0) == 0) {
        func_0229D0(menu);
        return;
    }

    status = func_0212B0(D_00030424);
    if (func_0205B8(1)) {
        func_022988((struct S *)menu, 0x1c);
    } else if (func_0208A8(0) == 0) {
        func_0229A0(menu, 9);
    } else if (func_0210C0() == 0) {
        if (D_00030438)
            func_0229A0(menu, 0x17);
        else
            func_0229A0(menu, 0x0e);
    } else if (func_0208C8()) {
        func_0229A0(menu, 0x0b);
    } else if (func_0207D0(0) == 0) {
        func_0229A0(menu, 7);
    } else {
        switch (status) {
        case 1:
            func_0229A0(menu, 2);
            break;
        case 0:
        case 0xff:
            func_0229A0(menu, 3);
            break;
        default:
            func_0229D0(menu);
            break;
        }
    }
}
