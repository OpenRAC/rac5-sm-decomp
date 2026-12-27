/* RAC5 role
 * Symbol: func_127748
 * Name: CreateSpinningShot
 * Kind: inferred
 * Subsystem: Weapons / Projectile
 * Confidence: medium
 * Behavior: Creates a flying shot for a player. The model depends on the
 *   level of gadget 6; the matrix is built from the direction and the up row
 *   of the source, the position is copied, and the state gets the velocity
 *   (direction times speed), a gravity along the source up row, a random spin
 *   axis and spin speed, a size of 0.25 and cleared counters and target slots.
 *   The object is scaled to that size, its flags are set and its contact
 *   record points back to it. Returns the object, or 0 when the model is not
 *   loaded.
 * Evidence: The class record comes from the registry D_001B5D20 and
 *   func_06EEF8 creates the object; func_022270 with 6 and the player index
 *   gives the level; D_001D23F4 is the number of target slots. The name of the
 *   gadget is not in the data.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x1289A0
 */

/* LEVEL_18.REL:0x1289A0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
} Matrix;

typedef struct {
    char pad00[0x24];
    unsigned int id;
    char pad28[0x1C];
} Entry;

typedef struct {
    char pad00[0x34];
    Entry *entries;
    unsigned int count;
} Registry;

typedef struct Obj Obj;

typedef struct {
    int part;
    char pad04[0xA];
    unsigned char kind;
    char pad0F;
    Obj *object;
    int flags;
} Contact;

typedef struct {
    char pad000[0xF8];
    int index;
} Player;

typedef struct {
    Player *player;
    Contact contact;
    Vec3 gravity;
    int bounces;
    Vec3 axis;
    int time;
    Vec3 velocity;
    float spin;
    float alpha;
    int fade;
    float size;
    int target_count;
    int targets[8];
    int target;
    float phase;
    float height;
    int level;
    unsigned char hit;
    unsigned char done;
} State;

struct Obj {
    Matrix matrix;
    char pad40[0x18];
    State *state;
    char pad5C[8];
    unsigned int flags;
};

extern Registry *D_001B5D20;
extern Matrix D_001CE200;
extern const unsigned int D_001D23F4;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern int func_022270(int gadget, int index);
extern Obj *func_06EEF8(Entry *entry, unsigned int id, Matrix *matrix, int slot);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline Entry *FindEntry(unsigned int id)
{
    Registry *registry = D_001B5D20;
    unsigned int i;

    for (i = 0; i < registry->count; i++) {
        if (registry->entries[i].id == id)
            return &registry->entries[i];
    }
    return 0;
}

static inline Obj *Create(unsigned int class_id, unsigned int id, Matrix *matrix)
{
    Entry *entry = FindEntry(class_id);

    if (entry == 0)
        return 0;
    return func_06EEF8(entry, id, matrix, 0xFF);
}

static inline unsigned int ShotId(unsigned char basic)
{
    return !basic ? 0x4143F293 : 0xFF0716F3;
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
    float old;
    float scale;

    if (square < 2.384185791015625e-07f)
        return;
    old = Sqrt(square);
    scale = length / old;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline void Scale(Vec3 *out, float k, const Vec3 *v)
{
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static inline void Multiply(Vec3 *out, const Vec4 *v, float k)
{
    out->x = v->x * k;
    out->y = v->y * k;
    out->z = v->z * k;
}

static inline void RandomDirection(Vec3 *out)
{
    float angle, cosine, sine, radial;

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

static inline float RandomBetween(float low, float high)
{
    float span = high - low;

    return (float)rand() * 4.656612873077393e-10f * span + low;
}

static inline void SetScale(Obj *o, State *state)
{
    SetLength(&o->matrix.up, state->size);
    SetLength(&o->matrix.forward, state->size);
    SetLength(&o->matrix.right, state->size);
}

static inline void SetContact(Contact *contact, Obj *object)
{
    contact->kind = 2;
    contact->object = object;
    contact->flags = 0;
}

Obj *func_127748(Player *player, Matrix *source, Vec3 *position, Vec3 *direction, float speed)
{
    int level = func_022270(6, player->index);
    Obj *shot;
    State *state;
    unsigned int i;

    shot = Create(0xFF0716F3, ShotId((unsigned int)level < 2), &D_001CE200);
    if (shot == 0)
        return 0;
    state = shot->state;
    shot->matrix.right.w = 0.0f;
    shot->matrix.up.w = 0.0f;
    shot->matrix.forward.w = 0.0f;
    shot->matrix.pos.w = 1.0f;
    state->player = player;
    Copy(&shot->matrix.forward, direction);
    Cross(&shot->matrix.right, &source->up, &shot->matrix.forward);
    shot->matrix.right.w = 0.0f;
    SetLength(&shot->matrix.right, 1.0f);
    Cross(&shot->matrix.up, &shot->matrix.forward, &shot->matrix.right);
    shot->matrix.up.w = 0.0f;
    Copy(&shot->matrix.pos, position);
    Scale(&state->velocity, speed, direction);
    Multiply(&state->gravity, &source->up, -(0.01111111231148243f * STEP * STEP));
    RandomDirection(&state->axis);
    state->spin = RandomBetween((0.10471976548433304f * STEP), (0.20943953096866608f * STEP));
    state->alpha = 255.0f;
    state->size = 0.25f;
    state->bounces = 0;
    state->target_count = 0;
    state->time = 0;
    state->fade = 0;
    state->hit = 0;
    state->target = 0;
    state->done = 0;
    state->phase = 0.0f;
    state->height = 0.0f;
    state->level = level;
    for (i = 0; i < D_001D23F4; i++)
        state->targets[i] = 0;
    SetScale(shot, state);
    shot->flags |= 0x5420;
    SetContact(&state->contact, shot);
    state->contact.part = 0;
    return shot;
}
