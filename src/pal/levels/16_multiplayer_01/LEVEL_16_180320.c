/* RAC5 role
 * Symbol: func_180320
 * Name: HandleSwingContact
 * Kind: descriptive
 * Subsystem: Weapons / Melee swing
 * Confidence: high
 * Behavior: Handles a contact of a swung weapon with one object. It calls
 *   the object's hit handler with a base damage of 10, 16 for one player
 *   action or 0 for swing kind 13, the contact point and the flat direction
 *   away from the wielder. The object is added to the hit list of the swing.
 *   Swing kind 5 also hits with preset 0xF6 at the center of the object, hits
 *   everything within 2 units, and starts an effect and a sound; kinds 1, 13
 *   and 6 start their own follow-up. It returns the result of the first hit.
 * Evidence: The hit handler is the function at 0x20 of the object class;
 *   D_001CDC28 holds 16-byte damage presets and D_001E0630 scales them.
 *   func_10E3A0 hits the objects around a point and func_073518 plays a sound.
 *   func_1259C0 is an empty function in this module, so kind 6 has no extra
 *   effect here. The names of the swing kinds are not known.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x181698
 */

/* LEVEL_16.REL:0x181698 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Object Object;

typedef struct {
    char pad00[0x20];
    int (*hit)(Object *target, int first, int second, Vec4 *position, Vec4 *direction, Object *source, float damage);
} Handler;

typedef struct {
    char pad00[0x30];
    Vec4 position;
    char pad40[0xC0];
    short action;
    char pad102[0x5D0 - 0x102];
    int swing;
} Wielder;

typedef struct {
    Wielder *wielder;
    Object *hits[49];
    char padC8[2];
    unsigned char hit_count;
} State;

struct Object {
    char pad00[0x30];
    Vec4 position;
    Handler *handler;
    char pad44[2];
    unsigned char mode;
    char pad47[0x11];
    State *state;
};

typedef struct {
    int scaling;
    float damage;
    int first;
    int second;
} HitPreset;

typedef struct {
    HitPreset presets[0x110];
} HitTable;

typedef struct {
    char pad00[0x14];
    float f14;
    float f18;
    float f1C;
    float f20;
} Sound;

extern HitTable D_001CDC28;
extern float D_001E0630;

extern float sqrtf(float value);
extern void func_0732C8(Object *object, Vec4 *out, int follow, int drift);
extern long func_065010(Object *object);
extern void func_065228(Object *object, int preset, float x, int a, int b);
extern void func_065E40(Wielder *wielder, Object *object, int a, int b, float amount);
extern void func_073518(Object *object, Sound *sound, void *voice, int loop, int c4, int b1, unsigned char priority, int start, float f0, float f1, float f2, float f3);
extern void func_0DAC90(unsigned int index, Vec4 *position);
extern unsigned int func_10E3A0(Vec4 *position, int preset, Object *skip, Wielder *owner, int y, int p6, int p7, int p8, float range);
extern int func_1259C0(void);
extern unsigned int func_189788(void);
extern void func_189798(void);
extern Sound *func_021B90(unsigned int index);

static __inline__ void SetLength2D(Vec4 *v, float wanted)
{
    float square = v->x * v->x + v->z * v->z;
    float length;

    if (square < 2.3841858e-07f) {
        return;
    }
    length = sqrtf(square);
    square = wanted / length;
    v->x = square * v->x;
    v->z = square * v->z;
}

static __inline__ int GetScaling(HitPreset *preset)
{
    return preset->scaling;
}

static __inline__ float GetDamage(HitPreset *preset)
{
    if (GetScaling(preset) != 0 && GetScaling(preset) >= 0 && GetScaling(preset) < 3) {
        return D_001E0630 * preset->damage;
    }
    return preset->damage;
}

static __inline__ void Hit(Object *target, int index, Vec4 *position, Vec4 *direction, Object *source)
{
    if (target->handler->hit != 0) {
        HitPreset *preset = &D_001CDC28.presets[index];

        target->handler->hit(target, preset->first, preset->second, position, direction, source, GetDamage(preset));
    }
}

static __inline__ void PlaySound(Object *object, int index)
{
    Sound *sound = func_021B90(index);

    if (sound != 0) {
        func_073518(object, sound, 0, 0, 0, 0, 0, 1, sound->f14, sound->f18, sound->f1C, sound->f20);
    }
}

int func_180320(Object *self, Object *target, Vec4 *contact)
{
    State *state = self->state;
    Wielder *wielder = state->wielder;
    float damage = 10.0f;
    Vec4 direction;
    Vec4 position;
    int result;

    if (wielder->swing == 13) {
        damage = 0.0f;
    } else if (self->mode == 0 && wielder->action == 0x12) {
        damage = 16.0f;
    }
    direction.x = target->position.x - wielder->position.x;
    direction.z = target->position.z - wielder->position.z;
    direction.y = 0.0f;
    direction.w = 0.0f;
    SetLength2D(&direction, 1.0f);
    position.x = contact->x;
    position.y = contact->y;
    position.z = contact->z;
    position.w = 1.0f;
    result = target->handler->hit(target, 2, 1, &position, &direction, self, damage);
    state->hits[state->hit_count] = target;
    switch (wielder->swing) {
    case 5:
        if (func_189788()) {
            Vec4 center;

            func_0732C8(target, &center, 0, 0);
            Hit(target, 0xF6, &center, &direction, self);
            func_10E3A0(&position, 0xF7, self, wielder, 0, 0x129, 0x101, 0x36, 2.0f);
            if (func_065010(target) && result) {
                func_065228(target, 0xF8, 0.0f, 0, 0);
            }
            func_189798();
            func_0DAC90(13, &center);
            PlaySound(self, 4);
        }
        break;
    case 1:
        if (func_065010(target) && result) {
            func_065228(target, 0xF0, 0.0f, 0, 0);
        }
        break;
    case 13:
        if (func_065010(target) && result) {
            func_065228(target, 0x101, 0.0f, 0, 0);
        }
        func_065E40(wielder, target, 0x102, 0, (180.00359f / STEP));
        break;
    case 6:
        ((int (*)(Wielder *wielder, Object *object, int a, float amount))func_1259C0)(wielder, target, 1, 37.0f);
        break;
    }
    state->hit_count++;
    return result;
}
