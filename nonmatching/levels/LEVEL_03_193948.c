/* USA LEVEL_03.REL at 0x193948. 1048 of 972 bytes linked. The first
 * differing word is +0x0. Recover the vertex packet copy order and temporary
 * vector live ranges around the capacity test.
 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vertex {
    float s, t, q;
    unsigned int reserved_0c;
    float red, green, blue, alpha;
    Vec3 position;
    float w;
} Vertex;

typedef struct Actor {
    char reserved_00[0x34];
    float height;
    char reserved_38[0x2C];
    unsigned int flags;
} Actor;

typedef struct Particle {
    Vec3 position;
    float extent, skew;
    Actor *actor;
} Particle;

typedef struct Group {
    unsigned int reserved_00;
    struct Group *next;
    Particle *storage;
    unsigned short first, count;
} Group;

extern Vec3 D_00230D88;
extern Vec3 D_00230DA8;

static __inline__ void write_vertex(Vertex *out, float s, float t, const Vec3 *position,
                                    float intensity, float alpha)
{
    out->s = s;
    out->t = t;
    out->q = 1.0f;
    out->red = intensity;
    out->green = intensity;
    out->blue = intensity;
    out->alpha = alpha;
    out->position.x = position->x;
    out->position.y = position->y;
    out->position.z = position->z;
    out->w = 1.0f;
}

int func_193948(Vertex *buffer, int capacity, Group *head)
{
    Vertex *out = buffer;
    Vertex *limit = buffer + capacity;
    Group *group = head->next;

    while (group != head) {
        Group *next = group->next;
        Particle *first = group->storage + group->first;
        Particle *end = first + group->count;
        Particle *particle = first;

        do {
            float height = particle->actor->height + 0.1f;
            particle->position.y = height;
            if (particle->actor->flags & 0x20) {
                --end;
                *particle = *end;
                continue;
            }

            if (limit - out >= 6) {
                const Vec3 *u = &D_00230D88;
                const Vec3 *v = &D_00230DA8;
                Vec3 x, y;
                Vec3 a, b, c, d;
                float width = (particle->extent - particle->skew) * 3.0f;
                float length = (particle->extent + particle->skew) * 3.0f;

                x.x = v->y * u->z - v->z * u->y;
                x.y = v->z * u->x - v->x * u->z;
                x.z = v->x * u->y - v->y * u->x;
                y.x = u->y * x.z - u->z * x.y;
                y.y = u->z * x.x - u->x * x.z;
                y.z = u->x * x.y - u->y * x.x;

                a.x = (particle->position.x - length * x.x) - width * y.x;
                a.y = (height - length * x.y) - width * y.y;
                a.z = (particle->position.z - length * x.z) - width * y.z;
                b.x = (particle->position.x + width * x.x) - length * y.x;
                b.y = (height + width * x.y) - length * y.y;
                b.z = (particle->position.z + width * x.z) - length * y.z;
                c.x = (particle->position.x - width * x.x) + length * y.x;
                c.y = (height - width * x.y) + length * y.y;
                c.z = (particle->position.z - width * x.z) + length * y.z;
                d.x = (particle->position.x + length * x.x) + width * y.x;
                d.y = (height + length * x.y) + width * y.y;
                d.z = (particle->position.z + length * x.z) + width * y.z;

                write_vertex(out, 0.0f, 0.0f, &a, 0.0f, 0.0f);
                write_vertex(out + 1, 0.0f, 0.0f, &a, 8.5f, 127.5f);
                write_vertex(out + 2, 0.0f, 1.0f, &b, 8.5f, 127.5f);
                write_vertex(out + 3, 1.0f, 0.0f, &c, 8.5f, 127.5f);
                write_vertex(out + 4, 1.0f, 1.0f, &d, 8.5f, 127.5f);
                write_vertex(out + 5, 1.0f, 1.0f, &d, 0.0f, 0.0f);
                out += 6;
            }

            ++particle;
        } while (particle != end);

        group->count = end - (group->storage + group->first);
        group = next;
    }

    return out - buffer;
}
