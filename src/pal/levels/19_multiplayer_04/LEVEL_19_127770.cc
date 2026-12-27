/* RAC5 role
 * Symbol: func_127770
 * Name: UpdateAcidDrop
 * Kind: descriptive
 * Subsystem: Weapons / Acid bomb
 * Confidence: medium
 * Behavior: Per-frame update of the drops that an acid splash throws. It
 *   moves the particle and tests the way it made against the world. On a hit
 *   it chooses the color set from the drop color, builds a tangent of the hit
 *   surface and places a decal there, unless the hit object forbids it. On
 *   ground that is flat enough it emits, for each of the two views, two
 *   streaks with random place, size and life along the sum and the difference
 *   of the surface normal and the camera axis. It then sets the hit flag of
 *   the bomb that owns the drop and releases the particle.
 * Evidence: Set as update function of the first and last streak by
 *   DrawAcidSplash (LEVEL_16:0x127768), which also stores the actor at 0x5C.
 *   The callees are the accepted particle update func_0D3C70, the line test
 *   func_01E550, PlaceDecalAtHit func_18E8E8, CAMERA_SetCurrentCamera,
 *   SpawnLineParticle func_0D3B68 and PAR_UnitDestroy. The three words
 *   compared with the color are the second colors of the pairs at D_001D1B78
 *   that the splash uses for the upgraded weapon.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x1289B8
 */

