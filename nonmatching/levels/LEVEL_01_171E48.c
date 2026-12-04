/* SPDX-License-Identifier: GPL-3.0-or-later */
/* USA LEVEL_01.REL 0x171E48. First measured difference at +0x8 in LEVEL_01. Reopen when the effect payload and the mixed integer and floating-point call to func_03BC00 have a reviewed shared contract. */
typedef struct {
    void *primary;
    void *secondary;
    float secondary_scale;
} Link;

typedef struct {
    float position[3];
    float parameters[9];
} Effect;

typedef struct {
    char pad00[0x30];
    float pos[3];
    char pad3C[9];
    unsigned char variant;
    unsigned char ready;
    char pad47[0x0D];
    Link *link;
} Obj;

extern char D_00235140[];
extern Effect D_00220FC0;
extern float D_002078A0;
extern int D_00395E60[1];
extern int D_0021A7F0;
extern unsigned char D_00219E00[];

extern int func_084708(void *object, void *context);
extern void func_172200(Obj *object);
extern void func_1720F8(Obj *object);
extern float floorf(float value);
extern void func_0EBAE8(int handle, Effect *effect, int count, float scale, float radius);
extern int func_028290(void);
extern void func_03BC00(int type, int count, float *position, int mode, Obj *owner, float scale);

void func_171E48(Obj *object)
{
    Link *link = object->link;
    void *context = D_00235140 + 0x30;

    if (func_084708(link->primary, context) != 0) {
        if (!object->ready)
            func_172200(object);
        if (object->variant == 0) {
            Effect effect = D_00220FC0;
            float previous = D_002078A0;
            float total = previous + 0.6666667f;
            int handle = D_00395E60[0];
            float count;

            effect.position[0] = object->pos[0];
            effect.position[1] = object->pos[1] + 0.5f;
            effect.position[2] = object->pos[2];
            count = floorf(total);
            if (0.0f < count) {
                func_0EBAE8(handle, &effect, (int)count, (1.0f - previous) * 1.5f, 1.5f);
                D_002078A0 = total - count;
            } else {
                D_002078A0 = total;
            }
        }
    } else if (object->ready == 1) {
        func_1720F8(object);
        return;
    }

    if (link->secondary != 0 && func_084708(link->secondary, context) != 0) {
        if (D_0021A7F0 == 4) {
            int index = func_028290();

            func_03BC00(0, 1, object->pos, 0, object, *(float *)(D_00219E00 + 0xE4 + index * 0x10));
        } else {
            func_03BC00(0, 1, object->pos, 0, object, link->secondary_scale);
        }
    }
}
