/* RAC5 role
 * Symbol: func_145180
 * Name: DrawStreakParticles
 * Kind: descriptive
 * Subsystem: Particles / Draw
 * Confidence: high
 * Behavior: Batch callback of a streak effect. It counts the time of every
 *   particle down, waits while the time is still above the life, and drops a
 *   particle whose time is over. A running particle is moved by its velocity,
 *   its width and length grow by their steps and its color blends from the
 *   start color to the end color. It is written as six vertices of a kite: the
 *   tail at the particle, two side points at a fraction of the length, set
 *   apart along the camera plane, and the tip along the velocity. The tip is
 *   transparent and the first and last vertex are invisible. Returns the
 *   number of vertices written, never more than the capacity.
 * Evidence: The accepted LEVEL_22:0x1440B0 registers this address as the
 *   callback of a system of 0x40-byte particles, and the accepted
 *   LEVEL_22:0x144120 fills the same record with random life, sizes and
 *   colors. The side direction is the cross product of the third camera row
 *   and the velocity. The meaning of the fields at 0x30 and 0x34, a fraction
 *   of the length and a factor for the opacity, is read from this body only.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x145180, LEVEL_23.REL + 0x1B83F8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_22.REL:0x145180 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Particle {
    Vec3 position;
    Vec3 velocity;
    float time;
    float life;
    unsigned int start_color;
    unsigned int end_color;
    float width;
    float growth;
    float shoulder;
    float opacity;
    float length;
    float stretch;
} Particle;

typedef struct ParticleList {
    struct ParticleList *previous;
    struct ParticleList *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} ParticleList;

typedef struct Matrix44 {
    float row[4][4];
} Matrix44;

typedef struct View {
    Matrix44 projection;
    Matrix44 camera;
} View;

typedef struct Context {
    View *view;
    unsigned short width;
    unsigned short height;
} Context;

typedef struct Vertex {
    float s;
    float t;
    float q;
    float pad0C;
    float red;
    float green;
    float blue;
    float alpha;
    float x;
    float y;
    float z;
    float w;
} Vertex;

extern float sqrtf(float value);

static __inline__ float Sqrt(float value)
{
    return sqrtf(value);
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Add(Vec3 *out, const Vec3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *v, float k)
{
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void SetLength(Vec3 *out, const Vec3 *v, float length)
{
    float squared = Dot(v, v);

    if (squared < 2.384185791015625e-07f) {
        out->x = v->x;
        out->y = v->y;
        out->z = v->z;
    } else {
        float k = length / Sqrt(squared);

        Scale(out, v, k);
    }
}

static __inline__ void Stretch(Vec3 *v, float length)
{
    float squared = Dot(v, v);

    if (!(squared < 2.384185791015625e-07f)) {
        float k = length / Sqrt(squared);

        v->x *= k;
        v->y *= k;
        v->z *= k;
    }
}

static __inline__ unsigned int Pack(int r, int g, int b, int a)
{
    return a << 24 | b << 16 | g << 8 | r;
}

static __inline__ unsigned int BlendColor(unsigned int from, unsigned int to, float t)
{
    float s = 1.0f - t;
    int r = (int)((float)(from & 0xFF) * s + (float)(to & 0xFF) * t);
    int g = (int)((float)(from >> 8 & 0xFF) * s + (float)(to >> 8 & 0xFF) * t);
    int b = (int)((float)(from >> 16 & 0xFF) * s + (float)(to >> 16 & 0xFF) * t);
    int a = (int)((float)(from >> 24 & 0xFF) * s + (float)(to >> 24 & 0xFF) * t);

    return Pack(r, g, b, a);
}

/* Fills one vertex of the strip from texture coordinates, a packed color and a point. */
#define WRITE_VERTEX(address, s_, t_, color, point) \
    do { \
        Vertex *vertex = (address); \
        vertex->s = (s_); \
        vertex->t = (t_); \
        vertex->q = 1.0f; \
        vertex->red = ((color) & 0xFF) * 0.5f; \
        vertex->green = (((color) & 0xFF00) >> 8) * 0.5f; \
        vertex->blue = (((color) & 0xFF0000) >> 16) * 0.5f; \
        vertex->alpha = (((color) & 0xFF000000) >> 24) * 0.5f; \
        vertex->x = (point).x; \
        vertex->y = (point).y; \
        vertex->z = (point).z; \
        vertex->w = 1.0f; \
    } while (0)

