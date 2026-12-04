/* Retained reconstruction for LEVEL_01.REL [0x1D3ED0, 0x1D40EC).
 *
 * The pinned SN link emitted 524 of 540 bytes. 122 words differ. First difference +0xC.
 *
 * No input GPR/FPR values. The caller ignores the result. Only primary highlight
 * registrations decrement the active counter.
 *
 * Recover the common holder declaration and qualify the three highlight table roles and
 * three relocated data bindings.
 */

typedef struct {
    float remaining;
    unsigned char active;
    unsigned char copied;
} HighlightState;

typedef struct {
    unsigned char pad00[0x24];
    unsigned int type;
} ObjectClass;

typedef struct {
    unsigned char pad00[0x40];
    ObjectClass *class_info;
} Object;

typedef struct {
    unsigned char pad00[0x59c];
    Object *single;
    unsigned char pad5a0[4];
    Object *alternate;
    unsigned char pad5a8[0x10];
    Object *group[6];
} HighlightTargets;

typedef struct {
    unsigned char pad00[0x1c7e];
    signed char single_target;
} PlayerState;

extern HighlightState D_00398BF0;
extern HighlightTargets D_00235140;
extern PlayerState *D_001F3FAC;
extern int func_079BD0(void *);
extern void func_079B40(void *, unsigned int, int, int);
extern void func_079C60(Object *, Object *);

void func_1D3ED0(void)
{
    int mode = 1;
    int applied = 0;
    unsigned int i;


    if (D_00398BF0.active) {
        if (D_00398BF0.remaining > 10.00049973f) {
            mode = 0;
        } else if (!(4.999499798f < D_00398BF0.remaining)) {
            mode = 2;
            if (!(0.0f < D_00398BF0.remaining)) {
                D_00398BF0.remaining = 0.0f;
                D_00398BF0.copied = 0;
                D_00398BF0.active = 0;
                return;
            }
        }
    }

    if (!D_00398BF0.active)
        return;

    if (!D_001F3FAC->single_target) {
        for (i = 0; i < 6; ++i) {
            if (!func_079BD0(D_00235140.group[i])) {
                applied = 1;
                func_079B40(D_00235140.group[i], 0xff4040ff, mode, 0);
            }
        }
    } else if (!func_079BD0(D_00235140.single)) {
        applied = 1;
        func_079B40(D_00235140.single, 0xff4040ff, mode, 0);
    }

    if (D_00235140.alternate &&
        D_00235140.alternate->class_info->type == 0x9707d8e6) {
        if (D_00398BF0.copied) {
            if (!func_079BD0(D_00235140.alternate))
                func_079B40(D_00235140.alternate, 0xff4040ff, mode, 0);
        } else {
            func_079C60(D_00235140.alternate, D_00235140.group[0]);
            D_00398BF0.copied = 1;
        }
    } else {
        D_00398BF0.copied = 0;
    }

    if (applied)
        D_00398BF0.remaining -= 1.0f;
}