/* LEVEL_19.REL:0x1289B8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct ObjectClass {
    char pad00[0x3C];
    unsigned int flags;
} ObjectClass;

typedef struct ObjectInfo {
    char pad00[0x10];
    ObjectClass *object_class;
    char pad14[0x2B];
    unsigned char kind;
} ObjectInfo;

typedef struct Object {
    char pad00[0x40];
    ObjectInfo *info;
} Object;

typedef struct Contact {
    Vec3 normal;
    float pad0C;
    Object *object;
    int kind;
    int pad18[2];
} Contact;

typedef struct BombState {
    char pad00[0x50];
    int hit;
} BombState;

typedef struct Bomb {
    char pad00[0x58];
    BombState *state;
} Bomb;

typedef struct Motion {
    Vec3 velocity;
    float life;
    float fade_at;
    float spin_a;
    float spin_b;
    float growth;
    float gravity;
    float drag;
    float pad28;
    float fade_rate;
    short texture;
    char pad32[6];
    Bomb *bomb;
} Motion;

typedef struct Drop {
    void (*update)(struct Drop *drop);
    int pad04;
    unsigned int color;
    Vec3 position;
    float size;
    float width;
    float height;
    Motion motion;
} Drop;

struct ActiveParticle {
    void *record;
};

extern "C" {
extern struct ActiveParticle D_001A5548;
extern int D_001BE678;
extern const unsigned int D_001D1B78[2];
extern const unsigned int D_001D1B80[2];
extern const unsigned int D_001D1B88[2];

extern int rand(void);
extern float sqrtf(float x);
extern float fabsf(float x);
extern void *memset(void *out, int value, unsigned int size);
extern void func_000BF0(int view);
extern Vec4 *func_000DD0(void);
extern int func_01E550(float *output, Contact *contact, const Vec3 *origin, const Vec3 *direction, float distance, unsigned int filter_mask, unsigned int filter_value, unsigned int reject_flags);
extern void func_088860(Drop *drop);
extern void func_0D3B68(int group, const Vec4 *position, const Vec4 *velocity, unsigned int color, float life, float grow, float start, float end, float fade_in, float fade_out, float a, int blend, int kind, float b, int count, int first, int c, unsigned int views);
extern int func_0D3C70(Drop *drop);
extern void func_0D3E60(Drop *drop);
extern void func_18E8E8(int decals, const Vec3 *position, const Vec3 *direction, Contact *contact, unsigned int column, unsigned int row);
void func_127770(Drop *drop);
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Random01(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + Random01() * range;
}

static __inline__ float RandomSpan(float range)
{
    return Random01() * range;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *v, float k)
{
    out->x = v->x * k;
    out->y = v->y * k;
    out->z = v->z * k;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (square < 2.384185791015625e-07f)
        return 0.0f;
    length = Sqrt(square);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

#define DESTROY(drop) \
    { \
        if (drop) { \
            if ((drop) == D_001A5548.record) \
                D_001A5548.record = 0; \
            else \
                func_088860(drop); \
        } \
        (drop) = 0; \
    }

static __inline__ int RandomBelow(int count)
{
    return rand() % count;
}

static __inline__ void Scatter(Vec4 *out, const Vec3 *center)
{
    out->x = center->x + RandomSpan(0.5f) - 0.25f;
    out->y = center->y - RandomSpan(0.5f);
    out->z = center->z + RandomSpan(0.5f) - 0.25f;
}

static __inline__ void Streak(const Vec4 *position, const Vec4 *velocity, unsigned int color, float life, float grow, float start, float end, float turn, float spin, unsigned int views)
{
    func_0D3B68(1, position, velocity, color, life, grow, start, end, turn, spin, 1.0f, 1, 8, 0.0f, 1, 0, 0, views);
}

void func_127770(Drop *drop)
{
    Motion *motion = &drop->motion;
    Vec3 previous = (Vec3){drop->position.x, drop->position.y, drop->position.z};

    if (!func_0D3C70(drop))
        return;
    {
        Vec3 direction;
        Contact contact;
        Vec3 hit;
        Vec3 other;
        Vec3 tangent;
        float distance;
        float length;
        unsigned int color;
        int upgraded;

        contact.kind = 0;
        Subtract(&direction, &drop->position, &previous);
        length = Normalize(&direction);
        if (!func_01E550(&distance, &contact, &drop->position, &direction, length, 0x28, 0, 0))
            return;
        if (contact.kind == 2) {
            ObjectInfo *info = contact.object->info;

            if (info->object_class->flags & 0x400)
                return;
            if (info->kind != 4 && info->kind != 6)
                return;
        }
        color = drop->color & 0xFFFFFF;
        upgraded = 0;
        if (color == (D_001D1B78[1] & 0xFFFFFF) || color == (D_001D1B80[1] & 0xFFFFFF) || color == (D_001D1B88[1] & 0xFFFFFF))
            upgraded = 1;
        AddScaled(&hit, &drop->position, &direction, distance);
        AddScaled(&hit, &hit, &contact.normal, 0.1f);
        other.x = contact.normal.x + 0.333f;
        other.y = contact.normal.y + 0.333f;
        other.z = contact.normal.z + 0.333f;
        Cross(&tangent, &other, &contact.normal);
        Normalize(&tangent);
        Scale(&motion->velocity, &contact.normal, -(0.10000001f * STEP));
        if (contact.kind) {
            unsigned int column;
            float up = fabsf(contact.normal.y);

            if (0.9f < up)
                column = 2;
            else if (up < 0.1f)
                column = 2;
            else
                column = motion->texture == 8;
            func_18E8E8(D_001BE678, &hit, &tangent, &contact, column, upgraded);
        }
        motion->life = 25.0004978f;
        motion->fade_at = 12.5002489f;
        motion->gravity = 0.0f;
        drop->update = func_0D3E60;
        if (0.7f < contact.normal.y) {
            unsigned int view;

            for (view = 0; view < 2; view++) {
                float side;
                float spread;
                float lift;
                Vec4 *right;
                Vec4 start;
                Vec4 velocity;

                func_000BF0(view);
                right = func_000DD0();
                Scatter(&start, &hit);
                start.w = 1.0f;
                side = 1.0f;
                if (!RandomBelow(2))
                    side = -1.0f;
                const Vec4 *at = &start;
                const Vec4 *along = &velocity;
                spread = RandomFloat(0.01f, 0.04f);
                lift = RandomFloat(0.0f, 0.075f);
                velocity.x = (contact.normal.x + right->x) * spread;
                velocity.y = (contact.normal.y + right->y) * lift;
                velocity.z = (contact.normal.z + right->z) * spread;
                velocity.w = 0.0f;

                Streak(at, along, drop->color, RandomFloat(0.02f, 0.5f), (0.0025f * STEP * STEP), (80.0015945f / STEP), (5.00009966f / STEP), side * (0.0300000012f * STEP), 0.0120000001f, 1 << view);
                Scatter(&start, &hit);
                velocity.x = (contact.normal.x - right->x) * spread;
                velocity.y = (contact.normal.y - right->y) * lift;
                velocity.z = (contact.normal.z - right->z) * spread;
                Streak(at, along, drop->color, RandomFloat(0.02f, 0.5f), (0.0025f * STEP * STEP), (80.0015945f / STEP), (5.00009966f / STEP), side * (0.0300000012f * STEP), 0.0120000001f, 1 << view);
            }
        }
        if (motion->bomb) {
            BombState *state = motion->bomb->state;

            if (!state->hit)
                state->hit = 1;
        }
        DESTROY(drop);
    }
}
