/* RAC5 role
 * Symbol: func_1319C8
 * Name: SpawnSpinningShot
 * Kind: inferred
 * Subsystem: Weapons / Projectile spawn
 * Confidence: medium
 * Behavior: Creates a shot at a point, facing a direction at three quarter
 *   size. The class key depends on the upgrade level of the owner's weapon:
 *   levels of 3 and more use a second key. It stores the owner, the level, the
 *   velocity (direction times speed), a random unit axis, a random spin rate
 *   between 0.6 and 0.72, the frame number and the start position in the data
 *   of the shot. It returns the shot, or 0 when the class is missing or no
 *   object is free. The second and the last argument are not read.
 * Evidence: func_024270 gives the level for the player number of the owner,
 *   D_001F5E10 is the class table that is searched for the key, and
 *   func_079BE0 creates the object from class, key and matrix. The weapon and
 *   the use of the drag and interval fields are not established.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x132C80
 */

/* LEVEL_05.REL:0x132C80 */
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
    char pad00[0x24];
    unsigned int key;
    char pad28[0x1C];
} Class;

typedef struct {
    char pad00[0x34];
    Class *classes;
    unsigned int count;
} ObjectPool;

typedef struct {
    Matrix matrix;
    char pad40[0xB8];
    int player;
} Owner;

typedef struct {
    Owner *owner;
    float spin;
    float drag;
    float lifetime;
    Vec4 velocity;
    Vec4 axis;
    Vec4 previous;
    float speed;
    float interval;
    int level;
    float startFrame;
    int hits;
    int state;
} ShotData;

typedef struct {
    Matrix matrix;
    char pad40[5];
    unsigned char state;
    char pad46[0x12];
    ShotData *data;
} Shot;

extern ObjectPool *D_001F5E10;
extern struct {
    unsigned int count;
} D_001E3338;

extern int rand(void);
extern float sqrtf(float x);
extern int func_024270(int slot, int player);
extern Shot *func_079BE0(Class *cls, unsigned int key, Matrix *matrix, int flags);

static __inline__ void Copy(Vec4 *d, const Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static __inline__ void ScaleBy(Vec4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void Cross(Vec4 *d, const Vec4 *a, const Vec4 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 2.3841858e-07f)
        return;
    scale = 1.0f / Sqrt(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void CompleteBasis(Matrix *m, const Vec4 *up)
{
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ void SetAffine(Matrix *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
}

static __inline__ float RandomRange(float low, float span)
{
    return (float)rand() * 4.656612873077393e-10f * span + low;
}

static __inline__ Class *FindClass(unsigned int key)
{
    unsigned int i;

    for (i = 0; i < D_001F5E10->count; i++) {
        if (D_001F5E10->classes[i].key == key)
            return &D_001F5E10->classes[i];
    }
    return 0;
}

static __inline__ Shot *Create(unsigned int classKey, unsigned int key, Matrix *matrix)
{
    Class *cls = FindClass(classKey);

    if (cls == 0)
        return 0;
    return func_079BE0(cls, key, matrix, 0xFF);
}

Shot *func_1319C8(Owner *owner, void *source, const Vec4 *origin, const Vec4 *direction, float speed, float scale)
{
    unsigned int key = 0xE70C9C6C;
    unsigned int level = func_024270(4, owner->player);
    Matrix matrix;
    Shot *shot;
    ShotData *data;

    if (level >= 3)
        key = 0x840B3C8D;
    Copy(&matrix.forward, direction);
    Normalize(&matrix.forward);
    CompleteBasis(&matrix, &owner->matrix.up);
    Copy(&matrix.position, origin);
    SetAffine(&matrix);
    ScaleBy(&matrix.forward, 0.75f);
    ScaleBy(&matrix.up, 0.75f);
    ScaleBy(&matrix.right, 0.75f);
    shot = Create(0xE70C9C6C, key, &matrix);
    if (shot == 0)
        return 0;
    data = shot->data;
    data->owner = owner;
    data->lifetime = 1.0000199f;
    data->velocity.x = direction->x * speed;
    data->velocity.y = direction->y * speed;
    data->velocity.z = direction->z * speed;
    data->velocity.w = direction->w;
    data->speed = speed;
    data->level = level;
    data->state = 0;
    data->drag = (0.002f * STEP * STEP);
    data->axis.x = RandomRange(0.01f, 0.99f);
    data->axis.y = RandomRange(0.01f, 0.99f);
    data->axis.z = RandomRange(0.01f, 0.99f);
    Normalize(&data->axis);
    data->spin = RandomRange((0.5f * STEP), (0.6f * 30.0f / 25.0f) - (0.5f * STEP));
    data->interval = 0.083335f;
    data->hits = 0;
    data->startFrame = D_001E3338.count;
    shot->state = 0;
    shot->matrix.forward.w = shot->matrix.right.w = shot->matrix.up.w = 0.0f;
    shot->matrix.position.w = 1.0f;
    Copy(&data->previous, &shot->matrix.position);
    return shot;
}
