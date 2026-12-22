/* RAC5 role
 * Symbol: func_161DB8
 * Name: UpdateBoulder
 * Kind: descriptive
 * Subsystem: Enemies / Boulder
 * Confidence: high
 * Behavior: Per-frame update of a boulder object with four states: it rises
 *   with a dust effect and a warm-up time, waits thirty frames, rolls and hits
 *   the player or another object it touches, and at last breaks, becomes
 *   hidden and removes itself. Timers advance by one thirtieth of a second.
 * Evidence: The method is the update callback of the class Boulder.
 *   func_1622E0 and func_162408 move and test the boulder, func_040AF8 hits
 *   the player, func_0872A0 plays the three sounds and func_082F58 removes the
 *   object. The exact meaning of the two tuning times in D_0021C488 is
 *   inferred from their use.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x161DB8; one complete USA placement
 */

/* LEVEL_02.REL:0x161DB8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Object Object;
typedef struct Voice Voice;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near_distance;
    float far_distance;
} Sound;

typedef struct {
    char pad00[0x20];
    int (*hit)(Object *object, int element, int hit_class, const Vec4 *point, const Vec3 *direction, Object *source, float damage);
} Class;

typedef struct {
    char pad00[0x38];
    Voice *voice;
} Config;

struct Object {
    char pad00[0x30];
    Vec4 position;
    Class *type;
    char pad44;
    unsigned char state;
    unsigned char step;
    char pad47[0xD];
    Config *config;
    char pad58[0xC];
    int flags;
    char pad68[8];
    float timer;
};

typedef struct {
    int field_00;
    float visible_time;
    float hidden_time;
} Tuning;

typedef struct Effect Effect;
typedef struct EffectType EffectType;

typedef struct {
    unsigned char on;
} Flag;

extern EffectType D_0021C470;
extern Tuning D_0021C488;
extern char D_0022CE08[];
extern Sound *D_003AAE28;
extern Sound *D_003AAE2C;
extern Sound *D_003AAE30;
extern Effect D_003AAE38;
extern Effect D_003AAE98;

extern Vec3 *func_01ACB0(void);
extern int func_040AF8(float damage, int element, int hit_class, const Vec4 *point, const Vec3 *direction, Object *source);
extern void func_07BFF0(Effect *effect, EffectType *type, Vec3 *point, Object *object, Object *owner);
extern void func_07C198(Effect *effect);
extern void func_07C1F8(Tuning *tuning, Object *object, int mode, void *type, Vec3 *point);
extern void func_082F58(Object *object, int notify);
extern void func_0872A0(Object *object, Sound *sound, float volume, float pitch, float near_distance, float far_distance, Voice **handle, int loop, int c4,
                        int b1, unsigned char priority, int b0);
extern void func_087408(Voice *voice);
extern int func_1622E0(Object *object);
extern int func_162408(Object *object);
extern int func_1627A0(Object *object);
extern Object *func_162860(Object *object);

static __inline__ Flag IsZero(float value)
{
    Flag zero;

    zero.on = __builtin_fabsf(value) <= 0.00001f;
    return zero;
}

static __inline__ void Copy(Vec3 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void PlaySound(Object *object, Sound *sound, Voice **handle, int loop, int c4, int b1, unsigned char priority, int b0)
{
    if (sound != 0)
        func_0872A0(object, sound, sound->volume, sound->pitch, sound->near_distance, sound->far_distance, handle, loop, c4, b1, priority, b0);
}

void func_161DB8(Object *object)
{
    Config *config = object->config;
    Vec3 point;
    Vec3 direction;

    if (object->state == 1) {
        if (object->step == 0) {
            if (IsZero(object->timer).on) {
                object->position.y += 1.313f;
                Copy(&point, &object->position);
                point.y += 2.5f;
                func_07BFF0(&D_003AAE38, &D_0021C470, &point, object, object);
            }
            object->timer += 0.033333335f;
            if (object->timer >= 2.0f) {
                Copy(&point, &object->position);
                point.y += 6.3129997f;
                func_07C1F8(&D_0021C488, object, 1, D_0022CE08, &point);
                object->step = 1;
                object->timer = 0.0f;
            }
        } else {
            object->timer += 0.033333335f;
            if (object->timer >= D_0021C488.hidden_time + D_0021C488.visible_time) {
                object->step = 0;
                object->timer = 0.0f;
                object->state = 2;
                func_07C198(&D_003AAE38);
            } else if (object->timer > D_0021C488.visible_time) {
                object->flags &= ~0x20;
            }
        }
    } else if (object->state == 2) {
        object->step++;
        if (object->step > 30) {
            object->state = 3;
            PlaySound(object, D_003AAE28, &config->voice, 0, 0, 0, 0, 1);
            func_1622E0(object);
        }
    } else if (object->state == 3) {
        if (!func_162408(object) && !func_1622E0(object)) {
            Copy(&point, &object->position);
            point.y += 2.5f;
            func_07BFF0(&D_003AAE98, &D_0021C470, &point, object, object);
            object->timer = 0.0f;
            object->state = 4;
            object->step = 0;
            func_087408(config->voice);
            PlaySound(object, D_003AAE2C, 0, 0, 0, 0, 0, 1);
        } else if (func_1627A0(object)) {
            Subtract(&direction, func_01ACB0(), &object->position);
            func_040AF8(5.0f, 2, 3, &object->position, &direction, object);
        } else {
            Object *target = func_162860(object);

            if (target != 0)
                target->type->hit(target, 2, 3, &object->position, 0, object, 5.0f);
        }
    } else if (object->state == 4) {
        object->timer += 0.033333335f;
        if (object->step == 0) {
            if (object->timer >= 0.25f && object->timer - 0.033333335f < 0.25f)
                PlaySound(object, D_003AAE30, 0, 0, 0, 0, 0, 1);
            if (object->timer >= 1.0f) {
                func_07C1F8(&D_0021C488, object, 0, D_0022CE08, 0);
                object->timer = 0.0f;
                object->step = 1;
            }
        } else if (object->timer >= 1.0f) {
            if (object->timer > D_0021C488.hidden_time)
                object->flags |= 0x20;
            if (object->timer >= D_0021C488.hidden_time + D_0021C488.visible_time) {
                func_07C198(&D_003AAE98);
                func_082F58(object, 1);
            }
        }
    }
}
