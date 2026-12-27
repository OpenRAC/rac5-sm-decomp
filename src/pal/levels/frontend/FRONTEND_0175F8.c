/* RAC5 role
 * Symbol: func_0175F8
 * Name: NavigateSaveSlots
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Check the card before accepting input. Wrap the cursor through four slots and
 *   route button presses to the selected page or the exit path.
 * Evidence: Up and down change D_00030424 and play cue 8. On page 4 the checks select
 *   missing data (0x1AAA) or corrupt data (0x1AAD) for state 6.
 * Scope: SCES_550.19, FRONTEND.REL + 0x018770
 */
extern int D_00030424;
extern unsigned char D_00030438;
extern int D_00030494;
extern char *D_000304A4;
extern int D_000304A8;
extern int D_000304AC;
extern int D_00030458[];

extern int func_0205B8(int mode);
extern int func_0207B0(int unused);
extern int func_0208A8(int unused);
extern int func_0207D0(int mode);
extern int func_0208C8(void);
struct S;
extern void func_022988(struct S *menu, int page);
extern void func_0229A0(int *menu, int page);
extern char *func_01F778(int id);
extern unsigned int func_0056E8(int port);
extern int func_0145C8(int index);
extern void func_012100(int *state);

void func_0175F8(int *menu)
{
    unsigned int buttons;

    if (func_0205B8(1)) {
        func_022988((struct S *)menu, 0x1C);
        return;
    }
    if (!func_0207B0(0)) {
        func_0229A0(menu, 0x1A);
        return;
    }

    if (!func_0208A8(0)) {
        int page = D_000304AC;
        D_00030424 = 0;
        if (page == 4) {
            D_000304A4 = func_01F778(0x1AAA);
            D_000304A8 = 0x1E;
            func_0229A0(menu, 6);
        } else if (D_00030438) {
            func_0229A0(menu, page);
        } else {
            func_022988((struct S *)menu, page);
        }
        return;
    }
    if (!func_0207D0(0)) {
        int page = D_000304AC;
        D_00030424 = 0;
        if (page == 4) {
            D_000304A4 = func_01F778(0x1AAA);
            D_000304A8 = 0x1E;
            func_0229A0(menu, 6);
        } else if (D_00030438) {
            func_0229A0(menu, page);
        } else {
            func_022988((struct S *)menu, page);
        }
        return;
    }
    if (func_0208C8()) {
        int page = D_000304AC;
        D_00030424 = 0;
        if (page == 4) {
            D_000304A4 = func_01F778(0x1AAD);
            D_000304A8 = 0x1E;
            func_0229A0(menu, 6);
        } else if (D_00030438) {
            func_0229A0(menu, page);
        } else {
            func_022988((struct S *)menu, page);
        }
        return;
    }

    buttons = func_0056E8(1);
    if (buttons & 8) {
        if (D_00030438) {
            D_00030494 = 0x1D;
            func_0229A0(menu, 0x13);
        } else {
            func_0229A0(menu, 0x1F);
        }
    } else if (buttons & 0x1000) {
        if (D_00030438) {
            D_00030494 = 0x1D;
            func_0229A0(menu, 0x13);
        } else {
            func_0229A0(menu, 0x1E);
        }
    } else if (buttons & 0x10) {
        func_0145C8(8);
        if (--D_00030424 < 0)
            D_00030424 = 3;
        func_012100(D_00030458);
    } else if (buttons & 0x40) {
        func_0145C8(8);
        {
            int three = 3;
        if (++D_00030424 > three)
            D_00030424 = 0;
        }
        func_012100(D_00030458);
    } else if (buttons & 0x4000) {
        if (D_00030438)
            func_0229A0(menu, D_000304AC);
        else
            func_022988((struct S *)menu, D_000304AC);
    }
}
