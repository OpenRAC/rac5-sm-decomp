/* RAC5 role
 * Symbol: func_128B40
 * Name: UpdateAcidDrop
 * Kind: descriptive
 * Subsystem: Weapons / Acid bomb
 * Confidence: high
 * Behavior: Per-frame update of an acid drop that can touch the scenery. It
 *   moves the drop, casts a ray over the way it went and, on a hit that is not
 *   a creature or a protected object, leaves an acid stain, throws two small
 *   splashes from a floor, marks the bomb as having hit something and removes
 *   the drop.
 * Evidence: LEVEL_01_137D28 sets this function as the update of the drops
 *   that carry the bomb as owner; func_0D9568 moves the drop, func_01F0E8 is
 *   the ray cast also used by Acidbomb::update, func_1AE528 places a decal and
 *   func_0D9460 emits the splashes. The three colors compared with D_001EDEE0
 *   are those of the upgraded bomb.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x129DA0
 */

/* LEVEL_23.REL:0x129DA0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern "C" {
struct Vec3 {
    float x, y, z;
};

struct Vec4 {
    float x, y, z, w;
};

typedef struct {
    char pad_00[0x3C];
    unsigned int flags;
} Info;

typedef struct {
    char pad_00[0x10];
    Info *info;
    char pad_14[0x2B];
    unsigned char kind;
} Class;

typedef struct {
    char pad_00[0x40];
    Class *type;
} Object;

typedef struct {
    Vec3 normal;
    float w;
    Object *object;
    int kind;
    char pad_18[8];
} Contact;

typedef struct {
    char pad_00[0x50];
    int hit;
} BombData;

typedef struct {
    char pad_00[0x58];
    BombData *data;
} Bomb;

typedef struct {
    Vec3 velocity;
    float life;
    float fade_at;
    float spin_a;
    float spin_b;
    float growth;
    float gravity;
    float drag;
    char pad_28[8];
    short texture;
    char pad_32[6];
    Bomb *bomb;
} Motion;

typedef struct Drop {
    void (*update)(struct Drop *drop);
    int word_04;
    unsigned int color;
    Vec3 position;
    char pad_18[0xC];
    Motion motion;
} Drop;

typedef struct {
    Vec3 right;
} Camera;

struct ActiveParticle {
    void *record;
};

extern ActiveParticle D_001C9798;
extern void *D_001DA4E0;
extern const unsigned int D_001EDEE0[2];
extern const unsigned int D_001EDEE8[2];
extern const unsigned int D_001EDEF0[2];

extern int rand(void);
extern float sqrtf(float x);
extern float fabsf(float x);
extern void *memset(void *out, int value, unsigned int size);
extern void func_001000(int index);
extern Camera *func_0011D8(void);
extern int func_01F0E8(float *distance, Contact *contact, const Vec3 *end, const Vec3 *direction, float length, unsigned int mask, unsigned int value, unsigned int reject);
extern void func_08D1C8(void *drop);
extern void func_0D9460(int blend, const Vec4 *position, const Vec4 *velocity, float size, float growth, float life, float fade, float turn, float spin, unsigned int color, float alpha, int layer, int texture, float drag, int a, int b, int c, unsigned int tint);
extern int func_0D9568(Drop *drop);
extern void func_0D9758(Drop *drop);
extern void func_1AE528(void *pool, Vec3 *position, Vec3 *axis, Contact *contact, unsigned int column, unsigned int row);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float RandomScaled(float range)
{
    return (float)rand() * 4.656612873077393e-10f * range;
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return RandomScaled(range) + low;
}

static inline int OneIn(int count)
{
    return rand() % count == 0;
}

static inline void Scale(Vec3 *d, const Vec3 *v, float s)
{
    float x = v->x;
    float y = v->y;
    float z = v->z;

    x *= s;
    y *= s;
    z *= s;
    d->x = x;
    d->y = y;
    d->z = z;
}

static inline void Sub(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline void Cross(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    float x = a->y * b->z - a->z * b->y;
    float y = a->z * b->x - a->x * b->z;
    float z = a->x * b->y - a->y * b->x;

    d->x = x;
    d->y = y;
    d->z = z;
}

static inline void AddScaled(Vec3 *d, const Vec3 *a, const Vec3 *b, float s)
{
    d->x = a->x + b->x * s;
    d->y = a->y + b->y * s;
    d->z = a->z + b->z * s;
}

static inline float Normalize(Vec3 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (squared < 2.384185791015625e-07f) {
        return 0.0f;
    }
    float length = Sqrt(squared);
    float inverse = 1.0f / length;

    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
    return length;
}

static inline void ReleaseDrop(Drop *drop)
{
    if (drop == D_001C9798.record) {
        D_001C9798.record = 0;
    } else {
        func_08D1C8(drop);
    }
}

#define DELETE_DROP(drop) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it the code is 4 bytes shorter */ \
        if ((drop) != 0) { \
            ReleaseDrop(drop); \
            (drop) = 0; \
        } \
    } while (0)