/* Same, for the visible start of the strip: works on its own copies of the place and the color. */
#define WRITE_STRIP_START(address, s_, t_, color, point) \
    { \
        Vertex *start = (address); \
        unsigned int tint = (color); \
        Vertex *vertex = start; \
        vertex->s = (s_); \
        vertex->t = (t_); \
        vertex->q = 1.0f; \
        vertex->red = (tint & 0xFF) * 0.5f; \
        vertex->green = ((tint & 0xFF00) >> 8) * 0.5f; \
        vertex->blue = ((tint & 0xFF0000) >> 16) * 0.5f; \
        vertex->alpha = ((tint & 0xFF000000) >> 24) * 0.5f; \
        vertex->x = (point).x; \
        vertex->y = (point).y; \
        vertex->z = (point).z; \
        vertex->w = 1.0f; \
    }

int func_145180(Vertex *vertices, int capacity, ParticleList *head, const Context *context)
{
    Vertex *out = vertices;
    Vertex *limit = vertices + capacity;
    const Matrix44 *camera = &context->view->camera;
    ParticleList *list;

    for (list = head->next; list != head; list = list->next) {
        Particle *first;
        Particle *particle;
        Particle *end;
        int room = limit - out;

        if (room < list->count * 6) {
            list->count = room / 6;
            if (list->count == 0)
                continue;
        }
        first = list->particles + list->first;
        end = first + list->count;
        particle = first;
        do {
            float time = particle->time - 1.0f;

            particle->time = time;
            if (particle->life < time) {
                particle++;
                continue;
            }
            if (time <= 0.0f) {
                if (particle == first) {
                    first++;
                    particle++;
                } else {
                    *particle = *--end;
                }
            } else {
                Vec3 left;
                Vec3 right;
                Vec3 tip;
                Vec3 side;
                float t;
                unsigned int color;
                unsigned int shoulder_color;
                unsigned int tip_color;

                t = 1.0f - time / particle->life;
                Add(&particle->position, &particle->velocity);
                particle->width += particle->growth;
                particle->length += particle->stretch;
                color = BlendColor(particle->start_color, particle->end_color, t);
                shoulder_color = (color & 0xFFFFFF) | ((int)(particle->opacity * (float)(color >> 24 & 0xFF)) << 24);
                tip_color = color & 0xFFFFFF;
                Cross(&side, (const Vec3 *)camera->row[2], &particle->velocity);
                Stretch(&side, particle->width);
                SetLength(&tip, &particle->velocity, particle->length);
                SetLength(&left, &particle->velocity, particle->length * particle->shoulder);
                Add(&tip, &particle->position);
                Add(&left, &particle->position);
                right.x = left.x + side.x;
                right.y = left.y + side.y;
                right.z = left.z + side.z;
                left.x -= side.x;
                left.y -= side.y;
                left.z -= side.z;
                /* a strip of four corners, with an invisible vertex at each end */
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 115 of 881 words differ */
                    WRITE_VERTEX(out, 0.5f, 0.0f, 0, particle->position);
                    WRITE_STRIP_START(out + 1, 0.5f, 0.0f, color, particle->position);
                    WRITE_VERTEX(out + 2, 0.0f, 0.5f, shoulder_color, left);
                    WRITE_VERTEX(out + 3, 1.0f, 0.5f, shoulder_color, right);
                    WRITE_VERTEX(out + 4, 0.5f, 1.0f, tip_color, tip);
                    WRITE_VERTEX(out + 5, 0.5f, 1.0f, 0, tip);
                } while (0);
                out += 6;
                particle++;
            }
        } while (particle != end);
        list->count = end - first;
        list->first = first - list->particles;
    }
    return out - vertices;
}
