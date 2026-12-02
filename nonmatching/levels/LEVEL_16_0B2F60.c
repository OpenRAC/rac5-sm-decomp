/* USA LEVEL_16.REL:0x0B2F60.
 * pinned/gnu-ee-trial, 180/180 linked bytes, exact in the local link.
 * Exact placement adaptation of the accepted Rykan V menu-input routine.
 * Compare the other address-local call and menu object bindings before
 * integration.
 */
/* Adapted from the accepted LEVEL_02_0CA3B8.c menu-input body. */
struct Menu;
struct Selection {
    char pad00[0xD4];
    unsigned int value;
};
extern unsigned int func_0795B8(int id);
extern int func_0A50B0(int index);
extern int func_0ABFA8(void);
extern void func_018B98(int state, int arg);
extern int func_0A86F8(struct Menu *menu, int flags);
extern int func_0A9458(struct Menu *menu);
extern int func_110DE0(unsigned int index, unsigned int value);
extern struct Menu D_002770F0;

void func_0B2F60(void)
{
    unsigned int flags = func_0795B8(0x6B10);
    struct Selection *selection;

    if (flags & 8) {
        func_0A50B0(7);
        func_0A50B0(0);
        func_018B98(4, 0);
    } else if (flags & 0x1000) {
        func_0A50B0(7);
        func_0A50B0(0);
        if (func_0ABFA8() == 0)
            func_018B98(4, 0);
    } else {
        func_0A86F8(&D_002770F0, (int)flags);
    }

    selection = (struct Selection *)func_0A9458(&D_002770F0);
    if (selection != 0 && selection->value != 0)
        func_110DE0(0, selection->value);
}