static inline int SameColor(unsigned int a, unsigned int b)
{
    return (a & 0xFFFFFF) == (b & 0xFFFFFF);
}

static inline void Splash(Drop *drop, const Vec4 *start, const Vec4 *velocity, float turn, int index)
{
    func_0D9460(1, start, velocity, RandomRange(0.02f, 0.5f), (0.0025f * STEP * STEP), 66.668f, (5.0000996589660645f / STEP), turn * 0.036f, 0.012f, drop->color, 1.0f, 1, 8, 0.0f, 1, 0, 0, 1 << index);
}

void func_128B40(Drop *drop)
{
    Motion *motion = &drop->motion;
    Vec3 previous = { drop->position.x, drop->position.y, drop->position.z };

    if (!func_0D9568(drop)) {
        return;
    }

    Vec3 direction;
    Contact contact;
    Vec3 point;
    Vec3 axis;
    Vec3 side;
    Vec4 start;
    Vec4 velocity;
    float distance;
    int upgraded;
    unsigned int i;

    contact.kind = 0;
    Sub(&direction, &drop->position, &previous);
    float length = Normalize(&direction);

    if (!func_01F0E8(&distance, &contact, &drop->position, &direction, length, 0x28, 0, 0)) {
        return;
    }
    if (contact.kind == 2) {
        Class *type = contact.object->type;

        if (type->info->flags & 0x400) {
            return;
        }
        if (type->kind != 4 && type->kind != 6) {
            return;
        }
    }
    upgraded = 0;
    if (SameColor(drop->color, D_001EDEE0[1]) || SameColor(drop->color, D_001EDEE8[1]) || SameColor(drop->color, D_001EDEF0[1])) {
        upgraded = 1;
    }
    AddScaled(&point, &drop->position, &direction, distance);
    AddScaled(&point, &point, &contact.normal, 0.1f);
    axis.x = contact.normal.x + 0.333f;
    axis.y = contact.normal.y + 0.333f;
    axis.z = contact.normal.z + 0.333f;
    Cross(&side, &axis, &contact.normal);
    Normalize(&side);
    Scale(&motion->velocity, &contact.normal, -(0.10000000894069672f * STEP));
    if (contact.kind != 0) {
        float slope = fabsf(contact.normal.y);
        int column;

        if (slope > 0.9f || slope < 0.1f) {
            column = 2;
        } else {
            column = motion->texture == 8;
        }
        func_1AE528(D_001DA4E0, &point, &side, &contact, column, upgraded);
    }
    motion->life = 25.000498f;
    motion->fade_at = 12.500249f;
    motion->gravity = 0.0f;
    drop->update = func_0D9758;
    if (contact.normal.y > 0.7f) {
        for (i = 0; i < 1; i++) {
            Camera *camera;
            float turn;
            float speed;
            float lift;

            func_001000(i);
            camera = func_0011D8();
            start.x = point.x + RandomScaled(0.5f) - 0.25f;
            start.y = point.y - RandomScaled(0.5f);
            start.z = point.z + RandomScaled(0.5f) - 0.25f;
            start.w = 1.0f;
            turn = 1.0f;
            if (OneIn(2)) {
                turn = -1.0f;
            }
            speed = RandomRange(0.01f, 0.04f);
            lift = RandomRange(0.0f, 0.075f);
            velocity.x = (contact.normal.x + camera->right.x) * speed;
            velocity.y = (contact.normal.y + camera->right.y) * lift;
            velocity.z = (contact.normal.z + camera->right.z) * speed;
            velocity.w = 0.0f;
            Vec4 *position = &start;
            Vec4 *step = &velocity;
            Splash(drop, position, step, turn, i);
            start.x = point.x + RandomScaled(0.5f) - 0.25f;
            start.y = point.y - RandomScaled(0.5f);
            start.z = point.z + RandomScaled(0.5f) - 0.25f;
            velocity.x = (contact.normal.x - camera->right.x) * speed;
            velocity.y = (contact.normal.y - camera->right.y) * lift;
            velocity.z = (contact.normal.z - camera->right.z) * speed;
            Splash(drop, position, step, turn, i);
        }
    }
    if (motion->bomb != 0) {
        BombData *data = motion->bomb->data;

        if (data->hit == 0) {
            data->hit = 1;
        }
    }
    DELETE_DROP(drop);
}

}
