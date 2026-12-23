/* RAC5 role
 * Symbol: func_1A5ED0
 * Name: SpawnTracerEffect
 * Kind: inferred
 * Subsystem: Effects / Tracer
 * Confidence: medium
 * Behavior: Runs once while the armed byte of the actor's settings is set.
 *   It requests a beam unit, and only when that request returns zero it fills
 *   the beam record, takes the start point from joint 0 of the actor,
 *   normalizes the direction to the point of func_01A0E0, places the beam's
 *   end four units along it and then creates up to thirty particles along the
 *   same line with growing size and spacing. Finally it clears the armed byte.
 *   Returns nothing.
 * Evidence: func_0937F8 and func_0935B8 are the module's two effect
 *   allocations and func_07CE78 returns a joint position. The test for a zero
 *   beam is what the code does, although the following writes then go to
 *   address zero; this looks like an error in the original. The weapon or
 *   object this belongs to is unknown.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1A5ED0; one complete USA placement
 */

/* LEVEL_03.REL:0x1A5ED0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x64];
    unsigned char armed;
} Info;

typedef struct {
    char pad00[0x54];
    Info *info;
} Actor;

typedef struct Beam {
    void (*update)(struct Beam *beam);
    char pad04[4];
    unsigned int color;
    Vec3 start;
    float width;
    unsigned int end_color;
    Vec3 end;
    float end_width;
    int drawn;
} Beam;

typedef struct Particle {
    void (*update)(struct Particle *particle);
    char pad04[4];
    unsigned int color;
    Vec3 position;
    float size;
    char pad1C[8];
    int drawn;
} Particle;

typedef struct {
    char pad00[0x1C];
    unsigned short tracer;
} Textures;

extern Textures D_002B2C40;
extern float sqrtf(float value);
extern Beam *func_0937F8(int kind, int mode, int texture, int flag, int unused);
extern Particle *func_0935B8(int kind, int mode, int texture, int flag, int unused);
extern void func_07CE78(Actor *actor, Vec3 *out, int index);
extern Vec3 *func_01A0E0(void);
extern void func_1A61E8(Particle *particle);
extern void func_1A6238(Beam *beam);

static __inline__ float Sqrt(float value)
{
    return sqrtf(value);
}

static __inline__ void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.384185791015625e-07f)) {
        float length = Sqrt(square);
        float inverse = 1.0f / length;

        v->x *= inverse;
        v->y *= inverse;
        v->z *= inverse;
    }
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void PointAlong(Vec3 *out, const Vec3 *start, const Vec3 *direction, float distance)
{
    out->x = start->x + direction->x * distance;
    out->y = start->y + direction->y * distance;
    out->z = start->z + direction->z * distance;
}

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

void func_1A5ED0(Actor *actor)
{
    Info *info = actor->info;

    if (info->armed != 0) {
        Beam *beam = func_0937F8(3, 1, D_002B2C40.tracer, 0, 0);

        if (beam == 0) {
            Vec3 start;
            Vec3 direction;
            float distance;
            float t;
            float step;
            float first;
            float last;
            unsigned int i;

            beam->drawn = 0;
            beam->update = func_1A6238;
            beam->width = 0.25f;
            beam->end_width = 0.75f;
            beam->color = 0x330000FF;
            beam->end_color = 0x330000FF;
            func_07CE78(actor, &start, 0);
            Sub(&direction, func_01A0E0(), &start);
            Normalize(&direction);
            Copy(&beam->start, &start);
            PointAlong(&beam->end, &beam->start, &direction, 4.0f);
            distance = 0.0f;
            t = 0.0f;
            step = 1.0f / 30.0f;
            first = 0.0f;
            last = 1.0f;
            for (i = 0; i < 30; i++) {
                Particle *particle = func_0935B8(3, 1, D_002B2C40.tracer, 0, 0);

                if (particle == 0)
                    break;
                t += step;
                particle->update = func_1A61E8;
                particle->drawn = 0;
                particle->color = 0x330000FF;
                particle->size = Lerp(first, last, t);
                PointAlong(&particle->position, &start, &direction, distance + 0.5f);
                distance += particle->size * 0.5f * 1.5f;
            }
            info->armed = 0;
        }
    }
}
