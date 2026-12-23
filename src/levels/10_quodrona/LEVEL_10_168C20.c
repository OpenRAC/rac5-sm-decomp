/* RAC5 role
 * Symbol: func_168C20
 * Name: EmitParticleRow
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Emits the requested number of particles along a line. The
 *   velocity of the source is divided by the count to get the step between two
 *   particles, and the first one starts at the source position. Every particle
 *   gets age 0, the source velocity, the rate, two colors and two sizes of the
 *   settings, and the sine and cosine of two random angles: one over the full
 *   circle and one between the two limits of the settings. The function asks
 *   for more particles until all are made or none is given.
 * Evidence: func_097AF0 is PAR_Emit in the map and returns new records with
 *   their number. The caller at LEVEL_10:0x167668 passes position and velocity
 *   pairs of a moving object with small counts. The use of the second angle
 *   and of the two sizes is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x168C20; one complete USA placement
 */

/* LEVEL_10.REL:0x168C20 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float rate_00;
    float size_04;
    float size_08;
    float turn_min_0C;
    float turn_max_10;
    unsigned int color_14;
    unsigned int color_18;
} Settings;

typedef struct {
    Vec3 pos_00;
    Vec3 velocity_0C;
    Settings *settings_18;
} Source;

typedef struct {
    float x;
    float y;
} Vec2;

typedef struct {
    int age_00;
    float rate_04;
    Vec3 pos_08;
    Vec3 velocity_14;
    unsigned int color_20;
    unsigned int color_24;
    float size_28;
    float size_2C;
    Vec2 angle_30;
    Vec2 turn_38;
} Particle;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern Particle *func_097AF0(int *count, int group, int request);

static __inline__ float RandomFloat(void)
{
    return rand() * 4.656612873077393e-10f;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * RandomFloat();
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Scale(Vec3 *out, const Vec3 *v, float k)
{
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void AddTo(Vec3 *v, const Vec3 *b)
{
    v->x += b->x;
    v->y += b->y;
    v->z += b->z;
}

static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    *sine = s;
    *cosine = c;
}

void func_168C20(int group, Source *source, int count)
{
    Vec3 step;
    Vec3 pos;
    int emitted;

    Scale(&step, &source->velocity_0C, 1.0f / count);
    Copy(&pos, &source->pos_00);
    while (count > 0) {
        Particle *first = func_097AF0(&emitted, group, count);
        Particle *end;
        Particle *p;

        if (emitted == 0)
            break;
        end = first + emitted;
        for (p = first; p != end; p++) {
            float angle = RandomRange(-3.1415927f, 3.1415927f);
            float turn = RandomRange(source->settings_18->turn_min_0C, source->settings_18->turn_max_10);

            p->age_00 = 0;
            p->rate_04 = source->settings_18->rate_00;
            Copy(&p->pos_08, &pos);
            Copy(&p->velocity_14, &source->velocity_0C);
            p->color_20 = source->settings_18->color_14;
            p->color_24 = source->settings_18->color_18;
            p->size_28 = source->settings_18->size_04;
            p->size_2C = source->settings_18->size_08;
            SinCos(angle, &p->angle_30.y, &p->angle_30.x);
            SinCos(turn, &p->turn_38.y, &p->turn_38.x);
            AddTo(&pos, &step);
        }
        count -= emitted;
    }
}
