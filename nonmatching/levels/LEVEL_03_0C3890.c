/*
 * USA LEVEL_03.REL 0x0C3890. pinned GCC, GNU EE assembler, SN linker, -quiet -O2
 * -G0.
 * 180 bytes exact at the reserved placement.
 * Adapts accepted LEVEL_02_0CA3B8.c to the LEVEL_03 helpers and D_00344030. The
 * object field at +0xD4 distinguishes this shape from the nearby +0xDC variant.
 * Supply strict per-placement bindings for the original helpers and global and
 * review overlap with accepted sources.
 */

struct Obj;
struct vec;

extern unsigned int func_087E78(int id);
extern int func_0B5E08(int index);
extern int func_0BC908(void);
extern void func_01A590(int state, int arg);
extern int func_0B9490(struct Obj *o, int arg);
extern int func_0BA1F0(struct vec *v);
extern int func_132438(unsigned int index, unsigned int value);
extern char D_00344030[];

void func_0C3890(void)
{
    unsigned int flags = func_087E78(0x6b10);
    char *record;

    if (flags & 8) {
        func_0B5E08(7);
        func_0B5E08(0);
        func_01A590(4, 0);
    } else if (flags & 0x1000) {
        func_0B5E08(7);
        func_0B5E08(0);
        if (func_0BC908() == 0)
            func_01A590(4, 0);
    } else {
        func_0B9490((struct Obj *)D_00344030, (int)flags);
    }
    record = (char *)func_0BA1F0((struct vec *)D_00344030);
    if (record != 0) {
        flags = *(unsigned int *)(record + 0xd4);
        if (flags != 0)
            func_132438(0, flags);
    }
}
