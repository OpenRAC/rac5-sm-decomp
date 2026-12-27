/* RAC5 role
 * Symbol: func_124B30
 * Name: CreateWeaponProjectile
 * Kind: inferred
 * Subsystem: Weapon / Projectile
 * Confidence: medium
 * Behavior: Creates one projectile object at a point, facing the firing
 *   direction, at three quarters of its model size. The model key depends on
 *   the upgrade level read for row 4 of the weapon table. The new record
 *   receives the owner, the level, the velocity from direction times speed, a
 *   random spin axis of unit length, a random size between 0.6 and 0.72 and the
 *   lifetime from D_001A2F64. Returns the object, or 0 when the class is not
 *   loaded or no object could be created. The second and the last argument are
 *   not read.
 * Evidence: func_022270 returns a field of a cell in the table of 25 rows
 *   and func_06EEF8 creates an object from a class entry and a key. The class
 *   entry is found by the id 0xE70C9C6C in D_001B5D20. The names of the fields
 *   follow from the values written; which weapon row 4 is and the use of the
 *   rates are not established here.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x125D70
 */

/* LEVEL_18.REL:0x125D70 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    Matrix matrix;
    char pad40[0xF8 - 0x40];
    int loadout;
} Player;

typedef struct {
    char pad00[0x24];
    unsigned int id;
    char pad28[0x1C];
} Entry;

typedef struct {
    char pad00[0x34];
    Entry *entries;
    unsigned int count;
} Table;

typedef struct {
    Player *owner;
    float size;
    float radius;
    float growth;
    Vec4 velocity;
    Vec4 axis;
    Vec4 start;
    float speed;
    float rate;
    unsigned int level;
    float life;
    int hits;
    int age;
} State;

typedef struct {
    Matrix matrix;
    char pad40[5];
    unsigned char phase;
    char pad46[0x58 - 0x46];
    State *state;
} Object;

extern Table *D_001B5D20;
extern struct {
    unsigned int value;
} D_001A2F64;

extern int rand(void);
extern float sqrtf(float x);
extern int func_022270(int weapon, int loadout);
extern Object *func_06EEF8(Entry *entry, unsigned int id, Matrix *matrix, int slot);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return (float)rand() * 4.656612873077393e-10f * range + low;
}

static inline void Copy(Vec4 *out, const Vec4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

static inline void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Scale(Vec4 *out, const Vec4 *v, float s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static inline void Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (square < 2.384185791015625e-07f)
        return;
    length = Sqrt(square);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline void MakeBasis(Matrix *matrix, const Vec4 *up)
{
    Cross(&matrix->right, up, &matrix->forward);
    matrix->right.w = 0.0f;
    Normalize(&matrix->right);
    Cross(&matrix->up, &matrix->forward, &matrix->right);
    matrix->up.w = 0.0f;
}

static inline Entry *FindEntry(unsigned int id)
{
    Table *table = D_001B5D20;
    unsigned int i;

    for (i = 0; i < table->count; i++) {
        if (table->entries[i].id == id)
            return &table->entries[i];
    }
    return 0;
}

static inline Object *Create(unsigned int class_id, unsigned int id, Matrix *matrix)
{
    Entry *entry = FindEntry(class_id);

    if (entry == 0)
        return 0;
    return func_06EEF8(entry, id, matrix, 0xFF);
}

Object *func_124B30(Player *owner, int unused, const Vec4 *position, const Vec4 *direction, float speed, float scale)
{
    Matrix matrix;
    Object *object;
    State *state;
    unsigned int level;
    unsigned int id;

    level = func_022270(4, owner->loadout);
    id = 0xE70C9C6C;
    if (level >= 2)
        id = 0x840B3C8D;
    Copy(&matrix.forward, direction);
    Normalize(&matrix.forward);
    MakeBasis(&matrix, &owner->matrix.up);
    Copy(&matrix.position, position);
    Scale(&matrix.forward, &matrix.forward, 0.75f);
    matrix.right.w = 0.0f;
    matrix.up.w = 0.0f;
    matrix.forward.w = 0.0f;
    Scale(&matrix.up, &matrix.up, 0.75f);
    Scale(&matrix.right, &matrix.right, 0.75f);
    object = Create(0xE70C9C6C, id, &matrix);
    if (object == 0)
        return 0;
    state = object->state;
    state->owner = owner;
    state->growth = 1.000019907951355f;
    state->velocity.x = direction->x * speed;
    state->velocity.y = direction->y * speed;
    state->velocity.z = direction->z * speed;
    state->velocity.w = direction->w;
    state->speed = speed;
    state->level = level;
    state->age = 0;
    state->radius = (0.0020000000949949026f * STEP * STEP);
    state->axis.x = RandomRange(0.009999999776482582f, 1.0f);
    state->axis.y = RandomRange(0.009999999776482582f, 1.0f);
    state->axis.z = RandomRange(0.009999999776482582f, 1.0f);
    Normalize(&state->axis);
    state->size = RandomRange((0.5f * STEP), 0.72f);
    state->hits = 0;
    state->rate = 0.08333499729633331f;
    state->life = (float)D_001A2F64.value;
    object->phase = 0;
    object->matrix.forward.w = object->matrix.right.w = object->matrix.up.w = 0.0f;
    object->matrix.position.w = 1.0f;
    Copy(&state->start, &object->matrix.position);
    return object;
}
