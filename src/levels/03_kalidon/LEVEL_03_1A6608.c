/* RAC5 role
 * Symbol: func_1A6608
 * Name: UpdateShockwaveBeam
 * Kind: descriptive
 * Subsystem: Moby classes / MungoShockwave
 * Confidence: high
 * Behavior: Update of one beam of the shock wave ring. Every fourth frame it
 *   leaves a gray spark at its first end. It counts the life down and releases
 *   the beam at zero. Otherwise it slows the speeds of both ends by a common
 *   factor, moves the ends on the ground and fades the opacity of each color
 *   that has a fade step, never below zero.
 * Evidence: The activate function of the MungoShockwave class installs it as
 *   the update of the beams it creates. func_0E4A30 emits a line particle,
 *   func_203908 converts an opacity to an integer, func_0975C8 releases a
 *   particle and D_003B2050 is the slowing factor.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1A6608; one complete USA placement
 */

/* LEVEL_03.REL:0x1A6608 */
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
    Vec3 drift;
    short life;
    char pad0E[2];
    float fadeStepA;
    float fadeStepB;
    float fadeA;
    float fadeB;
    Vec3 velocity;
    unsigned int colorA;
    Vec3 center;
    unsigned int colorB;
} Motion;

typedef struct Beam Beam;

struct Beam {
    void (*update)(Beam *beam);
    char pad04[4];
    unsigned int colorA;
    Vec3 from;
    char pad18[4];
    unsigned int colorB;
    Vec3 to;
    char pad2C[4];
    Motion motion;
};

struct ActiveParticle {
    Beam *record;
};

extern struct ActiveParticle D_0020EA18;
extern const float D_003B2050;

extern void *rel_memset(void *p, int value, unsigned int size) __asm__("memset");
extern void func_0975C8(Beam *beam);
extern void func_0E4A30(int blend, const Vec4 *position, const Vec4 *velocity, float size, float growth, float life, float fade,
                        float turn, float spin, unsigned int color, float alpha, int layer, int texture, float rate, int a, int b,
                        int kind, unsigned int tint);
extern int func_203908(float value);

static inline void Release(Beam *beam)
{
    if (beam != 0) {
        if (beam == D_0020EA18.record)
            D_0020EA18.record = 0;
        else
            func_0975C8(beam);
    }
}

static inline void ScaleXZ(Vec3 *v, float scale)
{
    v->x *= scale;
    v->z *= scale;
}

static inline void AddXZ(Vec3 *v, const Vec3 *delta)
{
    v->x += delta->x;
    v->z += delta->z;
}

static inline void ClampToZero(float *value)
{
    if (*value < 0.0f)
        *value = 0.0f;
}

static inline void EmitSpark(int kind, const Vec4 *position, const Vec4 *velocity, float size, float growth, float life, float fade,
                             float turn, float spin, unsigned int color, float alpha, int layer, int texture, float rate, int a,
                             int b, int c, unsigned int tint)
{
    func_0E4A30(kind, position, velocity, size, growth, life, fade, turn, spin, color, alpha, layer, texture, rate, a, b, c, tint);
}

void func_1A6608(Beam *beam)
{
    Motion *motion = &beam->motion;

    int life = motion->life;

    if (life % 4 == 0) {
        Vec4 position;
        Vec4 vector;

        rel_memset(&vector, 0, sizeof(vector));
        vector.x = beam->from.x;
        vector.y = beam->from.y;
        vector.z = beam->from.z;
        position = vector;
        rel_memset(&vector, 0, sizeof(vector));
        vector.y = 0.04f;
        EmitSpark(1, &position, &vector, 0.3f, 0.0f, 30.000597f, 20.000399f, 0.02f, 0.01f, 0xA0202020, 1.0f, 3, 11, 0.0f, 1, 1, 0,
                    0xFFFFFFFF);
    }
    motion->life--;
    if (motion->life <= 0.0f) {
        Release(beam);
        return;
    }
    ScaleXZ(&motion->drift, D_003B2050);
    ScaleXZ(&motion->velocity, D_003B2050);
    AddXZ(&beam->from, &motion->drift);
    AddXZ(&beam->to, &motion->velocity);
    if (motion->fadeStepA != 0.0f) {
        motion->fadeA -= motion->fadeStepA;
        ClampToZero(&motion->fadeA);
        beam->colorA = (func_203908(motion->fadeA) << 24) | motion->colorA;
    }
    if (motion->fadeStepB != 0.0f) {
        motion->fadeB -= motion->fadeStepB;
        if (motion->fadeB < 0.0f)
            motion->fadeB = 0.0f;
        beam->colorB = (func_203908(motion->fadeB) << 24) | motion->colorB;
    }
}
