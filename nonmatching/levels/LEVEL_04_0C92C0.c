/* LEVEL_04.REL 0x0C92C0. Isolated pinned link reproduces 180 bytes.
 * Reproduces the 180-byte Metalis placement of the accepted Rykan V source.
 * Review the local menu and sound helper bindings and reconcile the indexed
 * lookup's word-sized pointer return and menu record declaration.
 */
/* Placement comparison using the accepted LEVEL_02_0CA3B8 control. */
struct Obj;
struct vec;

extern unsigned int func_08B2B8(int id);
extern int func_0BB828(int value);
extern int func_0C2338(void);
extern void func_01A4A8(int a, int b);
extern int func_0BEE88(struct Obj *p, int arg);
extern int func_0BFBE8(struct vec *p);
extern int func_1404F0(unsigned int index, unsigned int value);
extern char D_003439B0[];

void func_0C92C0(void)
{
    unsigned int flags = func_08B2B8(0x6b10);
    char *obj;

    if (flags & 8) {
        func_0BB828(7);
        func_0BB828(0);
        func_01A4A8(4, 0);
    } else if (flags & 0x1000) {
        func_0BB828(7);
        func_0BB828(0);
        if (func_0C2338() == 0)
            func_01A4A8(4, 0);
    } else {
        func_0BEE88((struct Obj *)D_003439B0, (int)flags);
    }

    obj = (char *)func_0BFBE8((struct vec *)D_003439B0);
    if (obj != 0) {
        unsigned int field = *(unsigned int *)(obj + 0xd4);
        if (field != 0)
            func_1404F0(0, field);
    }
}
