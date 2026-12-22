/* RAC5 role
 * Symbol: func_1A2048
 * Name: ShieldCharger_Update
 * Kind: descriptive
 * Subsystem: Moby classes / Shield charger
 * Confidence: high
 * Behavior: Update of the ShieldCharger class. The object ends when its
 *   owner is gone. While active its color follows the charge that is left;
 *   with the device level it shocks targets near it, plays a sound and, from
 *   the third level on, zaps one target from time to time. After a hit it
 *   flashes and then flickers for a time. It also starts ripples on its
 *   surface where the owner moves, touches something, jumps or lands.
 * Evidence: func_11CC58 mixes two colors, func_024270 returns the level,
 *   func_01B980 finds the targets near it, D_00207C58 holds the damage,
 *   func_1A4DC0 zaps one target, func_1A4470 starts a ripple of a kind and
 *   func_1A3568 advances them. The meaning of the movement states is inferred
 *   from the direction that is passed. The class callback table names
 *   ShieldCharger::update for this address.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1A2048; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x1A2048 */
typedef struct Object Object;

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Resource Resource;

typedef struct Variant {
    char pad_00[4];
    Resource *resource_04;
    char pad_08[0x2C];
} Variant;

typedef struct Class {
    char pad_00[4];
    Variant *variants_04;
    char pad_08[0x18];
    int (*on_hit_20)(float damage, Object *target, int element, int hit_class, Vec4 *point, Vec3 *direction, Object *source);
} Class;

typedef struct Owner {
    char pad_00[0x10];
    Vec4 up_10;
    char pad_20[0xE0];
    short movement_100;
    char pad_102[0xB2];
    Vec4 velocity_1B4;
    char pad_1C4[0xAC];
    float speed_270;
} Owner;

typedef struct State {
    Owner *owner_0000;
    char pad_0004[0x1064];
    float zap_delay_1068;
    unsigned int color_106C;
    float charge_1070;
    float blink_time_1074;
    int level_1078;
    int voice_107C;
    int sound_delay_1080;
} State;

struct Object {
    Vec4 side_00;
    Vec4 up_10;
    Vec4 forward_20;
    Vec4 position_30;
    Class *class_40;
    unsigned char variant_44;
    unsigned char mode_45;
    unsigned char flash_46;
    char pad_47[0x11];
    State *state_58;
    char pad_5C[0x14];
    float age_70;
};

typedef struct DamageInfo {
    int kind;
    float damage;
    int element;
    int hit_class;
} DamageInfo;

typedef struct Sound {
    char pad_00[0x14];
    float volume_14;
    float pitch_18;
    float near_1C;
    float far_20;
} Sound;

typedef struct Contact {
    char bytes[0x20];
} Contact;

extern float D_001F7D04;
extern unsigned int D_001F7D08;
extern unsigned int D_001F7D0C;
extern struct {
    int value;
} D_001F7D20;
extern DamageInfo D_00207C58[];
extern const Vec4 D_00213CF0;
extern float D_00213D88[];

