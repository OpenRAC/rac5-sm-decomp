/* RAC5 role
 * Symbol: func_124D10
 * Name: UpdateAndTessellateRingParticles
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Batch callback of the ring particles. It lowers the life of
 *   every particle by the step of its configuration and replaces a dead one by
 *   the last one. A living particle moves outward along its up axis while its
 *   size grows; its light and alpha follow a fade at the end of the life. It
 *   is written as a textured rectangle in the world, spanned by its two axes,
 *   as six strip vertices of which the first and the last are invisible. The
 *   function stores the new batch count and returns the number of vertices
 *   written.
 * Evidence: No direct call exists; LEVEL_15:0x1258D8 registers this address
 *   for 48-byte particles, and the accepted LEVEL_15:0x125990 fills the record
 *   with the life, a position, two axes, one of two words and the
 *   configuration. The accepted LEVEL_15:0x125938 computes the four derived
 *   values at 0x34 to 0x40 of the configuration. The word at 0x28, called a
 *   color there, holds the four texture corners as bit pairs, which are taken
 *   with one mask and three shifts.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x124D10, LEVEL_21.REL + 0x124D10; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x124D10 */
typedef struct {
    float u, v, q, pad_0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float duration;
    float fade;
    float half_width;
    float half_height;
    float distance;
    float start_size;
    float end_size;
    float start_light;
    float end_light;
    unsigned int color;
    char pad_28[0xC];
    float step;
    float growth;
    float fade_rate;
    float light_range;
} Config;

typedef struct {
    float left;
    Vec3 position;
    Vec3 across;
    Vec3 along;
    unsigned int corners;
    Config *config;
} Particle;

typedef struct Batch {
    struct Batch *previous;
    struct Batch *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Batch;

#define SET_TEXTURE(vertex, texture) \
    (vertex)->u = (float)((texture) & 0xFFFF) * 0.000030517578125f; \
    (vertex)->v = (float)(((texture) >> 16) & 0xFFFF) * 0.000030517578125f; \
    (vertex)->q = 1.0f

#define SET_COLOR(vertex, color) \
    (vertex)->r = (float)((color) & 0xFF) * 0.5f; \
    (vertex)->g = (float)(((color) & 0xFF00) >> 8) * 0.5f; \
    (vertex)->b = (float)(((color) & 0xFF0000) >> 16) * 0.5f; \
    (vertex)->a = (float)(((color) & 0xFF000000) >> 24) * 0.5f

#define SET_POSITION(vertex, px, py, pz) \
    (vertex)->x = (px); \
    (vertex)->y = (py); \
    (vertex)->z = (pz); \
    (vertex)->w = 1.0f

#define SET_VERTEX(vertex, address, texture, color, px, py, pz) \
    do { \
        (vertex) = (address); \
        SET_TEXTURE(vertex, texture); \
        SET_COLOR(vertex, color); \
        SET_POSITION(vertex, px, py, pz); \
    } while (0)

static __inline__ float Min(float a, float b)
{
    return (a + b - __builtin_fabsf(b - a)) * 0.5f;
}

/* Scales the three colors by the light and the alpha by the fade of the particle. */
static __inline__ unsigned int Shade(unsigned int color, float light, float fade)
{
    float red = (float)(color & 0xFF) * light;
    float green = (float)((color >> 8) & 0xFF) * light;
    float blue = (float)((color >> 16) & 0xFF) * light;
    float alpha = (float)((color >> 24) & 0xFF) * fade;

    return (int)alpha << 24 | (int)blue << 16 | (int)green << 8 | (int)red;
}

int func_124D10(Vertex *out, int capacity, Batch *head, void *context)
{
    Vertex *vertex = out;
    Vertex *end = out + capacity;
    Batch *batch;

    for (batch = head->next; batch != head; batch = batch->next) {
        Particle *particle;
        Particle *last;
        int room = end - vertex;

        if (room < batch->count * 6) {
            batch->count = room / 6;
            if (batch->count == 0)
                continue;
        }
        particle = batch->particles + batch->first;
        last = particle + batch->count;
        do {
            float left = particle->left;
            Config *config;
            const Vec3 *along;
            float age, size, distance, fade, light, width, height;
            float x, y, z;
            float across_x, across_y, across_z, along_x, along_y, along_z;
            float x0, y0, z0, x1, y1, z1, x2, y2, z2, x3, y3, z3;
            unsigned int color, corners, texture0, texture1, texture2, texture3;
            Vertex *corner;
            Vertex *final;

            if (left < 0.0f) {
                last--;
                *particle = *last;
                continue;
            }
            config = particle->config;
            along = &particle->along;
            age = 1.0f - left;
            particle->left = left - config->step;
            size = config->start_size + config->growth * age;
            width = config->half_width * size;
            height = config->half_height * size;
            distance = config->distance * size;
            x = particle->position.x + along->x * distance;
            y = particle->position.y + along->y * distance;
            z = particle->position.z + along->z * distance;
            fade = Min(config->fade_rate * left, 1.0f);
            light = config->end_light - config->light_range * fade;
            color = Shade(config->color, light, fade);
            corners = particle->corners;
            texture0 = corners & 0xC0008000;
            texture1 = (corners << 2) & 0xC0008000;
            texture2 = (corners << 4) & 0xC0008000;
            texture3 = (corners << 6) & 0xC0008000;
            across_x = particle->across.x * width;
            across_y = particle->across.y * width;
            across_z = particle->across.z * width;
            along_x = particle->along.x * height;
            along_y = particle->along.y * height;
            along_z = particle->along.z * height;
            x0 = x - across_x - along_x;
            y0 = y - across_y - along_y;
            z0 = z - across_z - along_z;
            x1 = x - across_x + along_x;
            y1 = y - across_y + along_y;
            z1 = z - across_z + along_z;
            x2 = x + across_x - along_x;
            y2 = y + across_y - along_y;
            z2 = z + across_z - along_z;
            x3 = x + across_x + along_x;
            y3 = y + across_y + along_y;
            z3 = z + across_z + along_z;
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 86 of 753 words differ */
                SET_VERTEX(corner, vertex, texture0, 0, x0, y0, z0);
                SET_VERTEX(corner, vertex + 1, texture0, color, x0, y0, z0);
                SET_VERTEX(corner, vertex + 2, texture1, color, x1, y1, z1);
                SET_VERTEX(corner, vertex + 3, texture2, color, x2, y2, z2);
                SET_VERTEX(corner, vertex + 4, texture3, color, x3, y3, z3);
                SET_VERTEX(final, vertex + 5, texture3, 0, x3, y3, z3);
            } while (0);
            vertex += 6;
            particle++;
        } while (particle != last);
        batch->count = last - (batch->particles + batch->first);
    }
    return vertex - out;
}
