/* RAC5 role
 * Symbol: func_18F0C8
 * Name: DrawBouncingSparks
 * Kind: descriptive
 * Subsystem: particles
 * Confidence: medium
 * Behavior: Draw callback: for each particle list it cuts the count to the
 *   room left, ages every particle, replaces a finished one with the last one,
 *   applies gravity and a damped bounce at the particle's floor, builds a side
 *   and an up axis from the velocity and writes a six-vertex strip per
 *   particle; stores the remaining count and returns the number of vertices
 *   written.
 * Evidence: position plus velocity, 0.0111 subtracted from the vertical
 *   speed, -0.75 and 0.9 factors when the height is under the stored floor,
 *   count written as end minus first, return value is a vertex pointer
 *   difference
 * Scope: SCES_550.19, LEVEL_10.REL + 0x190548
 */

/* LEVEL_10.REL:0x190548 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Axes {
    Vec3 side;
    Vec3 up;
    Vec3 forward;
} Axes;

typedef struct Particle {
    Vec3 position;
    Vec3 velocity;
    float age;
    float rate;
    unsigned int color;
    float size;
    float floor;
} Particle;

typedef struct ParticleList {
    struct ParticleList *previous;
    struct ParticleList *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} ParticleList;

typedef struct Vertex {
    float s;
    float t;
    float q;
    int pad0C;
    float r;
    float g;
    float b;
    float a;
    float x;
    float y;
    float z;
    float w;
} Vertex;

typedef struct Context {
    char pad00[0x40];
    float row_40[4];
    float row_50[4];
} Context;

typedef struct DrawTarget {
    Context *context;
} DrawTarget;

extern const Vec3 D_00220E08;

extern float sqrtf(float value);
extern void func_124EF8(Vec3 *side, Vec3 *up, const Vec3 *forward, const float *reference, const float *fallback);

static __inline__ float Sqrt(float value)
{
    return sqrtf(value);
}

static __inline__ void SetTexture(Vertex *vertex, float s, float t)
{
    vertex->s = s;
    vertex->t = t;
    vertex->q = 1.0f;
}

static __inline__ void SetColor(Vertex *vertex, unsigned int color)
{
    vertex->r = (float)(color & 0xFF) * 0.5f;
    vertex->g = (float)((color & 0xFF00) >> 8) * 0.5f;
    vertex->b = (float)((color & 0xFF0000) >> 16) * 0.5f;
    vertex->a = (float)((color & 0xFF000000) >> 24) * 0.5f;
}

static __inline__ void SetPosition(Vertex *vertex, float x, float y, float z)
{
    vertex->x = x;
    vertex->y = y;
    vertex->z = z;
    vertex->w = 1.0f;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void ScaleTo(Vec3 *out, float k, const Vec3 *v)
{
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static __inline__ void DirectionOr(Vec3 *out, const Vec3 *v, const Vec3 *other)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (square < 2.384185791015625e-07f)
        Copy(out, other);
    else
        ScaleTo(out, 1.0f / Sqrt(square), v);
}

static __inline__ void Direction(Vec3 *out, const Vec3 *v)
{
    DirectionOr(out, v, &D_00220E08);
}

int func_18F0C8(Vertex *vertices, int capacity, ParticleList *head, DrawTarget *target)
{
    Vertex *vertex = vertices;
    Vertex *limit = vertices + capacity;
    ParticleList *list;

    for (list = head->next; list != head; list = list->next) {
        Particle *particle;
        Particle *end;
        int per_particle = 6;
        int room = limit - vertex;

        if (room < list->count * per_particle) {
            list->count = room / per_particle;
            if (list->count == 0)
                continue;
        }
        particle = list->particles + list->first;
        end = particle + list->count;
        do {
            float age = particle->age + 1.0f;
            float left = 1.0f - age * particle->rate;
            float speed;
            float velocity_x;
            float velocity_z;
            float x;
            float y;
            float z;
            float size;
            unsigned int color;
            Vertex *corner;
            Vec3 forward;
            Axes axes;
            float u0;
            float v0;
            float side_x;
            float side_y;
            float side_z;
            float up_x;
            float up_y;
            float up_z;
            float x0;
            float y0;
            float z0;
            float x1;
            float y1;
            float z1;
            float x2;
            float y2;
            float z2;
            float x3;
            float y3;
            float z3;

            if (left < 0.0f) {
                end--;
                *particle = *end;
                continue;
            }
            speed = particle->velocity.y - (0.0111111123f * STEP * STEP);
            velocity_x = particle->velocity.x;
            velocity_z = particle->velocity.z;
            y = particle->position.y + speed;
            x = particle->position.x + velocity_x;
            z = particle->position.z + velocity_z;
            particle->age = age;
            if (y < particle->floor) {
                velocity_x *= 0.9f;
                particle->velocity.x = velocity_x;
                speed *= -0.75f;
                y = particle->floor + particle->floor - y;
                velocity_z *= 0.9f;
                particle->velocity.z = velocity_z;
            }
            particle->velocity.y = speed;
            particle->position.x = x;
            particle->position.y = y;
            particle->position.z = z;
            size = particle->size;
            Direction(&forward, &particle->velocity);
            func_124EF8(&axes.side, &axes.up, &forward, target->context->row_50, target->context->row_40);
            axes.forward.x = forward.x;
            axes.forward.y = forward.y;
            axes.forward.z = forward.z;
            side_x = axes.side.x * size;
            side_y = axes.side.y * size;
            side_z = axes.side.z * size;
            up_x = axes.up.x * size;
            up_y = axes.up.y * size;
            up_z = axes.up.z * size;
            color = particle->color | (int)(left * 255.9f) << 24;
            x0 = x - side_x - up_x;
            y0 = y - side_y - up_y;
            z0 = z - side_z - up_z;
            x1 = x - side_x + up_x;
            y1 = y - side_y + up_y;
            z1 = z - side_z + up_z;
            x2 = x + side_x - up_x;
            y2 = y + side_y - up_y;
            z2 = z + side_z - up_z;
            x3 = x + side_x + up_x;
            y3 = y + side_y + up_y;
            z3 = z + side_z + up_z;
            u0 = 0.0f;
            v0 = 0.0f;
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 114 of 595 words differ */
                vertex[0].s = u0;
                vertex[0].t = v0;
                vertex[0].q = 1.0f;
                vertex[0].r = 0.0f;
                vertex[0].g = 0.0f;
                vertex[0].b = 0.0f;
                vertex[0].a = 0.0f;
                vertex[0].x = x0;
                vertex[0].y = y0;
                vertex[0].z = z0;
                vertex[0].w = 1.0f;
            } while (0);

            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 20 of 595 words differ */
                SetTexture(&vertex[1], u0, v0);
                corner = &vertex[1];
                SetColor(corner, color);
                SetPosition(corner, x0, y0, z0);
            } while (0);

            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 42 of 595 words differ */
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 42 of 595 words differ */
                    corner = &vertex[2];
                    vertex[2].s = u0;
                    vertex[2].t = 1.0f;
                    vertex[2].q = 1.0f;
                    SetColor(corner, color);
                    SetPosition(corner, x1, y1, z1);
                } while (0);
            } while (0);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 27 of 595 words differ */
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 27 of 595 words differ */
                    corner = &vertex[3];
                    vertex[3].s = 1.0f;
                    vertex[3].t = v0;
                    vertex[3].q = 1.0f;
                    SetColor(corner, color);
                    SetPosition(corner, x2, y2, z2);
                } while (0);
            } while (0);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 27 of 595 words differ */
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 27 of 595 words differ */
                    corner = &vertex[4];
                    vertex[4].s = 1.0f;
                    vertex[4].t = 1.0f;
                    vertex[4].q = 1.0f;
                    SetColor(corner, color);
                    SetPosition(corner, x3, y3, z3);
                } while (0);
            } while (0);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 13 of 595 words differ */
                vertex[5].s = 1.0f;
                vertex[5].t = 1.0f;
                vertex[5].q = 1.0f;
                vertex[5].r = 0.0f;
                vertex[5].g = 0.0f;
                vertex[5].b = 0.0f;
                vertex[5].a = 0.0f;
                vertex[5].x = x3;
                vertex[5].y = y3;
                vertex[5].z = z3;
                vertex[5].w = 1.0f;
            } while (0);
            vertex += 6;
            particle++;
        } while (particle != end);
        list->count = end - (list->particles + list->first);
    }
    return vertex - vertices;
}
