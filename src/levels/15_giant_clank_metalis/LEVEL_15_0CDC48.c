/* RAC5 role
 * Symbol: func_0CDC48
 * Name: DrawEnvelopeQuads
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Draw callback of a particle group. For every particle it takes
 *   the remaining time, not below zero, moves the stored position along the
 *   velocity by it, computes the size and the color from the envelope the
 *   particle points to, and writes a square spanned by the two stored axes as
 *   a strip of six vertices; the first and the last vertex have no color. A
 *   batch that does not fit is shortened. Returns the number of vertices
 *   written. The context argument is not read.
 * Evidence: The accepted LEVEL_15:0x0CE3E0 registers this address with the
 *   update callback LEVEL_15:0x0CDB20 for records of 56 bytes; no direct call
 *   exists. The envelope is the record that LEVEL_01:0x0FE170 reads for
 *   sprites, and the square is written like the decals of LEVEL_01:0x1DD3F8.
 *   The effect that uses it is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0CDC48, LEVEL_21.REL + 0x0CDC48; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0CDC48 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 position;
    Vec3 side;
    Vec3 front;
} Frame;

typedef struct {
    char pad_00[0x20];
    float size;
    float size_change;
    float red;
    float red_change;
    float green;
    float green_change;
    float blue;
    float blue_change;
    float alpha_change;
    float fade_rate;
} Envelope;

typedef struct {
    float time;
    Frame frame;
    Vec3 velocity;
    Envelope *envelope;
} Particle;

typedef struct Batch {
    struct Batch *previous;
    struct Batch *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Batch;

typedef struct {
    float u, v, q, pad_0C;
    float red, green, blue, alpha;
    float x, y, z, w;
} Vertex;

static __inline__ float Max(float a, float b)
{
    return (a + b + __builtin_fabsf(b - a)) * 0.5f;
}

static __inline__ float Min(float a, float b)
{
    return (a + b - __builtin_fabsf(b - a)) * 0.5f;
}

/* The two halves of the word are the texture corner. */
static __inline__ void SetTexture(Vertex *vertex, unsigned int uv)
{
    vertex->u = uv & 0xFFFF;
    vertex->v = (uv >> 16) & 0xFFFF;
    vertex->q = 1.0f;
}

#define SET_VERTEX(VERTEX, UV, C, X, Y, Z) \
    do { \
        Vertex *vertex = (VERTEX); \
 \
        SetTexture(vertex, UV); \
        vertex->red = ((C) & 0xFF) * 0.5f; \
        vertex->green = (((C) & 0xFF00) >> 8) * 0.5f; \
        vertex->blue = (((C) & 0xFF0000) >> 16) * 0.5f; \
        vertex->alpha = (((C) & 0xFF000000) >> 24) * 0.5f; \
        vertex->x = (X); \
        vertex->y = (Y); \
        vertex->z = (Z); \
        vertex->w = 1.0f; \
    } while (0)

/* Writes a strip of two triangles between two invisible vertices. */
static __inline__ void WriteQuad(Vertex *out, float x, float y, float z, const Vec3 *side, const Vec3 *front, float size, unsigned int color)
{
    float side_x = side->x * size;
    float side_y = side->y * size;
    float side_z = side->z * size;
    float front_x = front->x * size;
    float front_y = front->y * size;
    float front_z = front->z * size;
    float x0 = x - side_x - front_x;
    float y0 = y - side_y - front_y;
    float z0 = z - side_z - front_z;
    float x1 = x - side_x + front_x;
    float y1 = y - side_y + front_y;
    float z1 = z - side_z + front_z;
    float x2 = x + side_x - front_x;
    float y2 = y + side_y - front_y;
    float z2 = z + side_z - front_z;
    float x3 = x + side_x + front_x;
    float y3 = y + side_y + front_y;
    float z3 = z + side_z + front_z;
    Vertex *v = out;

    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 84 of 485 words differ */
        SET_VERTEX(v + 0, 0, 0, x0, y0, z0);
        SET_VERTEX(v + 1, 0, color, x0, y0, z0);
        SET_VERTEX(v + 2, 0x10000, color, x1, y1, z1);
        SET_VERTEX(v + 3, 1, color, x2, y2, z2);
        SET_VERTEX(v + 4, 0x10001, color, x3, y3, z3);
        SET_VERTEX(v + 5, 0x10001, 0, x3, y3, z3);
    } while (0);
}

int func_0CDC48(Vertex *vertices, int capacity, Batch *list, void *context)
{
    Vertex *out = vertices;
    Vertex *end = vertices + capacity;
    Batch *batch;

    for (batch = list->next; batch != list; batch = batch->next) {
        Particle *particle;
        Particle *last;

        if (end - out < batch->count * 6) {
            batch->count = (end - out) / 6;
            if (batch->count == 0)
                continue;
        }
        particle = batch->particles + batch->first;
        last = particle + batch->count;
        do {
            Envelope *envelope = particle->envelope;
            float time = Max(particle->time, 0.0f);
            float x = particle->frame.position.x + particle->velocity.x * time;
            float y = particle->frame.position.y + particle->velocity.y * time;
            float z = particle->frame.position.z + particle->velocity.z * time;
            float size = envelope->size + envelope->size_change * time;
            float fade = Min(envelope->fade_rate * time, 1.0f);
            float red = envelope->red + envelope->red_change * fade;
            float green = envelope->green + envelope->green_change * fade;
            float blue = envelope->blue + envelope->blue_change * fade;
            float alpha = envelope->alpha_change * fade;
            unsigned int color = ((int)alpha << 24) | ((int)blue << 16) | ((int)green << 8) | (int)red;

            WriteQuad(out, x, y, z, &particle->frame.side, &particle->frame.front, size, color);
            out += 6;
        } while (++particle != last);
    }
    return out - vertices;
}
