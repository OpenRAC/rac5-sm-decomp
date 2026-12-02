/* USA LEVEL_01.REL:0x0BE8C8, 448 bytes. Updates the preview angle and dispatches confirm, cancel, or selection input before a common update.
 * Pinned GCC -O2 -G0 with GNU EE as and SN ld: 428 linked bytes,
 * 89 differing words by position, first differing byte +0x40.
 * Reopen when the next source hypothesis can be tested. Recover the direction-specific wrap paths and their common store, retaining both ordered floating arithmetic expressions and button priorities.
 */

struct Menu;
struct Selection {
    char unknown[0xd0];
    void *context;
    int unknown_d4;
    void *model;
};

extern struct Menu D_00328CD0;
extern float D_001FDB58;
extern void *D_00235710;
extern struct Selection *func_0BA408(struct Menu *);
extern unsigned int func_088020(int mask);
extern unsigned int func_087FC8(int mask);
extern int func_0B6020(int index);
extern void func_01A828(int state, int argument);
extern int func_0BCA80(int screen);
extern int func_0B96A8(struct Menu *, int buttons);
extern void func_0BE850(void *context);
extern void func_0BD590(void);

void func_0BE8C8(void)
{
    struct Selection *selected = func_0BA408(&D_00328CD0);
    unsigned int buttons = func_088020(0x6b10);
    unsigned int held = func_087FC8(0x6b10);

    if (held & 0x200)
        D_001FDB58 += 0.10000001f;
    else if (held & 0x100)
        D_001FDB58 -= 0.10000001f;
    if (held & 0x300) {
        if (D_001FDB58 < -3.1415927f)
            D_001FDB58 = 3.1415927f - (-3.1415927f - D_001FDB58);
        else if (D_001FDB58 > 3.1415927f)
            D_001FDB58 = (D_001FDB58 - 3.1415927f) + -3.1415927f;
    }

    if (buttons & 8) {
        func_0B6020(0);
        func_0B6020(7);
        func_01A828(4, 0);
    } else if (buttons & 0x1000) {
        func_0B6020(0);
        func_0B6020(7);
        func_0BCA80(3);
    } else if (buttons & 0x4000) {
        if (selected && selected->context) {
            func_0BE850(selected->context);
            if (selected->model)
                D_00235710 = selected->model;
        }
    } else {
        func_0B96A8(&D_00328CD0, buttons);
    }
    func_0BD590();
}
