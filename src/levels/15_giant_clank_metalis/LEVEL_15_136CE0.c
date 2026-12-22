/* RAC5 role
 * Symbol: func_136CE0
 * Name: ResolveAimContact
 * Kind: descriptive
 * Subsystem: Giant Clank / Aiming view
 * Confidence: medium
 * Behavior: Looks for a contact within 3 units of the point D_002ECBA8. When
 *   there is one, it moves the aiming point out of the contact and limits it
 *   to the box from D_00171B30 to D_00171B40. A push of more than half a unit
 *   against the view direction also starts a 30 unit cooldown, plays a sound
 *   when the listener is near, shakes the view and reports a hit of kind 3
 *   with amount 100 to the hit object.
 * Evidence: func_1339B8 returns the last contact with its point and normal,
 *   func_0EB6D0 turns the push into the view axes, func_1369E0 lowers a shared
 *   counter, and func_135DE8 receives the limited point. The hit goes through
 *   the first method of the contact's object. The shake test reads offset 0x2C
 *   of the view record, whose original name is unknown.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x136CE0, LEVEL_21.REL + 0x136CE0; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x136CE0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Target Target;

typedef struct {
    int kind;
    float amount;
} Hit;

typedef struct {
    int (*notify)(Target *target, Vec3 *point, Vec3 *direction, Hit *hit);
} TargetClass;

struct Target {
    TargetClass *class;
};

typedef struct {
    char pad_00[0x14];
    Target *target_14;
} Contact;

typedef struct {
    char pad_00[0x30];
    Vec3 pos_30;
} Listener;

typedef struct {
    char pad_00[0x10];
    float range_10;
} Sound;

typedef struct {
    char pad_00[0x28];
    Sound sound_28;
} SoundBank;

typedef struct {
    char pad_00[8];
    float fade_08;
    float volume_0C;
    float pitch_10;
    char pad_14[0x14];
    float distance_28;
} SoundParams;

typedef struct {
    char pad_00[0x58];
    SoundParams hit_58;
} SoundTable;

typedef struct {
    char pad_00[0x2C];
    float shake_2C;
    char pad_30[0x54];
    Vec3 aim_84;
    char pad_90[0xC8];
    float cooldown_158;
} View;

extern Vec3 D_002ECBA8;
extern Vec3 D_002F500C;
extern const Vec3 D_00171B30;
extern const Vec3 D_00171B40;
extern float D_002F3D68[];
extern Listener D_00177D78;
extern View D_002F4F88;
extern SoundBank D_002F2FE0;
extern SoundTable D_0015D5C8;

extern Contact *func_1339B8(float *range, Vec3 *point, Vec3 *normal, Vec3 *center, float radius, int filter, int flags);
extern void func_0EB6D0(Vec3 *out, float *matrix, Vec3 *v, int flag);
extern void func_1369E0(float amount);
extern void *func_12B2C0(int index, Sound *sound, Vec3 *pos, void **out, float volume, float pitch, float distance, float fade);
extern void func_080C30(int index, float x, float y, float weight);
extern void func_136478(int index);
extern void func_135DE8(Vec3 *target);

static __inline__ void Add(Vec3 *o, Vec3 *a, Vec3 *b)
{
    o->x = a->x + b->x;
    o->y = a->y + b->y;
    o->z = a->z + b->z;
}

static __inline__ void Sub(Vec3 *o, Vec3 *a, Vec3 *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static __inline__ void Scale(Vec3 *o, float k, Vec3 *v)
{
    o->x = k * v->x;
    o->y = k * v->y;
    o->z = k * v->z;
}

static __inline__ void Multiply(Vec3 *o, Vec3 *v, float k)
{
    o->x = v->x * k;
    o->y = v->y * k;
    o->z = v->z * k;
}

static __inline__ void Negate(Vec3 *o, Vec3 *v)
{
    o->x = -v->x;
    o->y = -v->y;
    o->z = -v->z;
}

static __inline__ float DistanceSquared(Vec3 *a, Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ void PlayHit(int index, Vec3 *pos)
{
    Listener *listener = &D_00177D78;
    SoundBank *bank = &D_002F2FE0;
    Sound *sound = &bank->sound_28;
    SoundTable *table;
    SoundParams *params;

    if (sound->range_10 < DistanceSquared(&listener->pos_30, pos)) {
        return;
    }
    table = &D_0015D5C8;
    params = &table->hit_58;
    func_12B2C0(index, sound, pos, 0, params->volume_0C, params->pitch_10, params->distance_28, params->fade_08);
}

static __inline__ const float *Clamp(const float *v, const float *lo, const float *hi)
{
    if (*v < *lo) {
        return lo;
    }
    if (*hi < *v) {
        return hi;
    }
    return v;
}

static __inline__ void ClampVector(Vec3 *v, const Vec3 *lo, const Vec3 *hi)
{
    v->x = *Clamp(&v->x, &lo->x, &hi->x);
    v->y = *Clamp(&v->y, &lo->y, &hi->y);
    v->z = *Clamp(&v->z, &lo->z, &hi->z);
}

void func_136CE0(void)
{
    Vec3 point;
    Vec3 normal;
    Vec3 push;
    Vec3 delta;
    Vec3 aim;
    Vec3 direction;
    Hit hit;
    float range;
    float factor;
    Contact *contact;
    Target *target;
    int (*notify)(Target *target, Vec3 *point, Vec3 *direction, Hit *hit);

    contact = func_1339B8(&range, &point, &normal, &D_002ECBA8, 3.0f, 1, 0);
    if (contact == 0) {
        return;
    }
    if (range > 0.001f) {
        Sub(&delta, &point, &D_002ECBA8);
        factor = 1.0f - 3.0f / range;
        Scale(&push, factor, &delta);
    } else {
        Multiply(&push, &normal, 3.0f);
    }
    func_0EB6D0(&delta, D_002F3D68, &push, 0);
    if (delta.z < -0.5f) {
        if (D_002F4F88.cooldown_158 <= 0.0f) {
            D_002F4F88.cooldown_158 = 30.0f;
            func_1369E0(10.0f);
            PlayHit(2, &D_002ECBA8);
            func_080C30(0, 5.0f, 10.0f, 0.4f);
            if (D_002F4F88.shake_2C > 0.0f) {
                func_136478(2);
            }
        }
        target = contact->target_14;
        notify = target->class->notify;
        if (notify != 0) {
            Negate(&direction, &normal);
            hit.kind = 3;
            hit.amount = 100.0f;
            notify(target, &point, &direction, &hit);
        }
    }
    delta.z = 0.0f;
    Add(&aim, &D_002F500C, &delta);
    ClampVector(&aim, &D_00171B30, &D_00171B40);
    func_135DE8(&aim);
}
