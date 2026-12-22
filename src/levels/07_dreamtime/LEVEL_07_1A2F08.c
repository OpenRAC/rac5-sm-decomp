/* RAC5 role
 * Symbol: func_1A2F08
 * Name: UpdateSteamEmitter
 * Kind: descriptive
 * Subsystem: Effects / Steam
 * Confidence: high
 * Behavior: Per-frame update of a steam emitter with five states. It
 *   resolves its trigger volume and loads its preset, waits until the viewer
 *   is inside the volume, then alternates a random pause with a random burst;
 *   during a burst it starts one particle per frame at a random point near the
 *   emitter, moving near its up axis, with random life, size and growth. It
 *   returns to the waiting state when the viewer leaves the volume.
 * Evidence: The class callback table names this function Lvl3Steam::update;
 *   func_086800 tests a point against a trigger volume, func_1A3478 copies a
 *   preset and func_0EA6D8 starts a particle. The original names of the preset
 *   fields are not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1A2F08; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1A2F08 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    int volume;
    float life;
    float lifeSpread;
    float f0C;
    float f10;
    float size;
    float sizeSpread;
    float growth;
    float growthSpread;
    float positionSpread;
    float directionSpread;
    float f2C;
    unsigned char startColor[4];
    unsigned char endColor[4];
    float pause;
    float duration;
    float pauseSpread;
    float durationSpread;
    unsigned char preset;
    unsigned char texture;
} Params;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    char pad40[5];
    unsigned char state;
    char pad46[0xE];
    Params *params;
    char pad58[0x18];
    float timer;
} Actor;

extern int D_0021B094;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void func_01A9F0(Vec4 *out);
extern int func_086800(int volume, Vec4 *point);
extern void func_0EA6D8(int blend, Vec3 *position, Vec3 *direction, Actor *actor, float life, float f0C, float size,
                        float growth, float f2C, float f10, unsigned int startColor, unsigned int endColor, float f18, float f19,
                        int kind, int texture);
extern void func_1A3478(Actor *actor, int preset);

static __inline__ int Resolve(int *offset)
{
    if (*offset == 0) {
        return 0;
    }
    *offset = D_0021B094 + *offset;
    return 1;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * 4.656612873077393e-10f);
}

static __inline__ void RandomDirection(Vec3 *out)
{
    float angle, cosine, sine, radial;

    out->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.925836239953128e-09f - 3.1415927410125732f;
    cosine = cosf(angle);
    sine = Sqrt(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    radial = Sqrt(1.0f - out->z * out->z);
    out->x = cosine * radial;
    out->y = sine * radial;
}

static __inline__ void AddScaled(Vec3 *out, const Vec4 *base, const Vec3 *v, float scale)
{
    float x = v->x * scale;
    float y = v->y * scale;
    float z = v->z * scale;

    out->x = base->x + x;
    out->y = base->y + y;
    out->z = base->z + z;
}

void func_1A2F08(Actor *actor, float step)
{
    Params *params = actor->params;
    Vec4 viewer;
    int state;

    func_01A9F0(&viewer);
    state = actor->state;
    if (state == 0) {
        actor->timer = 0.0f;
        if (Resolve(&params->volume))
            actor->state = 2;
        else
            actor->state = 4;
    } else if (state == 1) {
        func_1A3478(actor, params->preset);
        actor->state = 0;
    } else if (state == 2) {
        if (func_086800(params->volume, &viewer)) {
            actor->timer = RandomRange(-params->pauseSpread, params->pauseSpread);
            actor->state = 4;
        }
    } else if (state == 3) {
        actor->timer += step;
        if (actor->timer >= params->duration) {
            actor->timer = RandomRange(-params->pauseSpread, params->pauseSpread);
            actor->state = 4;
        } else {
            unsigned int startColor = params->startColor[3] << 24 | params->startColor[1] << 16 | params->startColor[2] << 8
                                      | params->startColor[0];
            unsigned int endColor = params->endColor[3] << 24 | params->endColor[1] << 16 | params->endColor[2] << 8
                                    | params->endColor[0];
            Vec3 position;
            Vec3 direction;
            float life, size, growth;

            RandomDirection(&position);
            AddScaled(&position, &actor->position, &position, params->positionSpread);
            RandomDirection(&direction);
            AddScaled(&direction, &actor->up, &direction, params->directionSpread);
            life = params->life + RandomRange(-params->lifeSpread, params->lifeSpread);
            size = params->size + RandomRange(-params->sizeSpread, params->sizeSpread);
            growth = params->growth + RandomRange(-params->growthSpread, params->growthSpread);
            func_0EA6D8(0, &position, &direction, actor, life, params->f0C, size, growth, params->f2C, params->f10, startColor,
                        endColor, 0.0f, 0.0f, 2, params->texture);
            if (params->volume && !func_086800(params->volume, &viewer))
                actor->state = 2;
        }
    } else if (state == 4) {
        actor->timer += step;
        if (actor->timer >= params->pause) {
            actor->timer = RandomRange(-params->durationSpread, params->durationSpread);
            actor->state = 3;
        } else {
            if (params->volume && !func_086800(params->volume, &viewer))
                actor->state = 2;
        }
    }
}
