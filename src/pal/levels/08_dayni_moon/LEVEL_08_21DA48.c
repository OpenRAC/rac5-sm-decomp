/* RAC5 role
 * Symbol: func_21DA48
 * Name: StrikeFrontArc
 * Kind: descriptive
 * Subsystem: Enemies / Melee attack
 * Confidence: high
 * Behavior: Applies a melee strike in front of the attacker. A circle is
 *   placed a short distance along the facing vector, and every object of the
 *   contact list that it touches receives damage, is pushed away with an
 *   impulse divided by its mass, and starts a burst of 50 particles at the
 *   contact point; a sound is played once for the whole strike. In a second
 *   list, each unbroken hay obstacle touched by the circle is broken at the
 *   contact point. The first argument is not read.
 * Evidence: The class callback at 0x20 receives the damage, func_1FC3A8
 *   returns the radius of an object and func_12EDB8 is the circle against box
 *   test. The signature 0xF1EE5BF3 belongs to the class ObstacleHay and
 *   func_1C9868 breaks it. The caller runs the strike once when its animation
 *   passes a time.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x21EFD8
 */

/* LEVEL_08.REL:0x21EFD8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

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

typedef struct Vec2 {
    float x;
    float y;
} Vec2;

typedef struct Class {
    char pad_00[0x20];
    int (*damage_20)(float amount, Object *target, int element, int hit_class, Vec4 *position, Vec3 *direction, Object *source);
    unsigned int signature_24;
} Class;

struct Object {
    char pad_00[0x20];
    Vec3 forward_20;
    float pad_2C;
    Vec3 position_30;
    float pad_3C;
    Class *class_40;
    unsigned char variant_44;
    unsigned char mode_45;
    char pad_46[0x58 - 0x46];
    char **state_58;
};

typedef struct Pusher {
    char pad_00[4];
    void (*push_04)(Object *target, Object *source, Vec2 *impulse, Vec2 *position, int flag);
    char pad_08[8];
    float mass_10;
} Pusher;

typedef struct Entry {
    Object *object;
    Pusher *pusher;
} Entry;

typedef struct Contacts {
    Entry entries_00[8];
    char pad_40[4];
    unsigned char count_44;
    char pad_45[2];
    unsigned char breakable_count_47;
} Contacts;

typedef struct Area {
    char pad_00[0x54];
    Object **breakables_54;
    Contacts *contacts_58;
} Area;

typedef struct Attack {
    int word_00;
    float damage_04;
} Attack;

typedef struct Sound {
    char pad_00[0x14];
    float volume_14;
    float pitch_18;
    float attenuation_1C;
    float range_20;
} Sound;

typedef struct Burst {
    Vec3 direction_00;
    Vec3 up_0C;
    Vec3 side_18;
    Vec3 position_24;
    float f_30;
    float f_34;
    float f_38;
    float f_3C;
    float ground_40;
    float f_44;
    const void *shape_48;
} Burst;

extern Sound *D_0025318C;
extern void *D_00253188;
extern const Vec3 D_00261B08;
extern const char D_00279FB0[];

extern float sqrtf(float x);
extern float func_1FC3A8(Object *object);
extern void func_088940(Object *object, Sound *sound, void *handle, int loop, int a4, int a5, int priority, int a7, float volume, float pitch, float attenuation, float range);
extern void func_10DCC8(void *system, Burst *burst, int count, float a, float b);
extern int func_12EDB8(float *x, float *z, Vec2 *normal, Object *box, char *half_extent, float radius);
extern void func_1C9868(Object *object, Object *source, Vec2 *position);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void AddScaled(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static inline void Subtract2D(Vec2 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->z - b->z;
}

static inline void AddScaled2D(Vec2 *d, const Vec3 *a, const Vec2 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->z + b->y * k;
}

static inline void Cross(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

static inline void PlaySound(Object *object, Sound *sound)
{
    func_088940(object, sound, 0, 0, 0, 0, 0, 1, sound->volume_14, sound->pitch_18, sound->attenuation_1C, sound->range_20);
}

void func_21DA48(void *unused, Object *source, Area *area, Attack *attack)
{
    Vec4 center;
    Vec2 delta;
    Vec2 contact;
    Vec2 impulse;
    Burst burst;
    int played = 0;
    unsigned int count;
    unsigned int other_count;
    unsigned int i;
    unsigned int j;
    Object *object;
    float radius;
    float square;
    float scale;
    float force;
    float spread;
    char *half_extent;

    center.w = 1.0f;
    AddScaled((Vec3 *)&center, &source->position_30, &source->forward_20, 0.146f);
    count = area->contacts_58->count_44;
    for (i = 0; i < count; i++) {
        Entry *entry = &area->contacts_58->entries_00[i];

        object = entry->object;
        if (object == source)
            continue;
        radius = func_1FC3A8(object);
        Subtract2D(&delta, &object->position_30, (Vec3 *)&center);
        square = delta.x * delta.x + delta.y * delta.y;
        if (square > (radius + 1.075f) * (radius + 1.075f))
            continue;
        if (!played) {
            if (D_0025318C != 0)
                PlaySound(source, D_0025318C);
            played = 1;
        }
        object->class_40->damage_20(attack->damage_04, object, 2, 1, &center, 0, source);
        scale = 1.0f / Sqrt(square);
        delta.x *= scale;
        delta.y *= scale;
        AddScaled2D(&contact, &object->position_30, &delta, -radius);
        force = (0.33333334f * STEP) / entry->pusher->mass_10;
        impulse.x = force * delta.x;
        impulse.y = force * delta.y;
        entry->pusher->push_04(object, source, &impulse, &contact, 1);
        burst.direction_00.x = delta.x;
        burst.direction_00.z = delta.y;
        burst.direction_00.y = 0.0f;
        Copy(&burst.up_0C, &D_00261B08);
        Cross(&burst.side_18, &burst.direction_00, &burst.up_0C);
        spread = 0.7853982f;
        burst.position_24.x = contact.x;
        burst.position_24.y = source->position_30.y + 0.15f;
        burst.position_24.z = contact.y;
        burst.f_38 = spread;
        burst.f_3C = spread;
        burst.f_30 = 0.0f;
        burst.f_34 = 0.3f;
        burst.ground_40 = source->position_30.y;
        burst.f_44 = 1.0f;
        burst.shape_48 = D_00279FB0;
        func_10DCC8(D_00253188, &burst, 50, 0.0f, 0.0f);
    }
    other_count = area->contacts_58->breakable_count_47;
    for (j = 0; j < other_count; j++) {
        Object **breakable = &area->breakables_54[j];

        object = *breakable;
        if (object->class_40->signature_24 == 0xF1EE5BF3 && object->mode_45 == 0) {
            half_extent = *object->state_58 + 0x10;
            delta.x = center.x;
            delta.y = center.z;
            if ((unsigned char)func_12EDB8(&delta.x, &delta.y, &contact, object, half_extent, 1.075f)) {
                impulse.x = delta.x + contact.x * -1.075f;
                impulse.y = delta.y + contact.y * -1.075f;
                func_1C9868(object, source, &impulse);
            }
        }
    }
}
