/* RAC5 role
 * Symbol: func_1A68C8
 * Name: ActivateMungoShockwave
 * Kind: descriptive
 * Subsystem: Moby classes / MungoShockwave
 * Confidence: high
 * Behavior: Activate callback of a shock wave. It sets the scale in its
 *   parameters to one, clears the progress, and emits a ring of 48 directions
 *   around a point 0.3 above the object. For every direction it emits two
 *   sparks that move outward, one from a slightly random position and one from
 *   the center, and for every fourth direction it also creates a beam between
 *   two points of the ring and gives it an update function, its velocity and
 *   the center. It returns 1.
 * Evidence: The function is the activate slot of the MungoShockwave class.
 *   func_0E4A30 is the spark emitter used by other effects and func_0E31E8
 *   creates a beam between two points; func_1A6608 is stored as the update
 *   function of the beam. The table D_0023FE18 is read as 48 pairs of ground
 *   directions. The meaning of the emitter's integer arguments is not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1A68C8; one complete USA placement
 */

/* LEVEL_03.REL:0x1A68C8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float x, z;
} Vec2;

typedef struct {
    float scale;
} Params;

typedef struct {
    char pad00[0x30];
    Vec4 position;
    char pad40[0x14];
    Params *params;
    char pad58[0x18];
    float progress;
} Moby;

typedef struct {
    Vec3 drift;
    short life;
    char pad0E[2];
    float fadeStep[2];
    float fade[2];
    Vec3 velocity;
    unsigned int colorA;
    Vec3 center;
    unsigned int colorB;
} Motion;

typedef struct Beam {
    void (*update)(struct Beam *beam);
    char pad04[0x2C];
    Motion motion;
} Beam;

extern const Vec2 D_0023FE18[48];
extern const float D_003B2050;

extern int rand(void);
extern void *rel_memset(void *p, int c, unsigned int n) __asm__("memset");
extern void func_0E4A30(int kind, Vec4 *position, Vec4 *velocity, float life, float rotation, float width, float height,
                        float spin, float f5, unsigned int color, float alpha, int a, int b, float f7, int c, int d, int e,
                        unsigned int mask);
extern Beam *func_0E31E8(unsigned char group, Vec4 *from, Vec4 *to, Vec4 *drift, unsigned int colorA, unsigned int colorB,
                         unsigned char fadeA, unsigned char fadeB, float width, float life, int count, int kind,
                         unsigned char flag, unsigned char first);
extern void func_1A6608(Beam *beam);

static __inline__ float RandomFloat(float limit)
{
    return (float)rand() * 4.656612873077393e-10f * limit;
}

static __inline__ void CopyVec4(Vec4 *out, Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void SetVelocity(Vec4 *out, const Vec2 *heading)
{
    out->x = heading->x * 0.055000003f;
    out->z = heading->z * 0.055000003f;
}

static __inline__ void EmitSpark(int kind, Vec4 *position, Vec4 *velocity, float life, float rotation, float width,
                                 float height, float spin, float f5, unsigned int color, float alpha, int a, int b,
                                 float f7, int c, int d, int e, unsigned int mask)
{
    func_0E4A30(kind, position, velocity, life, rotation, width, height, spin, f5, color, alpha, a, b, f7, c, d, e, mask);
}

int func_1A68C8(Moby *moby)
{
    Vec4 center;
    Vec4 position;
    Vec4 velocity;
    Vec4 from;
    Vec4 to;
    float speed;
    float progress;
    unsigned int i;

    moby->params->scale = 1.0f;
    moby->progress = 0.0f;
    progress = moby->progress;
    CopyVec4(&center, &moby->position);
    center.y += 0.3f;
    for (i = 0; i < 48; i++) {
        Vec4 *start = &position;
        int odd;
        int first;
        int second;
        float life;

        position.x = center.x + RandomFloat(0.3f);
        position.y = center.y + RandomFloat(0.3f);
        position.z = center.z + RandomFloat(0.3f);
        speed = (RandomFloat(0.3f) + progress - 0.15f) * 0.033333335f * 60.0f;
        rel_memset(&velocity, 0, sizeof(velocity));
        SetVelocity(&velocity, &D_0023FE18[i]);
        odd = i & 1;
        life = odd ? 0.5f : 0.35f;
        first = odd ? 3 : 1;
        second = odd ? 11 : 10;
        EmitSpark(odd, start, &velocity, life, 0.0f, 75.0f, 1.0f, speed, 0.02f, 0xFF4080FF, D_003B2050,
                  first, second, 0.0f, 1, 0, 0, 0xFFFFFFFF);
        EmitSpark(0, &center, &velocity, 0.3f, 0.0f, 75.0f, 1.0f, -speed, 0.02f, 0xFF4080FF, D_003B2050, 1, 11, 0.0f, 1, 0,
                  0, 0xFFFFFFFF);
        if (i % 4 == 0) {
            unsigned int next = (i + 4) % 48;
            Beam *beam;

            from.x = center.x + D_0023FE18[i].x;
            from.y = center.y;
            from.z = center.z + D_0023FE18[i].z;
            to.x = center.x + D_0023FE18[next].x;
            to.y = center.y;
            to.z = center.z + D_0023FE18[next].z;
            beam = func_0E31E8(0, &from, &to, &velocity, 0xFF4080FF, 0xFF4080FF, 0, 0, 0.6f, 75.0f, 1, 12, 0, 0);
            if (beam) {
                Motion *motion = &beam->motion;

                beam->update = func_1A6608;
                SetVelocity(&velocity, &D_0023FE18[next]);
                motion->velocity.x = velocity.x;
                motion->velocity.y = velocity.y;
                motion->velocity.z = velocity.z;
                motion->center.x = center.x;
                motion->center.y = center.y;
                motion->center.z = center.z;
            }
        }
    }
    return 1;
}
