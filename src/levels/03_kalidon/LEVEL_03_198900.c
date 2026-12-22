/* RAC5 role
 * Symbol: func_198900
 * Name: MobyIce::update
 * Kind: descriptive
 * Subsystem: Weapons / Ice
 * Confidence: high
 * Behavior: Per-frame update of the ice object. In its first state it either
 *   grows around a point or a frozen target until it breaks and spawns ice on
 *   up to eight nearby actors, or, as the shell of a frozen target, tints the
 *   target, sends damage event 250 when its time is up and 249 before that,
 *   and breaks into sparks. In its second state it fades the tint of the
 *   target back to white over 45 frames and removes itself.
 * Evidence: The class callback table names it MobyIce::update. func_197FC0
 *   spawns the ice on another actor, func_199138 throws the sparks,
 *   func_079618 sets the tint and func_07C468 removes the object; D_00231C58
 *   is the damage table. The exact meaning of the mode value at 0x24 beyond
 *   its two growth rates is unknown.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x198900; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x198900 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Object Object;

typedef struct {
    int kind;
    float amount;
    int element;
    int hit_class;
} DamageInfo;

typedef struct {
    unsigned char count;
    char pad_01[3];
    int items;
} Shapes;

typedef struct {
    char pad_00[0xC];
    Shapes *shapes;
    char pad_10[0x24];
} ModelEntry;

typedef struct {
    char pad_00[0x3C];
    unsigned int flags;
} ClassInfo;

typedef struct {
    char pad_00[4];
    ModelEntry *entries;
    char pad_08[8];
    ClassInfo *info;
    char pad_14[0xC];
    int (*hit)(Object *target, int element, int hit_class, Vec3 *position, Vec3 *direction, Object *source, float amount);
} Model;

typedef struct {
    int kind;
    char pad_04[0x18];
    float size;
    float full_size;
    int mode;
    Object *target;
    Vec3 offset;
    char pad_38[0x24];
    float pose[12];
    unsigned char lingers;
} Ice;

struct Object {
    Vec3 right;
    float pad_0C;
    Vec3 up;
    float pad_1C;
    Vec3 forward;
    float pad_2C;
    Vec3 position;
    float pad_3C;
    Model *model;
    unsigned char index;
    unsigned char state;
    char pad_46[0x12];
    Ice *ice;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[8];
    float timer;
};

typedef struct {
    char pad_00[0x30];
    Vec3 position;
} Reference;

extern float D_00226D4C;
extern DamageInfo D_00231C58[];
extern Reference D_0024FFC0;
extern int rand(void);
extern float sqrtf(float x);
extern int func_01C150(Object **out, int max, Vec3 *position, int include, int exclude, int kinds, int shape, float radius);
extern int func_01F118(float radius, Vec3 *position, int items, int count, Object *object);
extern void func_079618(Object *object, unsigned int color, int dark, int flags);
extern void func_07C468(Object *object, int notify);
extern void func_121EE8(Vec3 *out, Object *object);
extern void func_126730(Object *out, float *pose, Object *object);
extern Object *func_197FC0(int kind, Object *target, int lingers, float time);
extern void func_199138(Object *object);
extern void func_199570(Object *object);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return rand() * 4.656613e-10f * range + low;
}

static inline void Copy(Vec3 *out, Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline void SetLength(Vec3 *v, float length)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 2.3841858e-07f)
        return;
    scale = length / Sqrt(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline float DamageAmount(DamageInfo *info)
{
    switch (info->kind) {
    case 0:
    case 1:
        return info->amount;
    case 2:
        return info->amount * 0.5f;
    default:
        return info->amount;
    }
}

static inline int Hit(Object *target, int index, Vec3 *position, Vec3 *direction, Object *source)
{
    DamageInfo *info;

    if (target->model->hit == 0)
        return -1;
    info = &D_00231C58[index];
    return target->model->hit(target, info->element, info->hit_class, position, direction, source, DamageAmount(info));
}



static inline unsigned int BlendColor(float t, int a, int r, int g, int b)
{
    float s = 1.0f - t;

    return ((int)(s * 255.0f + t * a) << 24) | ((int)(s * 255.0f + t * r) << 16) | ((int)(s * 255.0f + t * g) << 8)
        | (int)(s * 255.0f + t * b);
}

void func_198900(Object *object)
{
    Ice *ice = object->ice;

    object->timer -= 1.0f;
    if (ice->target != 0)
        Copy(&object->position, &ice->target->position);
    switch (object->state) {
    case 0:
        if (ice->mode != 0) {
            Vec3 position;
            Object *targets[8];
            unsigned int count;
            unsigned int i;
            ModelEntry *entry;
            Shapes *shapes;
            int moved = 0;

            if (ice->target != 0) {
                if ((ice->target->flags & 0xF) != 1) {
                    func_199138(object);
                    func_07C468(object, 1);
                    return;
                }
                if (ice->target->model->info->flags & 8) {
                    func_126730(object, ice->pose, ice->target);
                    func_121EE8(&ice->offset, ice->target);
                    moved = 1;
                }
            }
            func_199570(object);
            if (ice->size < ice->full_size) {
                if (ice->mode == 1)
                    ice->size += RandomRange(0.02f, 0.030000001f);
                else
                    ice->size += RandomRange(0.070000008f, 0.120000005f);
                moved = 1;
            }
            if (moved) {
                SetLength(&object->up, ice->size);
                SetLength(&object->right, ice->size);
                SetLength(&object->forward, ice->size);
            }
            position = D_0024FFC0.position;
            position.y += D_00226D4C;
            entry = &object->model->entries[object->index];
            shapes = entry->shapes;
            if ((shapes != 0 && func_01F118(0.7f, &position, shapes->items, shapes->count, object)) || object->timer <= 0.0f) {
                func_199138(object);
                func_07C468(object, 1);
            } else {


                count = func_01C150(targets, 8, &object->position, 0x469, 1, 6, 1, ice->size);
                for (i = 0; i < count; i++)
                    func_197FC0(ice->kind, targets[i], 0, object->timer);
            }
        } else if (ice->target != 0) {
            if ((ice->target->flags & 0xF) != 1) {
                Hit(ice->target, 250, 0, 0, object);
                func_199138(object);
                func_07C468(object, 1);
                return;
            }
            func_079618(ice->target, 0xFFFFF040, 0, 0);
            func_199570(object);
            if (object->timer <= 0.0f) {
                Hit(ice->target, 250, 0, 0, object);
                func_199138(object);
                if (ice->lingers) {
                    object->state = 1;
                    object->timer = 45.0f;
                    object->flags |= 0x20;
                } else {
                    func_07C468(object, 1);
                }
            } else if (Hit(ice->target, 249, 0, 0, object) == 3) {
                func_199138(object);
                func_07C468(object, 1);
            }
        } else {
            func_199138(object);
            func_07C468(object, 1);
        }
        break;
    case 1:
        if (ice->target != 0)
            func_079618(ice->target, BlendColor(object->timer / 45.0f, 255, 255, 240, 64), 0, 0);
        if (object->timer <= 0.0f)
            func_07C468(object, 1);
        break;
    }
}
