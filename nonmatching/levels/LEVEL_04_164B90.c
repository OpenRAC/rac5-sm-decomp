/* USA LEVEL_04.REL:0x164B90, 204 bytes. Enter state 4 once the timer
 * expires. Preserve the original ordered floating-point comparison.
 * gnu-ee-trial / gnu-ee-trial, -quiet -O2 -G0: 212 bytes, 34 differing
 * words at the reference pose, first at +0x40. Reopen with a measured
 * child-flag clear sequence and verified placement-local bindings.
 */
typedef struct {
    char pad00[0x64];
    unsigned int flags;
} Child;

typedef struct {
    Child *child;
    char pad04[0xF0];
    unsigned int duration;
} Rec;

typedef struct {
    char pad00[0x45];
    unsigned char state;
    char pad46[0x12];
    Rec *rec;
    char pad5C[0x14];
    float timer;
} Obj;

extern unsigned int func_204438(float input);
extern void func_1DCDF0(char *object, int a, int b, char *table, float scale);
extern void func_164D20(Obj *object, unsigned char from, unsigned char to);
extern char D_002442D0[];

int func_164B90(Obj *object, int a1, int a2, int param, int a4, int mode,
                float scale)
{
    Rec *rec = object->rec;

    if (!(0.0f < object->timer)) {
        Child *child = rec->child;

        if (child != 0) {
            child->flags &= ~0x1000u;
        }
        rec->duration = func_204438(scale * 30.0f);
        func_1DCDF0((char *)object, mode, param, D_002442D0, scale);
        func_164D20(object, object->state, 4);
        object->timer = 30.0f;
    }
    return 0;
}
