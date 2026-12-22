/* RAC5 role
 * Symbol: func_0FCAE0
 * Name: EmitStreakParticle
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: medium
 * Behavior: Reserves one particle from an emitter and places its start
 *   behind the given point, along the given direction. It stores the basis
 *   built from that direction, a random rotation of either sign as cosine and
 *   sine, the end point, the reversed direction and two random values. Sound
 *   40 is started at the start point when the listener is within its range.
 * Evidence: func_080558 reserves the particle and func_0EBEC0 builds the two
 *   side axes from the direction. func_12B2C0 is the accepted positional sound
 *   start and D_0015D5C8 is its table. The meaning of the two random values
 *   and of the record D_0016F748 is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0FCAE0, LEVEL_21.REL + 0x0FCAE0; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0FCAE0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad00[0x34];
    float angleMin;
    float angleMax;
} Settings;

typedef struct {
    char pad00[0x38];
    Settings *settings;
    char pad3C[8];
    float length;
} Emitter;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 direction;
    Vec3 start;
    float age;
    Vec3 end;
    Vec3 reverse;
    unsigned char enabled;
    unsigned char hidden;
    char pad4E[2];
    float cosine;
    float sine;
    char *type;
    float noise[2];
    void *voice;
} Particle;

typedef struct {
    float axes[12];
    Vec3 pos;
} Listener;

typedef struct {
    void *sound;
    void *next;
    void *prev;
    int voice_count;
    float range_squared;
} SoundGroup;

typedef struct {
    char pad_00[8];
    float pitch;
    float inner_range;
    float outer_range;
    char pad_14[0x14];
    float volume;
} SoundInfo;

extern SoundGroup D_002F2FE0[];
extern SoundInfo D_0015D5C8[];
extern Listener D_00177D78;
extern char D_0016F748[];

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern Particle *func_080558(int *out, Emitter *emitter, int count);
extern void func_0EBEC0(Vec3 *right, Vec3 *up, const Vec3 *direction);
extern void *func_12B2C0(int sound, SoundGroup *group, Vec3 *pos, void **out, float inner_range, float outer_range,
                         float volume, float pitch);

static __inline__ void MulAdd(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static __inline__ void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ float RandRange(float lo, float hi)
{
    float range = hi - lo;

    return lo + range * (rand() * 4.656612873077393e-10f);
}

static __inline__ float SineOf(float angle, float cosine)
{
    float square = 1.0f - cosine * cosine;
    float sine = sqrtf(square);

    if (angle < 0.0f)
        return -sine;
    return sine;
}

static __inline__ void SetRotation(Particle *p, float angle)
{
    float cosine = cosf(angle);
    float sine = SineOf(angle, cosine);

    p->cosine = cosine;
    p->sine = sine;
}

static __inline__ float DistanceSquared(Vec3 *a, Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ void PlaySound(int sound, Vec3 *pos, void **out)
{
    SoundGroup *group = &D_002F2FE0[sound];
    SoundInfo *info;
    Listener *listener = &D_00177D78;

    if (DistanceSquared(&listener->pos, pos) > group->range_squared)
        return;
    info = &D_0015D5C8[sound];
    func_12B2C0(sound, group, pos, out, info->inner_range, info->outer_range, info->volume, info->pitch);
}

static __inline__ void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void SetEnds(Particle *p, float length)
{
    float x = p->direction.x;
    float y = p->direction.y;
    float z = p->direction.z;

    Set(&p->end, p->start.x + x * length, p->start.y + y * length, p->start.z + z * length);
    Set(&p->reverse, -x, -y, -z);
}

void func_0FCAE0(Emitter *emitter, const Vec3 *position, const Vec3 *direction)
{
    Settings *settings = emitter->settings;
    int created;
    Particle *p;

    p = func_080558(&created, emitter, 1);
    if (created != 0) {
        float length = emitter->length;
        Vec3 start;
        Vec3 *origin;
        float angle;
        int sign;
        unsigned int i;

        MulAdd(&start, position, direction, -length);
        p->age = 1.0f;
        func_0EBEC0(&p->right, &p->up, direction);
        Copy(&p->direction, direction);
        Copy(&p->start, &start);
        p->hidden = 0;
        p->enabled = 1;
        p->type = D_0016F748;
        sign = (rand() >> 14) & 2;
        angle = RandRange(settings->angleMin, settings->angleMax) * (1 - sign);
        SetRotation(p, angle);
        origin = &p->start;
        SetEnds(p, length);
        for (i = 0; i < 2; i++)
            p->noise[i] = rand() * 4.6566123179658803e-10f;
        p->voice = 0;
        PlaySound(40, origin, &p->voice);
    }
}
