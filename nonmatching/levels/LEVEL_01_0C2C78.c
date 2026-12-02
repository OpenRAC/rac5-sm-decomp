/*
 * USA LEVEL_01.REL, func_0C2C78.
 * 516 retail bytes, 496 linked bytes, first difference at +0x14.
 * Reopen when the menu state joins and the selected-level field type are confirmed.
 */

struct Entry {
    char pad[0xd0];
    int level;
};

extern unsigned char D_001FF000;
extern char D_00329080[];
extern char D_001FCA30[];
extern int D_001FEFF8;
extern int D_0021A7F0;
extern int D_001F3FCC;
extern int D_001FEF68;
extern int D_001FEF6C;
extern int D_001FEF70;
extern int D_001FEF84;

extern void func_0C2398(void);
extern struct Entry *func_0BA408(void *);
extern unsigned int func_088020(int);
extern int func_0B6020(int);
extern int func_028960(void);
extern int func_0BCB20(void);
extern unsigned char func_027680(unsigned int);
extern void func_0289D0(unsigned int);
extern int func_028988(void);
extern int func_01A8A8(int, int);
extern void func_01A828(int, int);
extern int func_0B96A8(void *, unsigned int);
extern void func_0B2A20(void *);

void func_0C2C78(void)
{
    struct Entry *selected;
    unsigned int buttons;
    int index;
    int level;

    if (D_001FF000)
        return;

    func_0C2398();
    selected = func_0BA408(D_00329080);
    buttons = func_088020(1);

    if (buttons & 8) {
        if (D_001FEFF8 < 10)
            goto draw;
        func_0B6020(0);
    } else if (buttons & 0x1000) {
        if (D_001FEFF8 < 10)
            goto draw;
        func_0B6020(0);
        goto confirm;
    } else if (buttons & 0x4000) {
        if (selected == 0)
            goto draw;
        func_0B6020(1);
        level = selected->level;
        if (level == D_0021A7F0)
            goto confirm;
        if (level == 6) {
            if (D_0021A7F0 == 23)
                goto confirm;
            if (func_027680(23))
                func_0289D0(23);
            else
                func_0289D0(selected->level);
        } else {
            func_0289D0(level);
        }
        if (func_028988() == 0) {
            func_01A8A8(D_001F3FCC, 1);
            goto draw;
        }
        goto switch_state;
    } else {
        func_0B96A8(D_00329080, buttons);
        goto draw;
    }

    goto cancel;

confirm:
    func_0B6020(7);
    if (func_0BCB20() != 0)
        goto draw;
cancel:
    func_028960();
switch_state:
    func_01A828(4, 0);

draw:
    func_0B2A20(D_001FCA30);
    if (selected != 0 && selected->level != 0) {
        level = selected->level - 1;
        D_001FEF84 = level;
        index = D_001FEF6C;
        if (D_001FEF68 != level) {
            if (index == 1)
                D_001FEF68 = level;
            else
                D_001FEF6C = index - 1;
        } else if (index < D_001FEF70) {
            D_001FEF6C = index + 1;
        }
    }
}
