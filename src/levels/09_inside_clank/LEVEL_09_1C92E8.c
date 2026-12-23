/* RAC5 role
 * Symbol: func_1C92E8
 * Name: UpdateFallingParticles
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Steps the particles of every emitter in a ring. An expired
 *   particle is dropped. For a live one the life step is subtracted and the
 *   next velocity, with gravity, and the next position are computed. A ray
 *   along the current velocity looks for a surface; when it hits one that is
 *   not of kind 2, or whose object has a model kind of 4, 5 or 6, func_1C8F98
 *   is called with the contact point moved 0.02 along the normal and the
 *   particle is dropped. Without a hit the new velocity and position are
 *   stored. The start index and the count of the emitter are stored at the
 *   end.
 * Evidence: The registration at LEVEL_01:0x1E1D28 passes this address as a
 *   callback for records of 0x34 bytes, the particle size used here.
 *   func_0200D0 is the ray query with an origin, a direction, a length and a
 *   contact record. What func_1C8F98 creates at the contact point is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x1C92E8; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x1C92E8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x3F];
    unsigned char kind;
} Model;

typedef struct {
    char pad_00[0x40];
    Model *model;
} Actor;

typedef struct {
    Vec3 normal;
    unsigned int color;
    Actor *actor;
    int kind;
} Surface;

typedef struct {
    float life;
    float step;
    Vec3 pos;
    Vec3 velocity;
    char pad_20[8];
    float gravity;
    char pad_2C[4];
    void *settings;
} Particle;

typedef struct Emitter {
    struct Emitter *prev;
    struct Emitter *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Emitter;

extern float sqrtf(float x);
extern int func_0200D0(float *distance, Surface *surface, Vec3 *start, Vec3 *direction, int a, int b, int c,
                       float length);
extern void func_1C8F98(void *settings, Vec3 *point, Surface *surface);

#define DROP(p, first, end)         \
    {                               \
        if (p == first) {           \
            first++;                \
            p++;                    \
        } else {                    \
            end--;                  \
            *p = *end;              \
        }                           \
    }

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Length(const Vec3 *v)
{
    return Sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale(Vec3 *out, const Vec3 *v, float k)
{
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

void func_1C92E8(Emitter *head)
{
    Emitter *e;

    for (e = head->next; e != head; e = e->next) {
        Particle *first = e->particles + e->first;
        Particle *end = first + e->count;
        Particle *p = first;

        do {
            float vx;
            float vy;
            float vz;
            float x;
            float y;
            float z;
            float length;
            float distance;
            Surface surface;
            Vec3 direction;

            if (p->life < 0.0f) {
                DROP(p, first, end)
                continue;
            }
            p->life -= p->step;
            vx = p->velocity.x;
            vy = p->velocity.y - p->gravity;
            vz = p->velocity.z;
            x = p->pos.x + vx;
            y = p->pos.y + vy;
            z = p->pos.z + vz;
            surface.kind = 0;
            length = Length(&p->velocity);
            Scale(&direction, &p->velocity, 1.0f / length);
            if (func_0200D0(&distance, &surface, &p->pos, &direction, 0x28, 0, 0, length)
                && (surface.kind != 2 || surface.actor->model->kind == 5 || surface.actor->model->kind == 4
                    || surface.actor->model->kind == 6)) {
                Vec3 point;

                AddScaled(&point, &p->pos, &direction, distance);
                AddScaled(&point, &point, &surface.normal, 0.02f);
                func_1C8F98(p->settings, &point, &surface);
                DROP(p, first, end)
                continue;
            }
            Set(&p->velocity, vx, vy, vz);
            Set(&p->pos, x, y, z);
            p++;
        } while (p != end);
        e->count = end - first;
        e->first = first - e->particles;
    }
}
