/* USA LEVEL_01:136FA8 under pinned / gnu-ee-trial (-quiet -O2 -G0).
 * 1040 of 1100 bytes, 265 differing words from +0x0.
 * Reopen after reconciling the live float query argument with the accepted
 * callers and recovering the indirect hit callback and query result contracts.
 */

/* Visit the targets in an Acidbomb query and dispatch damage and optional effects. */
typedef struct Obj Obj;
typedef struct Voice Voice;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    int kind;
    float strength;
    int element;
    int hit_class;
} DamageInfo;

typedef int (*HitCallback)(Obj *, int, int, Vec3 *, Vec3 *, Obj *, float);

typedef struct {
    char pad_00[4];
    char *model_entries;
    char pad_08[0x18];
    HitCallback hit;
} ObjClass;

typedef struct {
    char pad_00[0xF8];
    int variant;
    char pad_FC[0x59C - 0xFC];
    Obj *own_body;
} Owner;

typedef struct {
    Owner *owner;
    char pad_04[0x44];
    unsigned int tier;
} State;

struct Obj {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[4];
    ObjClass *type;
    unsigned char model;
    unsigned char mode;
    char pad_46[0x58 - 0x46];
    State *state;
};

typedef struct {
    char pad_00[0x14];
    float gain[4];
} Sound;

extern const DamageInfo D_00218D58[];
extern unsigned int D_0021AED0[];
extern float D_00217E88[3];
extern void *D_002070DC;
extern Sound *D_002070D0[];

extern unsigned int func_01C3E8(Obj **out, int capacity, Vec3 *position, int a,
                               int b, int c, int enabled, float range);
extern void func_1D4320(void *effect, float *position, float *up, float a, float b,
                        float c, float d, int color, float e, float f);
extern int func_015D88(char *owner, int slot, char *target, int result);
extern int func_024C98(int slot, int feature, int variant);
extern long long func_074128(char *obj);
extern void func_074340(int target, int attack, int slot, int owner, float scale);
extern int func_1385D8(Obj *target, Obj *obj, unsigned int color);
extern void func_0809D0(Obj *obj, int sound, Voice **handle, int loop, int mode,
                         int no_fade, unsigned char priority, int enabled,
                         float a, float b, float c, float d);
extern int rand(void);
extern float cosf(float angle);
extern float sinf(float angle);

void func_136FA8(void *level, int count, float radius)
{
    Obj *obj = level;
    State *state = obj->state;
    Owner *owner = state->owner;
    Obj *hits[32];
    unsigned int total;
    unsigned int i;

    total = func_01C3E8(hits, 32, &obj->position, 0x129, 0x101, 0x3F, 1, radius);
    for (i = 0; i < total; ++i) {
        Obj *target = hits[i];
        Vec3 delta;
        unsigned int palette;
        const DamageInfo *damage;
        float strength;
        int hit;

        if (target == owner->own_body)
            continue;
        delta.x = target->position.x - obj->position.x;
        delta.y = target->position.y - obj->position.y;
        delta.z = target->position.z - obj->position.z;
        if (target->type->hit == 0)
            continue;
        palette = state->tier >= 3;

        if (obj->mode == 1) {
            float angle = ((float)rand() * 0x1p-31f) * 2.0f * 3.14159274101257324f;
            Vec3 direction;
            float extent;
            float distance;
            float scatter;
            Vec3 effect_position;

            direction.x = cosf(angle);
            direction.z = sinf(angle);
            direction.y = 0.2f;
            extent = *(float *)(target->type->model_entries + target->model * 0x34 + 0x2C);
            extent = 0.5f < extent ? extent : 0.5f;
            distance = extent * 0.5f;
            distance += (extent - distance) * ((float)rand() * 0x1p-31f);
            effect_position.x = target->position.x + direction.x * distance;
            effect_position.y = target->position.y + direction.y * distance;
            effect_position.z = target->position.z + direction.z * distance;
            scatter = ((float)rand() * 0x1p-31f) * 0.15f + 0.05000000447034836f;
            func_1D4320(D_002070DC, &effect_position.x, D_00217E88, 0.01f,
                         scatter, 0.2f, 15.000298500061f, D_0021AED0[palette],
                         5.0000996589660645f, 0.0f);
        }

        damage = &D_00218D58[count];
        strength = damage->strength;
        if (damage->kind == 2)
            strength *= 0.5f;
        hit = target->type->hit(target, damage->element, damage->hit_class,
                                &obj->position, &delta, obj, strength);
        func_015D88((char *)state->owner, 4, (char *)target, hit);
        if (func_024C98(4, 7, owner->variant) != 0 && func_074128((char *)target) != 0 && hit != 0)
            func_074340((int)target, 17, 4, (int)state->owner, 90.00179290771484f);

        if (obj->mode == 1 && func_024C98(4, 8, owner->variant) != 0 &&
            hit == 2 && func_1385D8(target, obj, D_0021AED0[palette]) != 0) {
            Sound *sound = D_002070D0[2];

            if (sound != 0) {
                func_0809D0(obj, (int)sound, 0, 0, 0, 0, 0, 1,
                            sound->gain[0], sound->gain[1], sound->gain[2], sound->gain[3]);
            }
        }
    }
}
