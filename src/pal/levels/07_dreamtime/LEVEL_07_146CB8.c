/* RAC5 role
 * Symbol: func_146CB8
 * Name: SpawnThrownProjectile
 * Kind: inferred
 * Subsystem: Weapons / Thrown projectile
 * Confidence: medium
 * Behavior: Creates a projectile object in front of a player. The model
 *   depends on the upgrade level of weapon 6 (below 3 or not). Its frame is
 *   built from the direction and the up vector of the base matrix and scaled
 *   to a quarter, its velocity is the direction times the speed, a small
 *   downward pull and a random spin about a random axis are set, and its
 *   counters and effect slots are cleared. Returns the new object, or 0 when
 *   the model is missing or no object is free.
 * Evidence: func_0258A0 is the level lookup by weapon and slot, and
 *   D_0021B090 is searched for the model hash 0xFF0716F3 as in other spawn
 *   functions. The siblings at 0x1440A8 and 0x145DD8 unlink the same list node
 *   and release the same slots counted by D_002314E4. The names of the single
 *   counters are guesses from their type and are not established.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x147F98
 */

/* LEVEL_07.REL:0x147F98 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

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

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    char pad_00[0xF8];
    int slot;
} Player;

typedef struct Object Object;

typedef struct Node {
    struct Node *next;
    char pad_04[0xA];
    unsigned char kind;
    Object *object;
    struct Node *previous;
} Node;

typedef struct {
    Player *owner;
    Node node;
    Vec3 gravity;
    int hits;
    Vec3 axis;
    int bounces;
    Vec3 velocity;
    float spin;
    float alpha;
    int age;
    float scale;
    int state;
    int *effects[8];
    int count;
    float timer;
    float glow;
    unsigned int level;
    unsigned char attached;
    unsigned char has_effects;
} Shot;

struct Object {
    Matrix matrix;
    char pad_40[0x18];
    Shot *data;
    char pad_5C[8];
    unsigned int flags;
};

typedef struct {
    char pad_00[0x24];
    unsigned int id;
    char pad_28[0x1C];
} Entry;

typedef struct {
    char pad_00[0x34];
    Entry *entries;
    unsigned int count;
} Table;

extern Table *D_0021B090;
extern Matrix D_0022CAC0;
extern const unsigned int D_002314E4;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern int func_0258A0(int weapon, int slot);
extern Object *func_07E6D8(Entry *entry, unsigned int id, Matrix *matrix, int flags);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * 4.656612873077393e-10f);
}

static inline void RandomDirection(Vec3 *out)
{
    float angle;
    float cosine;
    float sine;
    float radial;

    out->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.925836239953128e-09f - 3.1415927410125732f;
    cosine = cosf(angle);
    sine = Sqrt(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    radial = Sqrt(1.0f - out->z * out->z);
    out->x = cosine * radial;
    out->y = sine * radial;
}

static inline void Copy(Vec4 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void SetLength(Vec4 *v, float length)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float k;

    if (square < 2.384185791015625e-07f)
        return;
    square = Sqrt(square);
    k = length / square;
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline void Scale(Vec3 *out, float k, const Vec3 *in)
{
    out->x = k * in->x;
    out->y = k * in->y;
    out->z = k * in->z;
}

static inline void Multiply(Vec3 *out, const Vec3 *in, float k)
{
    out->x = in->x * k;
    out->y = in->y * k;
    out->z = in->z * k;
}

static inline Entry *FindEntry(unsigned int id)
{
    Table *table = D_0021B090;
    unsigned int i;

    for (i = 0; i < table->count; i++) {
        if (table->entries[i].id == id)
            return &table->entries[i];
    }
    return 0;
}

static inline Object *Create(unsigned int id, unsigned int key, Matrix *matrix, int flags)
{
    Entry *entry = FindEntry(id);

    if (entry == 0)
        return 0;
    return func_07E6D8(entry, key, matrix, flags);
}

static inline void InitNode(Node *node, Object *object, unsigned char kind)
{
    node->object = object;
    node->kind = kind;
    node->previous = 0;
    node->next = 0;
}

Object *func_146CB8(Player *owner, Matrix *base, Vec3 *position, Vec3 *direction, float speed)
{
    unsigned int level = func_0258A0(6, owner->slot);
    unsigned int key = 0xFF0716F3;
    Object *object;
    Shot *shot;
    unsigned int i;

    if (level >= 3)
        key = 0x4143F293;
    object = Create(0xFF0716F3, key, &D_0022CAC0, 0xFF);
    if (object == 0)
        return 0;
    shot = object->data;
    object->matrix.right.w = 0.0f;
    object->matrix.up.w = 0.0f;
    object->matrix.forward.w = 0.0f;
    object->matrix.position.w = 1.0f;
    shot->owner = owner;
    Copy(&object->matrix.forward, direction);
    Cross(&object->matrix.right, &base->up, &object->matrix.forward);
    object->matrix.right.w = 0.0f;
    SetLength(&object->matrix.right, 1.0f);
    Cross(&object->matrix.up, &object->matrix.forward, &object->matrix.right);
    object->matrix.up.w = 0.0f;
    Copy(&object->matrix.position, position);
    Scale(&shot->velocity, speed, direction);
    Multiply(&shot->gravity, (Vec3 *)&base->up, -(0.01111111231148243f * STEP * STEP));
    RandomDirection(&shot->axis);
    shot->spin = RandomRange((0.10471976548433304f * STEP), (0.20943953096866608f * STEP));
    shot->alpha = 255.0f;
    shot->scale = 0.25f;
    shot->hits = 0;
    shot->state = 0;
    shot->bounces = 0;
    shot->age = 0;
    shot->attached = 0;
    shot->count = 0;
    shot->has_effects = 0;
    shot->timer = 0.0f;
    shot->glow = 0.0f;
    shot->level = level;
    for (i = 0; i < D_002314E4; i++)
        shot->effects[i] = 0;
    SetLength(&object->matrix.up, shot->scale);
    SetLength(&object->matrix.forward, shot->scale);
    SetLength(&object->matrix.right, shot->scale);
    object->flags |= 0x5420;
    InitNode(&shot->node, object, 2);
    return object;
}
