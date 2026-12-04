/* USA LEVEL_18.REL:0x0B1F38.
 * Locally exact 180-byte body, pinned/gnu-ee-trial -O2 -G0.
 * Forwards the flag word and selected record field. Keep this binding
 * provisional while reviewing the accepted LEVEL_02:0x0CA3B8 source role.
 */
/* Placement adaptation of src/levels/02_rykan_v/LEVEL_02_0CA3B8.c. */
struct Obj;
struct vec;

extern unsigned int func_078F38(int id);
extern int func_0A40A8(int index);
extern int func_0AAF80(void);
extern void func_0181E0(int state, int arg);
extern int func_0A76D0(struct Obj *obj, int arg);
extern int func_0A8430(struct vec *v);
extern int func_10FA90(unsigned int index, unsigned int value);
extern char D_00277470[];

void func_0B1F38(void)
{
    unsigned int flags = func_078F38(0x6b10);
    char *obj;

    if (flags & 8) {
        func_0A40A8(7);
        func_0A40A8(0);
        func_0181E0(4, 0);
    } else if (flags & 0x1000) {
        func_0A40A8(7);
        func_0A40A8(0);
        if (func_0AAF80() == 0)
            func_0181E0(4, 0);
    } else {
        func_0A76D0((struct Obj *)D_00277470, (int)flags);
    }

    obj = (char *)func_0A8430((struct vec *)D_00277470);
    if (obj != 0) {
        flags = *(unsigned int *)(obj + 0xd4);
        if (flags != 0)
            func_10FA90(0, flags);
    }
}
