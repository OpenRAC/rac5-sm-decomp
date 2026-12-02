/* USA LEVEL_17.REL:0x0B24A0, 180-byte menu update.
 * Adapted from the accepted LEVEL_02:0x0CA3B8 control.
 * Pinned GNU EE links all 180 bytes. It forwards the live flags and
 * the selected record's word at +0xd4.
 * Reopen for placement-local bindings of the menu and selection helpers.
 */
struct Obj;
struct vec;
struct MenuRecord {
    char pad00[0xd4];
    unsigned int selection;
};

extern unsigned int func_07A030(int id);
extern int func_0A4590(int index);
extern int func_0AB4E8(void);
extern void func_018518(int state, int arg);
extern int func_0A7C38(struct Obj *, int);
extern int func_0A8998(struct vec *);
extern int func_110358(unsigned int index, unsigned int value);
extern char D_002683F0[];

void func_0B24A0(void)
{
    unsigned int flags = func_07A030(0x6b10);
    struct MenuRecord *record;

    if (flags & 8) {
        func_0A4590(7);
        func_0A4590(0);
        func_018518(4, 0);
    } else if (flags & 0x1000) {
        func_0A4590(7);
        func_0A4590(0);
        if (func_0AB4E8() == 0)
            func_018518(4, 0);
    } else {
        func_0A7C38((struct Obj *)D_002683F0, flags);
    }

    record = (struct MenuRecord *)func_0A8998((struct vec *)D_002683F0);
    if (record) {
        flags = record->selection;
        if (flags)
            func_110358(0, flags);
    }
}
