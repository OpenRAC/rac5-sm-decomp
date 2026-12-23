/* RAC5 role
 * Symbol: func_1B9B38
 * Name: ShieldChargerDamage
 * Kind: descriptive
 * Subsystem: Weapons / Shield charger
 * Confidence: high
 * Behavior: Handles a hit on the shield charger. A reflectable shot is sent
 *   back, half of the time toward an enemy within 15 units and otherwise in a
 *   direction turned at random around the reversed hit direction. When the
 *   blink timer has run out the hit takes charge and ammo, the colour and the
 *   timer are set, and a shield without charge is switched off. At the end a
 *   ripple is started at the point where the shield sphere was hit. Returns 0
 *   when the shield is already off, 3 when it goes off, 2 when charge was
 *   spent and 1 otherwise.
 * Evidence: The object, its state record and the colour and charge globals
 *   are those of the shield charger update LEVEL_01:0x1A7A48. func_1B9AC0
 *   accepts the same five class hashes as the switch, func_01C150 collects
 *   targets, func_015DC0 takes ammo of item 7, func_1B1550 creates the decoy
 *   and func_1BB5C8 starts the ripple. func_163568 sets up a movement probe
 *   for the new object; func_1341D0, func_134308 and func_134310 are empty in
 *   this level, so what they launch is not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1B9B38; one complete USA placement
 */

