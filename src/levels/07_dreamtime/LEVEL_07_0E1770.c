/* RAC5 role
 * Symbol: func_0E1770
 * Name: UpdateOrbitTrail
 * Kind: descriptive
 * Subsystem: Effects / Sprite trails
 * Confidence: medium
 * Behavior: Per-frame callback of a sprite trail that belongs to an object.
 *   It lowers the trail's timer or fades its color, finds out whether the
 *   camera is within 12 units of the object on every axis, and then updates
 *   every particle: in mode 0 the particles orbit the object, in mode 1 they
 *   fly along a curve from their origin over a middle point to a source
 *   object, and in mode 2 they follow the object. Particles are spun by a
 *   stored step, a glow is added when the camera is near, and in mode 0
 *   particles are dropped once the object is gone.
 * Evidence: LEVEL_01:0x0DD6C8 registers this callback together with
 *   LEVEL_01:0x0DEE18, which draws the same particle records. func_0E0A20
 *   turns a particle offset into a world point, func_127588 rotates a vector
 *   about an axis and func_0E1D48 creates one sprite. What the trail
 *   represents in the game is not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0E1770; 10 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0E1770 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3C[0x28];
    unsigned int flags;
} Object;

typedef struct {
    float drift;
    char pad04[0xC];
    float turn;
    float fadeTime;
    float fadeScale;
    float flightTime;
} Settings;

typedef struct {
    float cosine;
    float sine;
    float stepSine;
    float stepCosine;
    Vec3 origin;
    Vec3 position;
    Vec3 offset;
    Vec3 axis;
} Particle;

typedef struct Batch {
    struct Batch *previous;
    struct Batch *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Batch;

typedef struct {
    Batch batch;
    char pad10[4];
    int mode;
    Object *source;
    unsigned int color;
    float time;
    float size;
    float height;
    Object *target;
    Settings *settings;
} Trail;

extern float fabsf(float x);
extern unsigned int func_1FF5F0(float value);
extern void func_001000(int view);
extern Object *func_0011D8(void);
extern void func_127588(Vec3 *out, Vec3 *in, Vec3 *axis, float angle);
extern void func_0E0A20(Vec3 *out, Particle *particle, Object *camera, Object *target, float distance);
extern void func_0E1D48(unsigned int views, float scale, unsigned int color, Vec3 *position);

static __inline__ void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Add(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ void Subtract(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Scale(Vec3 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static __inline__ void Bezier(Vec3 *out, const Vec3 *a, const Vec3 *b, const Vec3 *c, float t)
{
    float u = 1.0f - t;

    out->x = a->x * (u * u) + 2.0f * b->x * u * t + c->x * (t * t);
    out->y = a->y * (u * u) + 2.0f * b->y * u * t + c->y * (t * t);
    out->z = a->z * (u * u) + 2.0f * b->z * u * t + c->z * (t * t);
}

static __inline__ void Spin(Particle *particle)
{
    float sine = particle->sine;
    float cosine = particle->cosine;
    float stepSine = particle->stepSine;
    float stepCosine = particle->stepCosine;

    particle->sine = stepCosine * sine - stepSine * cosine;
    particle->cosine = stepCosine * cosine + stepSine * sine;
}

void func_0E1770(Trail *head)
{
    Batch *batch = head->batch.next;
    Settings *settings = head->settings;
    unsigned int views;
    unsigned int i;

    if (head->mode == 1) {
        if (head->time != 0.0f)
            head->time -= 1.0f;
    } else if (head->mode == 2) {
        if (head->time > 0.0f) {
            float fade = head->time / settings->fadeTime;

            head->color = (func_1FF5F0(fade * settings->fadeScale) << 24) | (head->color & 0xFFFFFF);
            head->time -= 1.0f;
        }
    }
    views = 0;
    for (i = 0; i < 1; i++) {
        Object *camera;
        Object *target;

        func_001000(i);
        camera = func_0011D8();
        target = head->target;
        if (fabsf(camera->position.x - target->position.x) < 12.0f && fabsf(camera->position.y - target->position.y) < 12.0f
            && fabsf(camera->position.z - target->position.z) < 12.0f)
            views |= 1 << i;
    }
    for (; batch != &head->batch; batch = batch->next) {
        Particle *first = batch->particles + batch->first;
        Particle *last = first + batch->count;
        Particle *particle = first;

        do {
            if (head->mode == 0) {
                if (head->target == 0 || (head->target->flags & 6)) {
                    if (particle == first) {
                        first++;
                        particle = first;
                    } else {
                        last--;
                        *particle = *last;
                    }
                    continue;
                }
                Spin(particle);
                particle->offset.y -= settings->drift;
                func_127588(&particle->offset, &particle->offset, &particle->axis, settings->turn);
                particle->offset.y += settings->drift;
                Copy(&particle->position, &particle->offset);
                if (views != 0) {
                    Vec3 point;

                    func_0E0A20(&point, particle, 0, head->target, head->size);
                    func_0E1D48(views, 0.5f, head->color, &point);
                }
            } else if (head->mode == 1) {
                float t = 1.0f - head->time / settings->flightTime;
                Vec3 middle;
                Vec3 end;

                Subtract(&middle, &head->target->position, &particle->origin);
                Scale(&middle, 0.5f);
                Add(&middle, &middle, &particle->origin);
                Add(&middle, &middle, &particle->axis);
                Copy(&end, &head->source->position);
                end.y += head->height;
                Bezier(&particle->position, &particle->origin, &middle, &end, t);
                Subtract(&particle->offset, &particle->position, &head->target->position);
                if (views != 0)
                    func_0E1D48(views, 1.0f, head->color, &particle->position);
            } else if (head->mode == 2) {
                func_001000(0);
                func_0E0A20(&particle->position, particle, func_0011D8(), head->target, head->size);
                Spin(particle);
            }
            particle++;
        } while (particle != last);
        batch->count = last - first;
        batch->first = first - batch->particles;
    }
}
