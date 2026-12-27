/* RAC5 role
 * Symbol: func_17BF40
 * Name: FireHomingProjectile
 * Kind: descriptive
 * Subsystem: Weapons / Projectiles
 * Confidence: medium
 * Behavior: Creates a projectile at a point for its owner. When the target
 *   lies inside a cone in front of the player and the launcher has not marked
 *   a target yet, the projectile flies straight at the target, homes on it,
 *   and a marker object is created on the target. Otherwise it flies along the
 *   given ground heading raised by the given angle. In both cases it stores
 *   the owner, the target, a sideways axis and a step, sets its color and
 *   life, and plays the launch sound. It does nothing when the projectile
 *   class is not loaded.
 * Evidence: func_079BE0 creates an object from a class found by signature in
 *   the table at D_001F5E10. The forward axis of the matrix at D_00220E40 is
 *   compared with the direction to the target against the cosine D_003829A8.
 *   func_07E070 plays the sound D_001F764C at the object. That D_00220E40 is
 *   the player or camera matrix is inferred from its other uses, and the names
 *   of the two classes are not known.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x17D398
 */

/* LEVEL_05.REL:0x17D398 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, z;
} Vec2;

typedef struct {
    Vec3 right;
    float pad0C;
    Vec3 up;
    float pad1C;
    Vec3 forward;
    float pad2C;
    Vec3 position;
    float pad3C;
} Matrix;

typedef struct {
    char pad00[0x24];
    unsigned int signature;
    char pad28[0x1C];
} MobyClass;

typedef struct {
    char pad00[0x34];
    MobyClass *classes;
    unsigned int count;
} ClassTable;

typedef struct {
    char pad00[0x14];
    float values[4];
} Sound;

typedef struct {
    char pad00[0x46];
    unsigned char flags;
} Launcher;

typedef struct {
    Launcher *launcher;
    char pad04[0x10];
    float scale;
    char pad18[5];
    unsigned char active;
} Params;

typedef struct {
    Vec3 side;
    Vec3 direction;
    float step;
    float progress;
    struct Moby *marker;
    struct Moby *owner;
    struct Moby *target;
    float travelled;
    unsigned char homing;
} Shot;

typedef struct Moby {
    Matrix matrix;
    char pad40[0x14];
    Params *params;
    Shot *data;
    char pad5C[8];
    unsigned int flags;
    unsigned int color;
    unsigned int color2;
    float distance;
    unsigned short frames;
} Moby;

extern struct {
    ClassTable *table;
} D_001F5E10;
extern struct {
    Sound *sound;
} D_001F764C;
extern Matrix D_00220E40;
extern float D_003829A8;

extern float sqrtf(float x);
extern float sinf(float x);
extern float cosf(float x);
extern Moby *func_079BE0(MobyClass *mobyClass, unsigned int signature, Moby *parent, int alpha);
extern void func_07E070(Moby *moby, Sound *sound, void *handle, int loop, int a, int b, int priority, int c,
                        float f0, float f1, float f2, float f3);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Copy(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Subtract(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(Vec3 *out, float k, Vec3 *in)
{
    out->x = k * in->x;
    out->y = k * in->y;
    out->z = k * in->z;
}

static __inline__ float Length(Vec3 *v)
{
    return Sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ float Normalize(Vec3 *out, Vec3 *in)
{
    float length = Length(in);

    Scale(out, 1.0f / length, in);
    return length;
}

static __inline__ float SetHeading(Vec2 *out, Vec3 *v, float wanted)
{
    float square = v->x * v->x + v->z * v->z;
    float length;

    if (square < 2.384185791015625e-07f)
        return 0.0f;
    length = Sqrt(square);
    square = wanted / length;
    out->x = square * v->x;
    out->z = square * v->z;
    return length;
}

static __inline__ MobyClass *FindClass(unsigned int signature)
{
    unsigned int i;

    for (i = 0; i < D_001F5E10.table->count; i++) {
        if (D_001F5E10.table->classes[i].signature == signature)
            return &D_001F5E10.table->classes[i];
    }
    return 0;
}

static __inline__ Moby *Spawn(unsigned int signature, Moby *parent)
{
    MobyClass *mobyClass = FindClass(signature);

    if (mobyClass == 0)
        return 0;
    return func_079BE0(mobyClass, signature, parent, 0xFF);
}

void func_17BF40(float angle, Moby *owner, Vec3 *position, Vec2 *heading, Moby *target)
{
    Moby *moby = Spawn(0x9F59DC34, owner);
    Shot *shot;
    Launcher *launcher;
    Vec3 offset;
    Vec2 toTarget;
    Sound *sound;
    float distance;

    if (moby == 0)
        return;

    shot = moby->data;
    Copy(&moby->matrix.position, position);
    Subtract(&offset, &target->matrix.position, position);
    distance = SetHeading(&toTarget, &offset, 1.0f);
    launcher = owner->params->launcher;
    if (toTarget.x * D_00220E40.forward.x + toTarget.z * D_00220E40.forward.z >= D_003829A8 && !(launcher->flags & 1)) {
        Moby *marker;
        Params *params;

        distance = Normalize(&shot->direction, &offset);
        moby->distance = distance;
        shot->homing = 1;
        shot->travelled = 0.0f;
        moby->color = 0xFFFFFFFF;
        moby->flags |= 0x40;
        marker = Spawn(0x40E26853, target);
        params = marker->params;
        marker->flags |= 0x470;
        marker->color = 0x00FFFFFF;
        marker->color2 = 0xFF00FFFF;
        params->active = 1;
        params->scale = 4.5f;
        launcher->flags |= 1;
        shot->marker = marker;
    } else {
        float level;

        shot->direction.y = sinf(angle);
        level = cosf(angle);
        shot->direction.x = level * heading->x;
        shot->direction.z = level * heading->z;
        shot->homing = 0;
    }
    Set(&shot->side, heading->z, 0.0f, -heading->x);
    shot->owner = owner;
    shot->target = target;
    shot->step = (0.16666667f * STEP);
    shot->progress = 0.0f;
    moby->frames = 0xFFF7;

    sound = D_001F764C.sound;
    if (sound)
        func_07E070(moby, sound, 0, 0, 0, 0, 0, 1, sound->values[0], sound->values[1], sound->values[2], sound->values[3]);
}