extern void *memset(void *out, int value, unsigned int size);
extern int rand(void);
extern float sqrtf(float x);
extern Sound *func_000A68(unsigned int index);
extern int func_0160C8(Owner *owner, int event, Object *target, int result);
extern int func_01B980(Object **found, int limit, const Vec4 *position, int include, int exclude, int kinds, int shape, float radius);
extern int func_01FED8(float reach, float *distance, Contact *contact, const Vec4 *start, const Vec4 *direction, unsigned int filter_mask, unsigned int filter_value, unsigned int reject_flags);
extern int func_024270(int slot, int bank);
extern int func_036748(Owner *owner);
extern void func_039D58(Owner *owner, Object *object);
extern void func_079CF8(Object *object, int notify);
extern void func_07E070(Object *object, Sound *sound, void **voice, int loop, int c4, int b1, unsigned char priority, int b0, float volume, float pitch, float near, float far);
extern int func_07E2E8(void *argument, void (*callback)(void *), unsigned int key);
extern unsigned int func_0857A0(void);
extern unsigned int func_11CC58(unsigned int from, unsigned int to, float t);
extern void func_1A3568(Object *object, Resource *resource);
extern void func_1A4470(Object *object, unsigned int kind, void *point);
extern void func_1A45E8(void *object);
extern void func_1A47F0(Object *object);
extern int func_1A4DC0(Object *object);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.3841858e-07f)) {
        float scale = 1.0f / Sqrt(square);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static inline void Subtract(Vec3 *d, const Vec4 *a, const Vec4 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline void AddScaled(Vec4 *d, const Vec4 *a, const Vec4 *b, float scale)
{
    d->x = a->x + b->x * scale;
    d->y = a->y + b->y * scale;
    d->z = a->z + b->z * scale;
}

static inline void Negate(Vec3 *d, const Vec4 *s)
{
    d->x = -s->x;
    d->y = -s->y;
    d->z = -s->z;
}

static inline void Clear(void *data, unsigned int size)
{
    memset(data, 0, size);
}

static inline void Copy(Vec4 *d, const Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static inline int Hit(Object *target, int id, Vec4 *point, Vec3 *direction, Object *source)
{
    Class *cls = target->class_40;
    DamageInfo *info;
    float damage;

    if (cls->on_hit_20 == 0)
        return -1;
    info = &D_00207C58[id];
    switch (info->kind) {
    case 0:
    case 1:
        damage = info->damage;
        break;
    case 2:
        damage = info->damage * 0.5f;
        break;
    default:
        damage = info->damage;
        break;
    }
    return cls->on_hit_20(damage, target, info->element, info->hit_class, point, direction, source);
}

static inline void PlaySound(Object *object, Sound *sound)
{
    if (sound)
        func_07E070(object, sound, 0, 0, 0, 0, 0, 1, sound->volume_14, sound->pitch_18, sound->near_1C, sound->far_20);
}

static inline int Random(int count)
{
    return rand() % count;
}

static inline unsigned int Gray(int shade)
{
    return (((shade << 24 | shade) & 0xFFFF00FF) | shade << 8) & 0xFF00FFFF | shade << 16;
}

static inline void ShockTargets(Object *object, State *state)
{
    int level = func_024270(7, -1);
    Object *found[16];
    unsigned int count;
    unsigned int i;
    int hit;

    if (level == 0)
        return;
    count = func_01B980(found, 16, &object->position_30, 0x169, 0x101, 2, 1, 1.5f);
    hit = 0;
    for (i = 0; i < count; i++) {
        if (found[i]->class_40 && found[i]->class_40->on_hit_20) {
            Vec3 direction;
            int result;

            Subtract(&direction, &object->position_30, &found[i]->position_30);
            Normalize(&direction);
            result = Hit(found[i], level + 0xD7, &found[i]->position_30, &direction, object);
            func_0160C8(state->owner_0000, 7, found[i], result);
            hit = 1;
        }
    }
    if (state->sound_delay_1080 == 0 && hit) {
        PlaySound(object, func_000A68(2));
        state->sound_delay_1080 = 120;
    }
}

static inline void UpdateRipples(Object *object, State *state)
{
    Vec4 direction;

    Clear(&direction, sizeof(direction));
    direction.w = 1.0f;
    Copy(&direction, &state->owner_0000->velocity_1B4);
    if (state->owner_0000->speed_270 > 0.003f) {
        Normalize((Vec3 *)&direction);
        func_1A4470(object, 1, &direction);
    }
    Copy(&direction, &state->owner_0000->velocity_1B4);
    if (state->owner_0000->speed_270 > 0.003f) {
        Contact contact;
        float distance;

        Normalize((Vec3 *)&direction);
        if (func_01FED8(D_001F7D04, &distance, &contact, &object->position_30, &direction, 0x68, 0, 0)) {
            Vec4 point = D_00213CF0;

            AddScaled(&point, &object->position_30, &direction, D_001F7D04);
            func_1A4470(object, 2, &point);
        }
    }
    if (D_001F7D20.value)
        D_001F7D20.value--;
    if (state->owner_0000->movement_100 == 3 && D_001F7D20.value == 0) {
        D_001F7D20.value = 100;
        func_1A4470(object, 3, &state->owner_0000->up_10);
    }
    if (state->owner_0000->movement_100 == 5) {
        Vec3 down;

        Negate(&down, &state->owner_0000->up_10);
        func_1A4470(object, 4, &down);
    }
}

void func_1A2048(Object *object)
{
    State *state = object->state_58;

    if (func_036748(state->owner_0000) || func_0857A0() == 0x8000) {
        func_079CF8(object, 1);
        return;
    }
    if (object->mode_45 == 1) {
        state->color_106C = func_11CC58(D_001F7D0C, D_001F7D08, state->charge_1070 / D_00213D88[state->level_1078]);
        if (state->zap_delay_1068 != 0.0f)
            state->zap_delay_1068 -= 1.0f;
        else if (func_024270(7, -1) >= 3 && func_1A4DC0(object))
            state->zap_delay_1068 = 150.0f;
        if (state->sound_delay_1080)
            state->sound_delay_1080--;
        ShockTargets(object, state);
    } else if (object->mode_45 == 0) {
        func_039D58(state->owner_0000, object);
        object->mode_45 = 1;
    } else if (object->mode_45 == 2) {
        if (object->flash_46 < 3) {
            state->color_106C = 0xFFFFFFFF;
            object->flash_46++;
        } else {
            if (state->blink_time_1074 <= 0.0f)
                object->mode_45 = 1;
            state->color_106C = Gray(Random(34) + 51);
        }
    } else if (object->mode_45 == 3) {
        object->age_70 += 0.033333335f;
        if (object->age_70 >= 1.0f)
            func_079CF8(object, 1);
        return;
    }
    state->blink_time_1074 -= 1.0f;
    func_07E2E8(object, func_1A45E8, 4);
    func_1A47F0(object);
    UpdateRipples(object, state);
    func_1A3568(object, object->class_40->variants_04[object->variant_44].resource_04);
}