/* LEVEL_03.REL:0x1B9B38 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right, up, forward, position;
} Matrix;

typedef struct {
    char pad00[0x24];
    unsigned int hash;
    char pad28[0x1C];
} Model;

typedef struct {
    char pad00[0x34];
    Model *models;
    unsigned int count;
} ModelTable;

typedef struct {
    char pad00[0x24];
    unsigned int hash;
} Class;

typedef struct {
    char pad00[8];
    int kind_08;
    int pad0C;
    int kind_10;
} Shot;

typedef struct Owner Owner;

typedef struct {
    Owner *owner_0000;
    char pad_0004[0x1068];
    unsigned int color_106C;
    float charge_1070;
    float blink_time_1074;
    int level_1078;
} State;

typedef struct Object {
    Matrix matrix;
    Class *model;
    unsigned char index;
    unsigned char mode;
    unsigned char flash;
    char pad47[0x0D];
    Shot *shot;
    State *state;
    char pad5C[0x14];
    float age;
} Object;

typedef struct {
    char pad_00[0x14];
    float volume_14;
    float pitch_18;
    float near_1C;
    float far_20;
} Sound;

typedef struct {
    Sound *sound;
} SoundSlot;

extern "C" {
extern Sound *D_003B33A8;
extern SoundSlot D_003B33B4;
extern ModelTable *D_0021F410;
extern struct {
    unsigned int value;
} D_00221BD4;
extern unsigned int D_00221C08;
extern unsigned int D_00221C0C;
extern const Vec4 D_00230D88;
extern float D_00241E48[];
extern char D_0024FFC0[];
extern float D_003B23A0;

extern int rand(void);
extern float sqrtf(float x);
extern int func_015DC0(Owner *owner, int wanted, unsigned int amount);
extern int func_01C150(Object **found, int limit, const Vec4 *position, int include, int exclude, int kinds, int shape, float radius);
extern int func_024B68(int weapon, int feature, int slot);
extern void func_03A3F0(char *record, float value);
extern void func_03A428(Owner *owner);
extern float func_03A458(void);
extern int func_069508(Owner *owner);
extern void func_069520(Owner *owner);
extern Object *func_07C350(Model *model, unsigned int hash, Matrix *matrix, int alpha);
extern void func_080590(Object *object, Vec4 *out, int follow, int drift);
extern void func_0807B0(Object *object, Sound *sound, void **voice, int loop, int c4, int b1, unsigned char priority, int b0, float volume, float pitch, float near, float far);
extern int func_118958(float *distance, const Vec4 *start, const Vec4 *direction, const Vec4 *center, float limit, float square_radius);
extern unsigned int func_11F1C0(unsigned int from, unsigned int to, float t);
extern void func_1224F8(Vec4 *out, Vec4 *in, float angle);
extern int func_1341D0(Object *object, Vec4 *position, Vec4 *direction);
extern void func_163568(Object *shot, Object *owner, int kind, float scale);
extern void func_134308(Matrix *matrix, int owner, int kind);
extern int func_134310(Matrix *matrix, int owner, int kind);
extern void func_1D5C10(Object *shot, Object *owner, int kind, float scale);
extern Object *func_1B1550(Object *weapon, Object *target, const Vec4 *normal);
extern int func_1B20B0(Object *weapon);
extern int func_1B9AC0(Object *object);
extern void func_1BB5C8(Object *object, int mode, int kind, const Vec4 *point);
extern unsigned int func_203908(float value);
int func_1B9B38(Object *object, float damage, int element, int hit_class, const Vec4 *point, const Vec4 *direction, Object *source);
}

static inline void Copy(Vec4 *out, const Vec4 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static inline void Subtract(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void AddScaled(Vec4 *out, const Vec4 *a, const Vec4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static inline void Negate(Vec4 *out, const Vec4 *a)
{
    out->x = -a->x;
    out->y = -a->y;
    out->z = -a->z;
}

static inline void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Scale(Vec4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline float Square(const Vec4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Unit(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (square < 2.384185791015625e-07f)
        return;
    Scale(v, 1.0f / Sqrt(square));
}

static inline void BuildAxes(Matrix *matrix)
{
    Cross(&matrix->right, &D_00230D88, &matrix->forward);
    matrix->right.w = 0.0f;
    Unit(&matrix->right);
    Cross(&matrix->up, &matrix->forward, &matrix->right);
    matrix->up.w = 0.0f;
}

static inline bool Near(float a, float b)
{
    return __builtin_fabsf(a - b) <= 0.00001f;
}

static inline bool Chance(float limit)
{
    return (float)rand() * 4.6566122e-10f <= limit;
}

static inline int RandomIndex(int count)
{
    if (count != 0)
        return rand() % count;
    return 0;
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return low + (float)rand() * 4.656612873077393e-10f * range;
}

static inline void PlaySound(Object *object, Sound *sound)
{
    if (sound)
        func_0807B0(object, sound, 0, 0, 0, 0, 0, 1, sound->volume_14, sound->pitch_18, sound->near_1C, sound->far_20);
}

static inline Model *FindModel(unsigned int hash)
{
    unsigned int i;

    for (i = 0; i < D_0021F410->count; i++) {
        if (D_0021F410->models[i].hash == hash)
            return &D_0021F410->models[i];
    }
    return 0;
}

static inline Object *Create(unsigned int hash, unsigned int id, Matrix *matrix)
{
    Model *model = FindModel(hash);

    if (model == 0)
        return 0;
    return func_07C350(model, id, matrix, 0xFF);
}

static inline float Distance(const Vec4 *a, const Vec4 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return Sqrt(dx * dx + dy * dy + dz * dz);
}

int func_1B9B38(Object *object, float damage, int element, int hit_class, const Vec4 *point, const Vec4 *direction, Object *source)
{
    State *state = object->state;
    int spend = 1;

    if (object->mode == 3)
        return 0;
    if (element == 14) {
        func_03A428(state->owner_0000);
        object->mode = 3;
        object->age = 0.0f;
        return 3;
    }
    if (state->blink_time_1074 >= 0.0f)
        spend = 0;
    PlaySound(object, D_003B33A8);
    if (func_024B68(7, 16, -1) && source && direction && point && func_1B9AC0(source)) {
        Matrix matrix;
        Object *found[32];
        Vec4 aim;
        int aimed = 0;

        if (Chance(0.5f)) {
            int count = func_01C150(found, 32, &object->matrix.position, 0xA9, 0x81, 2, 0, 15.0f);

            if (count >= 2 || (count != 0 && Chance(0.5f))) {
                func_080590(found[RandomIndex(count)], &aim, 0, 0);
                Subtract(&matrix.forward, &aim, point);
                Unit(&matrix.forward);
                aimed = 1;
            }
        }
        if (!aimed) {
            float angle;

            Negate(&matrix.forward, direction);
            Unit(&matrix.forward);
            angle = RandomRange(-3.1415927410125732f, 3.1415927410125732f);
            func_1224F8(&matrix.forward, &matrix.forward, angle);
        }
        BuildAxes(&matrix);
        Copy(&matrix.position, point);
        matrix.position.w = 1.0f;
        matrix.right.w = 0.0f;
        matrix.up.w = 0.0f;
        matrix.forward.w = 0.0f;
        switch (source->model->hash) {
        case 0x82396476u:
            func_134308(&matrix, 0, 0);
            break;
        case 0xB7E306B3u:
            func_134310(&matrix, 0, source->shot->kind_08);
            break;
        case 0xB5E76E00u:
            func_1341D0(object, &matrix.position, &matrix.forward);
            break;
        case 0xBF15E7ABu: {
            int kind = source->shot->kind_10;
            Object *shot = Create(0xBF15E7ABu, 0xBF15E7ABu, &matrix);

            if (shot)
                func_163568(shot, object, kind, 10.0f);
            break;
        }
        case 0x702BF650u: {
            int kind = source->shot->kind_08;
            Object *shot = Create(0x702BF650u, 0, &matrix);

            if (shot)
                func_1D5C10(shot, object, kind, 10.0f);
            break;
        }
        }
    }
    if (spend) {
        float ratio;

        state->charge_1070 -= damage;
        if (state->charge_1070 < 0.0f)
            state->charge_1070 = 0.0f;
        ratio = state->charge_1070 / D_00241E48[state->level_1078];
        func_015DC0(state->owner_0000, 7, func_203908(damage * 5.0f));
        state->color_106C = func_11F1C0(D_00221C0C, D_00221C08, ratio);
        state->blink_time_1074 = D_00221BD4.value;
        if (object->mode == 1) {
            object->mode = 2;
            object->flash = 0;
        }
        if (func_024B68(7, 17, -1) && func_1B20B0(object))
            func_1B1550(object, source, direction);
        if (state->charge_1070 == 0.0f) {
            func_03A428(state->owner_0000);
            func_03A3F0(D_0024FFC0, func_03A458());
            object->age = 0.0f;
            object->mode = 3;
            PlaySound(object, D_003B33B4.sound);
            return 3;
        }
    }
    if (func_069508(state->owner_0000)) {
        func_069520(state->owner_0000);
    } else if (element == 0 || point == 0) {
        func_1BB5C8(object, 1, hit_class, &object->matrix.position);
    } else {
        Vec4 delta;
        float square;

        Subtract(&delta, point, &object->matrix.position);
        square = Square(&delta);
        if (Near(square, D_003B23A0)) {
            func_1BB5C8(object, 0, hit_class, point);
        } else if (square < D_003B23A0) {
            Vec4 edge = {0.0f, 0.0f, 0.0f, 1.0f};

            AddScaled(&edge, &object->matrix.position, &delta, 1.0f / Sqrt(square));
            func_1BB5C8(object, 0, hit_class, &edge);
        } else {
            Vec4 way;
            float distance;
            float reach;

            if (direction == 0)
                Subtract(&way, &object->matrix.position, point);
            else
                Copy(&way, direction);
            Vec4 hit = {0.0f, 0.0f, 0.0f, 1.0f};
            if (!Near(Square(&way), 1.0f))
                Scale(&way, 1.0f / Sqrt(Square(&way)));
            reach = Distance(&object->matrix.position, point);
            distance = 0.0f;
            if (func_118958(&distance, point, &way, &object->matrix.position, reach, D_003B23A0)) {
                AddScaled(&hit, point, &way, distance);
                func_1BB5C8(object, 0, hit_class, &hit);
            } else {
                func_1BB5C8(object, 1, hit_class, &object->matrix.position);
            }
        }
    }
    if (spend)
        return 2;
    return 1;
}
