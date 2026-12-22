/* RAC5 role
 * Symbol: func_0DF250
 * Name: EmitLineParticle
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: medium
 * Behavior: Requests one particle from an emitter and returns when none is
 *   granted. It copies two end points, the colour and several scalars into the
 *   particle record, rounds two durations up to whole frames, and stores a
 *   rate clamped to at most 255 and at least 0 or 1 depending on D_001E5364.
 *   The alpha byte of the colour divided by the second duration is stored as a
 *   signed byte step, and the sine and cosine of a random angle and of a given
 *   angle are stored.
 * Evidence: func_090338 is PAR_Emit(record, index, count), and the sine is
 *   derived from cosf and sqrtf with the sign of the angle. The use of several
 *   stored scalars by the particle update is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0DF250; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0DF250 */
extern float ceilf(float);
extern float cosf(float);
extern float sqrtf(float);
extern int rand(void);

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 start;
    Vec3 end;
    short kind;
    signed char alpha_step;
    unsigned char rate;
    short time_a;
    short time_b;
    unsigned int color;
    float unk_24;
    float phase_sin;
    float phase_cos;
    float turn_sin;
    float turn_cos;
    float unk_38;
    float unk_3C;
    float unk_40;
    int unk_44;
} Particle;

extern unsigned char D_001E5364;

extern void *func_090338(int *count, int emitter, int amount);

static __inline__ float RandRange(float low, float high)
{
    float span = high - low;

    return (float)rand() * 4.656612873077393e-10f * span + low;
}

static __inline__ int MinInt(int a, int b)
{
    return a <= b ? a : b;
}

static __inline__ int MaxInt(int a, int b)
{
    return a <= b ? b : a;
}

static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    *sine = s;
    *cosine = c;
}

void func_0DF250(int emitter, Vec3 *start, Vec3 *end, unsigned int color, float a, float b, float frames_a,
                 float frames_b, float turn, float c, int kind, float d, float rate, int e)
{
    Particle *particle;
    int count;
    int slow;

    particle = (Particle *)func_090338(&count, emitter, 1);
    if (count == 0) {
        return;
    }
    slow = D_001E5364 == 0;
    particle->unk_24 = a;
    particle->kind = kind;
    particle->color = color;
    particle->start = *start;
    particle->end = *end;
    particle->unk_3C = b;
    particle->time_a = (int)ceilf(frames_a);
    particle->time_b = (int)ceilf(frames_b);
    particle->unk_38 = c;
    particle->unk_40 = d;
    particle->rate = MaxInt(slow, MinInt(255, (int)ceilf(rate)));
    particle->alpha_step = MaxInt(-128, MinInt(127, (int)ceilf((float)((color >> 24) & 0xFF) / frames_b)));
    particle->unk_44 = e;
    SinCos(RandRange(-3.1415927410125732f, 3.1415927410125732f), &particle->phase_sin, &particle->phase_cos);
    SinCos(turn, &particle->turn_sin, &particle->turn_cos);
}
