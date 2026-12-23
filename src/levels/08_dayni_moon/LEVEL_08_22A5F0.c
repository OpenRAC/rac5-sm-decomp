/* RAC5 role
 * Symbol: func_22A5F0
 * Name: UpdateAndTessellateFlatSquares
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Batch callback of a particle effect. It lowers the time left of
 *   every particle by the step of its profile and replaces a particle whose
 *   time is over by the last one. Every other particle becomes a square in the
 *   world, spanned by its two side vectors times the time left and the size,
 *   with the color of the profile and an alpha that rises as the time runs
 *   out. Each square gives six strip vertices, the first and the last
 *   invisible. It stores the new batch count and returns the number of
 *   vertices written.
 * Evidence: No direct call exists; LEVEL_01:0x1E5F10 registers this address
 *   for 44-byte particles. The profile is the record that the accepted
 *   LEVEL_01:0x1E5E98 prepares: the step at 0x0C is one over the duration, and
 *   0x10 and 0x14 are the color and the alpha of the packed word. The strip
 *   has the layout of the accepted LEVEL_01:0x1DD3F8. Which effect uses this
 *   callback is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x22A5F0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x22A5F0 */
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
    float size;
    unsigned int packed_color;
    float step;
    unsigned int color;
    float alpha;
} Profile;

typedef struct {
    float left;
    Vec3 position;
    Profile *profile;
    Vec3 right;
    Vec3 up;
} Particle;

typedef struct Batch {
    struct Batch *previous;
    struct Batch *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Batch;

/* Every macro writes its fields together, as in the other strip writers of this module. */
#define SET_TEXTURE(vertex, left, top) \
    (vertex)->u = (left); \
    (vertex)->v = (top); \
    (vertex)->q = 1.0f

#define SET_COLOR(vertex, color) \
    (vertex)->r = ((color) & 0xFF) * 0.5f; \
    (vertex)->g = (((color) & 0xFF00) >> 8) * 0.5f; \
    (vertex)->b = (((color) & 0xFF0000) >> 16) * 0.5f; \
    (vertex)->a = (((color) & 0xFF000000) >> 24) * 0.5f

#define SET_NO_COLOR(vertex) \
    (vertex)->r = 0.0f; \
    (vertex)->g = 0.0f; \
    (vertex)->b = 0.0f; \
    (vertex)->a = 0.0f

#define SET_POSITION(vertex, px, py, pz) \
    (vertex)->x = (px); \
    (vertex)->y = (py); \
    (vertex)->z = (pz); \
    (vertex)->w = 1.0f

/* Fills one visible vertex. */
#define WRITE_CORNER(vertex, address, left, top, color, px, py, pz) \
    do { \
        (vertex) = (address); \
        SET_TEXTURE(address, left, top); \
        SET_COLOR(vertex, color); \
        SET_POSITION(vertex, px, py, pz); \
    } while (0)

/* Fills an invisible vertex. */
#define WRITE_HIDDEN(vertex, left, top, px, py, pz) \
    do { \
        SET_TEXTURE(vertex, left, top); \
        SET_NO_COLOR(vertex); \
        SET_POSITION(vertex, px, py, pz); \
    } while (0)

/* Fills the visible vertex that follows the start of the strip; its fields are written through the new pointer. */
#define WRITE_FIRST_CORNER(vertex, address, left, top, color, px, py, pz) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 20 of 468 words differ */ \
        (vertex) = (address); \
        SET_TEXTURE(vertex, left, top); \
        SET_COLOR(vertex, color); \
        SET_POSITION(vertex, px, py, pz); \
    } while (0)

/* The two ends of a strip are invisible vertices. The macros are nested: a strip starts or stops with an end vertex,
   and an end vertex is a hidden vertex. Every level is a block around the same eleven stores. */
#define WRITE_END(vertex, left, top, px, py, pz) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it 76 of 468 words differ */ \
        WRITE_HIDDEN(vertex, left, top, px, py, pz); \
    } while (0)

#define START_STRIP(vertex, px, py, pz) \
    { \
        WRITE_END(vertex, 0.0f, 0.0f, px, py, pz); \
    }

#define STOP_STRIP(vertex, px, py, pz) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it 76 of 468 words differ */ \
        WRITE_END(vertex, 1.0f, 1.0f, px, py, pz); \
    } while (0)

int func_22A5F0(Vertex *out, int capacity, Batch *head, void *context)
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
            Profile *profile = particle->profile;
            float left = particle->left - profile->step;
            float size;
            float alpha;
            float right_x, right_y, right_z, up_x, up_y, up_z;
            float x0, y0, z0, x1, y1, z1, x2, y2, z2, x3, y3, z3;
            unsigned int color;
            Vertex *first;
            Vertex *corner;

            if (left < 0.0f) {
                last--;
                *particle = *last;
                continue;
            }
            particle->left = left;
            size = left * profile->size;
            alpha = profile->alpha * (1.0f - left);
            right_x = size * particle->right.x;
            right_y = size * particle->right.y;
            right_z = size * particle->right.z;
            up_x = size * particle->up.x;
            up_y = size * particle->up.y;
            up_z = size * particle->up.z;
            x0 = particle->position.x - right_x - up_x;
            y0 = particle->position.y - right_y - up_y;
            z0 = particle->position.z - right_z - up_z;
            x1 = particle->position.x - right_x + up_x;
            y1 = particle->position.y - right_y + up_y;
            z1 = particle->position.z - right_z + up_z;
            x2 = particle->position.x + right_x - up_x;
            y2 = particle->position.y + right_y - up_y;
            z2 = particle->position.z + right_z - up_z;
            x3 = particle->position.x + right_x + up_x;
            y3 = particle->position.y + right_y + up_y;
            z3 = particle->position.z + right_z + up_z;
            color = profile->color | ((int)alpha << 24);
            START_STRIP(vertex, x0, y0, z0);
            WRITE_FIRST_CORNER(first, vertex + 1, 0.0f, 0.0f, color, x0, y0, z0);
            WRITE_CORNER(corner, vertex + 2, 0.0f, 1.0f, color, x1, y1, z1);
            WRITE_CORNER(corner, vertex + 3, 1.0f, 0.0f, color, x2, y2, z2);
            WRITE_CORNER(corner, vertex + 4, 1.0f, 1.0f, color, x3, y3, z3);
            STOP_STRIP(vertex + 5, x3, y3, z3);
            vertex += 6;
            particle++;
        } while (particle != last);
        batch->count = last - (batch->particles + batch->first);
    }
    return vertex - out;
}
