/* USA LEVEL_08:0x22CCD0. Updates a particle list and emits six vertices for each live particle.
 * The pinned GNU EE profile at -O2 -G0 links 1692 bytes for the 1592-byte
 * body, with 403 differing words from +0x0. Revisit scalar corner lifetimes,
 * the alignment of the particle copy and the hardware sqrt fallback.
 */
typedef struct {
    float x, y;
} Vec2;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 position;
    Vec3 velocity;
    Vec3 axis1;
    Vec3 axis2;
    float half_v, half_u;
    float gravity, drag;
    float angle, phase;
    float rotation_scale, rotation_cross;
    unsigned int reserved_50;
} Particle;

typedef struct ParticleList {
    struct ParticleList *previous, *next;
    Particle *particles;
    unsigned short first, count;
    unsigned int reserved_10;
    float floor;
    void *impact;
} ParticleList;

typedef struct {
    float s, t, q, reserved_0c;
    float color[4];
    Vec3 position;
    float w;
} Vertex;

extern float cosf(float angle);
extern void func_22DE18(void *impact, Particle *particle, const Vec2 *axis, const Vec2 *normal);

static __inline__ void Add(Vec3 *out, const Vec3 *left, const Vec3 *right)
{
    out->x = left->x + right->x;
    out->y = left->y + right->y;
    out->z = left->z + right->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *left, const Vec3 *right)
{
    out->x = left->x - right->x;
    out->y = left->y - right->y;
    out->z = left->z - right->z;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *vector, float scale)
{
    out->x = vector->x * scale;
    out->y = vector->y * scale;
    out->z = vector->z * scale;
}

static __inline__ void WriteVertex(Vertex *vertex, const Vec3 *position, float s, float t, float color)
{
    vertex->s = s;
    vertex->t = t;
    vertex->q = 1.0f;
    vertex->color[0] = color;
    vertex->color[1] = color;
    vertex->color[2] = color;
    vertex->color[3] = color;
    vertex->position.x = position->x;
    vertex->position.y = position->y;
    vertex->position.z = position->z;
    vertex->w = 1.0f;
}

int func_22CCD0(Vertex *vertices, int capacity, ParticleList *head, const void *context)
{
    Vertex *cursor = vertices;
    Vertex *limit = vertices + capacity;
    void *impact = head->impact;
    ParticleList *list;

    for (list = head->next; list != head; list = list->next) {
        Particle *first, *particle, *end;
        int remaining = limit - cursor;
        if (remaining < 6 * list->count) {
            list->count = remaining / 6;
            if (list->count == 0)
                continue;
        }

        first = list->particles + list->first;
        end = first + list->count;
        particle = first;
        do {
            float angle, cosine, sine;
            Vec3 u, v, scaled;
            particle->velocity.x *= particle->drag;
            particle->velocity.y = particle->velocity.y * particle->drag - particle->gravity;
            particle->velocity.z *= particle->drag;
            Add(&particle->position, &particle->position, &particle->velocity);

            angle = particle->rotation_scale * particle->angle - particle->rotation_cross * particle->phase;
            particle->phase = particle->rotation_scale * particle->phase + particle->rotation_cross * particle->angle;
            particle->angle = angle;
            cosine = cosf(angle);
            sine = __builtin_sqrtf(1.0f - cosine * cosine);
            if (angle < 0.0f)
                sine = -sine;
            Scale(&u, &particle->axis2, cosine);
            Scale(&scaled, &particle->axis1, sine);
            Add(&u, &u, &scaled);
            Scale(&v, &particle->axis2, -sine);
            Scale(&scaled, &particle->axis1, cosine);
            Add(&v, &v, &scaled);

            if (particle->position.y <= head->floor) {
                if (impact != 0) {
                    Vec2 axis, normal;
                    float x = particle->axis2.x;
                    float z = particle->axis2.z;
                    float inverse = 1.0f / __builtin_sqrtf(x * x + z * z);
                    axis.x = inverse * x;
                    axis.y = inverse * z;
                    normal.x = axis.y;
                    normal.y = -axis.x;
                    particle->position.y = head->floor;
                    head->floor += 0.0f;
                    func_22DE18(impact, particle, &axis, &normal);
                }
                if (particle != first) {
                    *particle = *--end;
                    continue;
                }
                ++first;
            } else {
                Vec3 back, front, p0, p1, p2, p3;
                Scale(&u, &u, particle->half_u);
                Scale(&v, &v, particle->half_v);
                Subtract(&back, &particle->position, &u);
                Add(&front, &particle->position, &u);
                Subtract(&p0, &back, &v);
                Add(&p1, &back, &v);
                Subtract(&p2, &front, &v);
                Add(&p3, &front, &v);

                WriteVertex(cursor + 0, &p0, 0.0f, 0.0f, 0.0f);
                WriteVertex(cursor + 1, &p0, 0.0f, 0.0f, 127.5f);
                WriteVertex(cursor + 2, &p1, 0.0f, 1.0f, 127.5f);
                WriteVertex(cursor + 3, &p2, 1.0f, 0.0f, 127.5f);
                WriteVertex(cursor + 4, &p3, 1.0f, 1.0f, 127.5f);
                WriteVertex(cursor + 5, &p3, 1.0f, 1.0f, 0.0f);
                cursor += 6;
            }
            ++particle;
        } while (particle != end);
        list->count = end - first;
        list->first = first - list->particles;
    }
    return cursor - vertices;
}
