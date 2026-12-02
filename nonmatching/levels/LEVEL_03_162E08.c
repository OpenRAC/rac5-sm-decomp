/* USA LEVEL_03.REL:162E08. Allocates and configures the components of an actor effect.
 * Measured with gnu-ee-trial-divpad and gnu-ee-trial.
 * LEVEL_03.REL:162E08: 684/740 linked bytes,
 * 171 differing words, first difference +0x0.
 * Reopen when the following can be tested. Find the initializer that creates
 * the configuration record and compare its aggregate copy and component call
 * live ranges.
 */

typedef struct {
    float x, y, z;
} Vec3;

struct Effect {
    int mode;
    char pad04[4];
    unsigned int color;
    Vec3 position;
    float size;
    union {
        unsigned int color;
        float sinAngle;
    } variation;
    float cosAngle;
    char pad24[8];
    float width;
};

struct EffectSlots {
    struct Effect *head;
    struct Effect *parts[5];
};

struct InitState {
    char pad00[4];
    int word04;
};

struct Obj {
    char pad00[0x20];
    Vec3 forward;
    char pad2c[4];
    Vec3 position;
    char pad3c[0x18];
    struct InitState *init;
    struct EffectSlots *effects;
    char pad5c[0x14];
    float time;
};

extern unsigned int D_002B2C40[];
extern void *func_0937F8(int type, int pool, unsigned int material, int kind);
extern void *func_0935B8(int type, int pool, unsigned int material, int kind);
extern void func_1630F0(struct Obj *o);
extern void func_163658(struct Obj *o);
extern void *memset(void *dest, int value, unsigned int size);
extern int rand(void);
extern float cosf(float angle);
extern float sqrtf(float x);

int func_162E08(struct Obj *o)
{
    struct EffectSlots *effects = o->effects;
    struct InitState *init = o->init;
    struct Effect *record;
    Vec3 pos, step;
    unsigned int i;

    record = func_0937F8(3, 1, (unsigned short)D_002B2C40[7], 1);
    effects->head = record;
    if (!record)
        return 0;
    record->width = 0.05f;
    record->color = 0xffffffff;
    record->variation.color = 0xffffffff;
    record->size = 0.05f;
    record->mode = 0;
    func_163658(o);
    o->time = 0.0f;
    init->word04 = 0;
    pos.x = o->position.x + o->forward.x * -0.375f;
    pos.y = o->position.y + o->forward.y * -0.375f;
    pos.z = o->position.z + o->forward.z * -0.375f;
    step.x = o->forward.x * 0.15f;
    step.y = o->forward.y * 0.15f;
    step.z = o->forward.z * 0.15f;
    memset(effects->parts, 0, sizeof(effects->parts));
    for (i = 0; i < 5; i++) {
        float angle, cosine, sine;

        record = func_0935B8(0, 1, (unsigned short)D_002B2C40[14], 1);
        effects->parts[i] = record;
        if (!record) {
            func_1630F0(o);
            return 0;
        }
        record->mode = 0;
        record->size = 0.6f;
        record->color = 0x550000ff;
        angle = (float)rand() * 4.656612873077393e-10f * 6.2831855f - 3.1415927f;
        cosine = cosf(angle);
        sine = sqrtf(1.0f - cosine * cosine);
        if (angle < 0.0f)
            sine = -sine;
        record->variation.sinAngle = sine;
        record->cosAngle = cosine;
        record->position.x = pos.x;
        record->position.y = pos.y;
        record->position.z = pos.z;
        pos.x += step.x;
        pos.y += step.y;
        pos.z += step.z;
    }
    return 1;
}
