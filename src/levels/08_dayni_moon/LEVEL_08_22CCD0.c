/* RAC5 role
 * Symbol: func_22CCD0
 * Name: DrawFallingParticles
 * Kind: descriptive
 * Subsystem: Particles / Draw
 * Confidence: high
 * Behavior: Draw callback of a particle group. For every live particle of
 *   the list it applies drag and gravity to the velocity, moves the particle,
 *   turns its angle by a fixed step and writes one textured quad of six
 *   vertices, spanned by two turned axes. A particle that reaches the floor
 *   height is removed and, when a second group is given, leaves a flat decal
 *   there. The count of a list is cut to the room that is left. Returns the
 *   number of vertices written.
 * Evidence: The arguments are those of the draw call in the particle node
 *   loop: write position, vertex capacity and group. func_22DE18 emits one
 *   flat quad particle from a position and two axes. The vertices have texture
 *   coordinates, a color of 0 or 127.5 and a position in 0x30 bytes. What kind
 *   of debris the effect shows and why the floor value is written back with
 *   zero added are not known; the fourth argument is not read.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x22CCD0; one complete USA placement
 */

/* LEVEL_08.REL:0x22CCD0 */
typedef struct Vec2 {
    float x;
    float y;
} Vec2;

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Particle {
    Vec3 position;
    Vec3 velocity;
    Vec3 side;
    Vec3 up;
    float half_height;
    float half_width;
    float gravity;
    float drag;
    float sine;
    float cosine;
    float step_cosine;
    float step_sine;
    int pad50;
} Particle;

typedef struct ParticleList {
    struct ParticleList *previous;
    struct ParticleList *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
    int pad10;
    float floor;
    void *decals;
} ParticleList;

typedef struct Vertex {
    float s;
    float t;
    float q;
    float pad0C;
    float color[4];
    Vec3 position;
    float w;
} Vertex;

extern float cosf(float angle);
extern float sqrtf(float value);
extern void func_22DE18(void *decals, const Particle *particle, const Vec2 *length_axis, const Vec2 *width_axis);

static __inline__ float Sqrt(float value)
{
    return sqrtf(value);
}

static __inline__ float SinFromCos(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static __inline__ float SinCos(float angle, float *cosine)
{
    float c = cosf(angle);
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    *cosine = c;
    return s;
}

static __inline__ void Rotate(float *x, float *y, float c, float s)
{
    float a = c * *x - s * *y;
    float b = c * *y + s * *x;

    *x = a;
    *y = b;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *v, float k)
{
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *v, float k)
{
    out->x += v->x * k;
    out->y += v->y * k;
    out->z += v->z * k;
}

static __inline__ void Add(Vec3 *out, const Vec3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ void Flatten(Vec2 *out, const Vec3 *v)
{
    float k = 1.0f / Sqrt(v->x * v->x + v->z * v->z);

    out->x = k * v->x;
    out->y = k * v->z;
}

static __inline__ void WriteVertex(Vertex *vertex, float x, float y, float z, float s, float t, float color)
{
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 87 of 398 words differ */
        vertex->s = s;
        vertex->t = t;
        vertex->q = 1.0f;
        vertex->color[0] = color;
        vertex->color[1] = color;
        vertex->color[2] = color;
        vertex->color[3] = color;
        vertex->position.x = x;
        vertex->position.y = y;
        vertex->position.z = z;
        vertex->w = 1.0f;
    } while (0);
}

int func_22CCD0(Vertex *vertices, int capacity, ParticleList *head, void *context)
{
    Vertex *vertex = vertices;
    Vertex *limit = vertices + capacity;
    void *decals = head->decals;
    float *floor = &head->floor;
    ParticleList *list;

    for (list = head->next; list != head; list = list->next) {
        Particle *first;
        Particle *particle;
        Particle *end;
        int room = limit - vertex;

        if (room < list->count * 6) {
            list->count = room / 6;
            if (list->count == 0)
                continue;
        }
        first = list->particles + list->first;
        end = first + list->count;
        particle = first;
        do {
            Vec3 right;
            Vec3 up;
            float angle;
            float phase;
            float cosine;
            float sine;

            particle->velocity.x *= particle->drag;
            particle->velocity.y = particle->velocity.y * particle->drag - particle->gravity;
            particle->velocity.z *= particle->drag;
            Add(&particle->position, &particle->velocity);
            angle = particle->step_cosine * particle->sine - particle->step_sine * particle->cosine;
            phase = particle->step_cosine * particle->cosine + particle->step_sine * particle->sine;
            particle->sine = angle;
            particle->cosine = phase;
            cosine = cosf(angle);
            sine = SinFromCos(angle, cosine);
            Scale(&right, &particle->up, cosine);
            AddScaled(&right, &particle->side, sine);
            Scale(&up, &particle->up, -sine);
            AddScaled(&up, &particle->side, cosine);
            if (particle->position.y <= *floor) {
                if (decals) {
                    Vec2 length_axis;
                    Vec2 width_axis;

                    Flatten(&length_axis, &particle->up);
                    width_axis.x = length_axis.y;
                    width_axis.y = -length_axis.x;
                    particle->position.y = *floor;
                    *floor += 0.0f;
                    func_22DE18(decals, particle, &length_axis, &width_axis);
                }
                if (particle == first) {
                    first++;
                    particle++;
                } else {
                    *particle = *--end;
                }
            } else {
                float rx = right.x * particle->half_width;
                float ry = right.y * particle->half_width;
                float rz = right.z * particle->half_width;
                float ux = up.x * particle->half_height;
                float uy = up.y * particle->half_height;
                float uz = up.z * particle->half_height;
                float x0 = particle->position.x - rx;
                float y0 = particle->position.y - ry;
                float z0 = particle->position.z - rz;
                float x1 = particle->position.x + rx;
                float y1 = particle->position.y + ry;
                float z1 = particle->position.z + rz;
                float ax = x0 - ux;
                float ay = y0 - uy;
                float az = z0 - uz;
                float bx = x0 + ux;
                float by = y0 + uy;
                float bz = z0 + uz;
                float cx = x1 - ux;
                float cy = y1 - uy;
                float cz = z1 - uz;
                float dx = x1 + ux;
                float dy = y1 + uy;
                float dz = z1 + uz;

                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 75 of 398 words differ */
                    WriteVertex(&vertex[0], ax, ay, az, 0.0f, 0.0f, 0.0f);
                    WriteVertex(&vertex[1], ax, ay, az, 0.0f, 0.0f, 127.5f);
                    WriteVertex(&vertex[2], bx, by, bz, 0.0f, 1.0f, 127.5f);
                    WriteVertex(&vertex[3], cx, cy, cz, 1.0f, 0.0f, 127.5f);
                    WriteVertex(&vertex[4], dx, dy, dz, 1.0f, 1.0f, 127.5f);
                    WriteVertex(&vertex[5], dx, dy, dz, 1.0f, 1.0f, 0.0f);
                } while (0);
                vertex += 6;
                particle++;
            }
        } while (particle != end);
        list->count = end - first;
        list->first = first - list->particles;
    }
    return vertex - vertices;
}
