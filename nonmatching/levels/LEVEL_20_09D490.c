/*
 * Isolated SN link reproduces all 180 bytes.
 * Bind the local callees and global record across the 20-module family.
 * Review overlap with LEVEL_02_0CA3B8. LEVEL_20_0A7E90 uses different global
 * data and field and needs separate source identity review.
 */
/* LEVEL_20.REL:0x09D490. The flag handling follows LEVEL_02_0CA3B8.c.
 * This handler uses the lobby's own global record and result field. */
struct Obj;
struct vec;
struct Result {
    char pad00[0xd4];
    unsigned int value;
};

extern unsigned int func_067228(int value);
extern int func_08F6B0(int index);
extern int func_0964D8(void);
extern void func_016950(int state, int arg);
extern int func_092C28(struct Obj *obj, int arg);
extern int func_093988(struct vec *vec);
extern int func_0E3BC8(unsigned int index, unsigned int value);
extern char D_0019A930[];

void func_09D490(void)
{
    unsigned int flags = func_067228(0x6b10);
    struct Result *result;

    if (flags & 8) {
        func_08F6B0(7);
        func_08F6B0(0);
        func_016950(4, 0);
    } else if (flags & 0x1000) {
        func_08F6B0(7);
        func_08F6B0(0);
        if (func_0964D8() == 0)
            func_016950(4, 0);
    } else {
        func_092C28((struct Obj *)D_0019A930, (int)flags);
    }
    result = (struct Result *)func_093988((struct vec *)D_0019A930);
    if (result != 0) {
        flags = result->value;
        if (flags != 0)
            func_0E3BC8(0, flags);
    }
}
