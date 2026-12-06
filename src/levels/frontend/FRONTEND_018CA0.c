/* FRONTEND:0x018CA0, 368 bytes. Memory card menu prompt choice: picks a save-prompt label from the key slot and the four save slots, then shows the menu entry. */
struct S;

extern unsigned int D_00030424;
extern char *D_000304A4;
extern int D_000304A8;

extern int func_0207B0(int unused);
extern unsigned char func_0212B0(unsigned int slot);
extern int func_0205B8(int unused);
extern int func_0208A8(int unused);
extern int func_0208C8(void);
extern char *func_01F778(int key);
extern void func_022988(struct S *menu, int state);
extern void func_0229A0(int *menu, int state);
extern void func_0229D0(int *menu);

void func_018CA0(int *menu)
{
    unsigned status;

    if (func_0207B0(0) == 0) {
        func_0229D0(menu);
        return;
    }

    status = func_0212B0(D_00030424);
    if (func_0205B8(1)) {
        func_022988((struct S *)menu, 0x1c);
        return;
    }

    if (func_0208A8(0) == 0) {
        char *label = func_01F778(0xa65);
        D_000304A4 = label;
        D_000304A8 = 30;
        func_0229A0(menu, 6);
        return;
    }
    if (func_0208C8() != 0) {
        char *label = func_01F778(0xa68);
        D_000304A4 = label;
        D_000304A8 = 30;
        func_0229A0(menu, 6);
        return;
    }

    switch (status) {
    case 1:
        func_0229A0(menu, 5);
        break;
    case 0:
    case 0xff: {
        unsigned int slot;
        int has_save = 0;

        D_000304A4 = func_01F778(0xa69);
        for (slot = 0; slot < 4; ++slot) {
            if (func_0212B0(slot) == 1)
                has_save = 1;
        }
        D_000304A8 = has_save ? 29 : 30;
        func_0229A0(menu, 6);
        break;
    }
    default:
        func_0229D0(menu);
        break;
    }
}
