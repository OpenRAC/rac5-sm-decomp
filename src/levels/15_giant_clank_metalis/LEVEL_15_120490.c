/* RAC5 role
 * Symbol: func_120490
 * Name: EmitBeamWithSound
 * Kind: descriptive
 * Subsystem: Particles / Emitter
 * Confidence: high
 * Behavior: Takes one record from the emitter and places it one beam length
 *   behind the given point. It stores the basis around the direction, a random
 *   turn with a random sign and a random speed, and fills two rings with a
 *   random offset, turn and radius. The end point is the start plus the summed
 *   ring offsets and one beam length along the direction. When the listener is
 *   within the range of the sound group, it starts the sound chosen by the
 *   settings.
 * Evidence: func_0EBEC0 builds the right and up vectors from a direction,
 *   D_00177D78 is the listener, and D_002F2FE0 and D_0015D5C8 are the sound
 *   group and sound tables used by func_12B2C0. The effect that owns this
 *   emitter is not named.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x120490, LEVEL_21.REL + 0x120490; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x120490 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad00[0xC];
    float scale;
    char pad10[0x24];
    float speedMin;
    float speedMax;
    float angleMin;
    float angleMax;
    float radiusMin;
    float radiusMax;
    float phaseMin;
    float phaseMax;
    char pad54[8];
    float size;
    char pad60[8];
    int sound;
} Settings;

typedef struct {
    char pad00[0x38];
    Settings *settings;
    char pad3C[8];
    float length;
} Emitter;

typedef struct {
    float x;
    float y;
    float cosine;
    float sine;
} Ring;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 direction;
    Vec3 origin;
    Vec3 start;
    float age;
    Vec3 end;
    int state;
    unsigned char active;
    char pad51[3];
    float cosine;
    float sine;
    float speed;
    float size;
    Ring rings[2];
    void *style;
    void *voice;
} Particle;

typedef struct {
    void *sound;
    void *next;
    void *prev;
    int voiceCount;
    float range;
} SoundGroup;

typedef struct {
    char pad00[8];
    float pitch;
    float innerRange;
    float outerRange;
    char pad14[0x14];
    float volume;
} SoundInfo;

typedef struct {
    float axes[12];
    Vec3 pos;
} Listener;

extern SoundGroup D_002F2FE0[];
extern SoundInfo D_0015D5C8[];
extern Listener D_00177D78;
extern char D_00170B40[];

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern Particle *func_080558(int *out, Emitter *emitter, int count);
extern void *func_12B2C0(int sound, SoundGroup *group, Vec3 *pos, void **out, float innerRange, float outerRange, float volume, float pitch);
extern void func_12B488(void **voice, int sound);
extern void func_0EBEC0(Vec3 *right, Vec3 *up, const Vec3 *direction);

static inline void MulAdd(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline float RandRange(float lo, float hi)
{
    float range = hi - lo;

    return lo + range * ((float)rand() * 4.656612873077393e-10f);
}

static inline float SineOf(float angle, float cosine)
{
    float square = 1.0f - cosine * cosine;
    float sine = sqrtf(square);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static inline void SinCos(float *sine, float *cosine, float angle)
{
    *cosine = cosf(angle);
    *sine = SineOf(angle, *cosine);
}

static inline void SetRotation(float *outSine, float *outCosine, float angle)
{
    float sine;
    float cosine;

    SinCos(&sine, &cosine, angle);
    *outSine = sine;
    *outCosine = cosine;
}

static inline float WrapAngle(float angle)
{
    if (angle > 3.1415927410125732f)
        angle -= 6.2831854820251465f;
    else if (angle < -3.1415927410125732f)
        angle += 6.2831854820251465f;
    return angle;
}

static inline float DistanceSquared(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static inline void PlayNear(int sound, Vec3 *pos, void **voice)
{
    Listener *listener;
    SoundGroup *group;
    SoundInfo *info;

    if (voice != 0 && *voice != 0) {
        func_12B488(voice, sound);
    }
    listener = &D_00177D78;
    group = &D_002F2FE0[sound];
    if (DistanceSquared(&listener->pos, pos) > group->range) {
        return;
    }
    info = &D_0015D5C8[sound];
    func_12B2C0(sound, group, pos, voice, info->innerRange, info->outerRange, info->volume, info->pitch);
}

static inline void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline void SetEnd(Particle *p, float length)
{
    float rightX = p->right.x;
    float rightY = p->right.y;
    float rightZ = p->right.z;
    float upX = p->up.x;
    float upY = p->up.y;
    float upZ = p->up.z;
    float directionX = p->direction.x;
    float directionY = p->direction.y;
    float directionZ = p->direction.z;
    float speed = p->speed;
    float startX = p->start.x;
    float startY = p->start.y;
    float startZ = p->start.z;
    float sumX = 0.0f;
    float sumY = 0.0f;
    unsigned int i;
    float x;
    float y;

    for (i = 0; i < 2; i++) {
        sumX += p->rings[i].x;
        sumY += p->rings[i].y;
    }
    x = speed + sumX;
    y = sumY;
    Set(&p->end, startX + x * rightX + y * upX + directionX * length, startY + x * rightY + y * upY + directionY * length, startZ + x * rightZ + y * upZ + directionZ * length);
}

void func_120490(Emitter *emitter, const Vec3 *position, const Vec3 *direction)
{
    Settings *settings = emitter->settings;
    Particle *p;
    int created;

    p = func_080558(&created, emitter, 1);
    if (created != 0) {
        float length = emitter->length;
        Vec3 start;
        float angle;
        int bits;
        int sign;
        int turnSign;
        unsigned int i;

        MulAdd(&start, position, direction, -length);
        p->age = 1.0f;
        p->state = 0;
        func_0EBEC0(&p->right, &p->up, direction);
        Copy(&p->direction, direction);
        Copy(&p->start, &start);
        Copy(&p->origin, &start);
        p->active = 1;
        p->style = D_00170B40;
        p->size = settings->size;
        bits = rand() >> 15;
        turnSign = (bits & 1) * 2;
        angle = RandRange(settings->angleMin, settings->angleMax) * (float)(1 - turnSign);
        p->speed = settings->scale * RandRange(settings->speedMin, settings->speedMax);
        SetRotation(&p->sine, &p->cosine, angle);
        sign = 1 - (bits & 2);
        for (i = 0; i < 2; i++) {
            float turn = RandRange(-3.1415927410125732f, 3.1415927410125732f);
            float phase = RandRange(settings->phaseMin, settings->phaseMax) * (float)sign;
            float radius = settings->scale * RandRange(settings->radiusMin, settings->radiusMax);
            float cosine = cosf(turn);
            float sine = SineOf(turn, cosine);

            p->rings[i].x = cosine * radius;
            p->rings[i].y = sine * radius;
            SetRotation(&p->rings[i].sine, &p->rings[i].cosine, WrapAngle(phase - angle));
        }
        SetEnd(p, length);
        p->voice = 0;
        PlayNear(settings->sound, &p->origin, &p->voice);
    }
}
