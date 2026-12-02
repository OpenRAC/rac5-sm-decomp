/* USA LEVEL_01.REL:1DB9F8. Retained C reconstruction.
 * gnu-ee-trial-divpad, gnu-ee-trial, -quiet -O2 -G0.
 * 1104 of 1116 bytes, 260 differing words. First byte at +0x4.
 * Reopen when the temporary effect matrix binds to the same field layout across
 * the placement family and its allocator/import declarations are reconciled.
 */

typedef struct { float x, y, z, w; } Vec;
typedef struct Object Object;

typedef struct {
    char pad_00[0xf8];
    int player;
} PlayerState;

typedef struct {
    char pad_00[0x3c];
    int level;
} Gadget;

typedef struct {
    PlayerState *player;
    Object *owner;
    float scale;
    float angle;
    Vec forward;
    Vec kick;
    int handles[3];
    int gadget_level;
    unsigned char step, pending, upgrade, mode;
} EffectState;

struct Object {
    Vec axis[3];
    char pad_30[0x28];
    void *data;
    char pad_5c[8];
    unsigned int flags;
    char pad_68[8];
    float age;
};

extern int func_024628(int slot, int player);
extern int func_024C98(int slot, int attribute, int player);
extern long long func_074128(char *object);
extern void func_074188(Object *object, int first, int second, int third, float damage, float impulse);
extern int rand(void);
extern float sqrtf(float value);
extern float cosf(float angle);

static __inline__ void scale_axis(Vec *axis, float scale)
{
    float squared = axis->x * axis->x + axis->y * axis->y + axis->z * axis->z;

    if (!(squared < 2.3841858e-7f)) {
        float factor = scale / sqrtf(squared);
        axis->x *= factor;
        axis->y *= factor;
        axis->z *= factor;
    }
}

Object *func_1DB9F8(Object *owner, Object *effect, float angle)
{
    PlayerState *player;
    EffectState *state;
    const Gadget *gadget;
    float direction, cosine, sine, radius;
    unsigned int i;

    if (effect == 0)
        return 0;

    player = *(PlayerState **)owner->data;
    gadget = (const Gadget *)func_024628(12, player->player);
    state = effect->data;
    state->forward.x = effect->axis[2].x;
    state->forward.y = effect->axis[2].y;
    state->forward.z = effect->axis[2].z;
    state->gadget_level = gadget->level;
    state->forward.w = 1.5000001f;
    state->owner = owner;
    state->angle = angle;
    state->scale = 0.3f;
    state->player = player;
    state->pending = 0;
    state->upgrade = (unsigned char)func_024C98(12, 31, player->player);
    state->mode = 0;
    state->step = 0;
    for (i = 0; i < 3; ++i)
        state->handles[i] = 0;

    if (state->gadget_level != 0 && func_074128((char *)effect) != 0)
        func_074188(effect, 0, 0, 0, 0.0f, 0.0f);

    state->kick.w = (float)rand() * 0x1p-31f * 0.19999999f + 0.5f;
    state->kick.z = (float)rand() * 0x1p-30f - 1.0f;
    direction = (float)rand() * 2.9258362e-9f - 3.1415927f;
    cosine = cosf(direction);
    sine = sqrtf(1.0f - cosine * cosine);
    if (direction < 0.0f)
        sine = -sine;
    radius = sqrtf(1.0f - state->kick.z * state->kick.z);
    state->kick.x = cosine * radius;
    state->kick.y = sine * radius;

    effect->age = 0.0f;
    effect->flags |= 0x800u;
    scale_axis(&effect->axis[2], state->scale);
    scale_axis(&effect->axis[1], state->scale);
    scale_axis(&effect->axis[0], state->scale);
    return effect;
}
