/*
 * USA LEVEL_04.REL:0x176BD0 and LEVEL_08.REL:0x1823C0, 192 bytes each.
 * Pinned compiler and GNU EE assembler, -O2 -G0. Both placements are
 * byte-exact in isolated links with reviewed retail addresses. The current
 * public resolver still needs accepted controls for the first two calls
 * and the duration load in LEVEL_08. Reopen when those controls are available.
 */
typedef struct Mob176F08 Mob176F08;
typedef struct State58 State58;
typedef struct AnimPoseObject AnimPoseObject;

extern int func_034278(Mob176F08 *object, void *context);
extern int func_033D10(Mob176F08 *object);
extern void func_176918(Mob176F08 *object, int mode);
extern void func_080188(AnimPoseObject *object, unsigned int index,
                        float duration, int a, int b, float blend);
extern void func_033E88(char *object, int mode);
extern const float D_00244298;

void func_176BD0(Mob176F08 *object, void *context)
{
    unsigned char *state = (unsigned char *)*(State58 **)((char *)object + 0x58);
    int status;

    if (state[0x164]) {
        if (!func_034278(object, context)) {
            func_176918(object, 0);
        }
    } else {
        status = func_033D10(object);
        if (status == 0) {
            func_176918(object, 0);
        } else if (status == 1) {
            state[0x10C] = 2;
            func_080188((AnimPoseObject *)object, 2, D_00244298, 0, 1, 0.0f);
            func_033E88((char *)object, 1);
            state[0x164] = status;
        }
    }
}
