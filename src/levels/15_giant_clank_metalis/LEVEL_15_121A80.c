/* RAC5 role
 * Symbol: func_121A80
 * Name: WritePointVertices
 * Kind: descriptive
 * Subsystem: Particles / Draw
 * Confidence: high
 * Behavior: Vertex callback of a particle system. It writes one 48-byte
 *   vertex with the position and the color of each particle and lowers the
 *   packed color by the step of the particle. A particle whose alpha byte is
 *   zero is replaced by the last one of its block. When the vertex array is
 *   too small the block count is cut. Returns the number of vertices written.
 * Evidence: No direct call exists: LEVEL_15:0x121CF0 registers this address
 *   with a record size of 20 bytes. The vertex layout and the capacity test
 *   are those of the other vertex callbacks. Which effect uses this system is
 *   not known, and the last argument is not read.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x121A80, LEVEL_21.REL + 0x121A80; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x121A80 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float u;
    float v;
    float q;
    int pad0C;
    float r, g, b, a;
    float x;
    float y;
    float z;
    float w;
} Vertex;

typedef struct {
    Vec3 position;
    unsigned int color;
    unsigned int step;
} Particle;

typedef struct Block {
    struct Block *previous;
    struct Block *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Block;

#define SET_VERTEX(vertex, color, px, py, pz)                       \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 54 of 156 words differ */ \
        Vertex *out = (vertex);                                     \
        out->u = 0.0f;                                              \
        out->v = 0.0f;                                              \
        out->q = 1.0f;                                              \
        out->r = ((color) & 0xFF) * 0.5f;                           \
        out->g = (((color) & 0xFF00) >> 8) * 0.5f;                  \
        out->b = (((color) & 0xFF0000) >> 16) * 0.5f;               \
        out->a = (((color) & 0xFF000000) >> 24) * 0.5f;             \
        out->x = (px);                                              \
        out->y = (py);                                              \
        out->z = (pz);                                              \
        out->w = 1.0f;                                              \
    } while (0)

int func_121A80(Vertex *vertices, int capacity, Block *list, void *context)
{
    Vertex *vertex = vertices;
    Vertex *limit = vertices + capacity;
    Block *block;

    for (block = list->next; block != list; block = block->next) {
        Particle *first;
        Particle *particle;
        Particle *end;

        if (limit - vertex < block->count) {
            block->count = limit - vertex;
            if (block->count == 0) {
                continue;
            }
        }
        first = block->particles + block->first;
        end = first + block->count;
        particle = first;
        do {
            unsigned int color = particle->color;

            if ((color & 0xFF000000) == 0) {
                end--;
                *particle = *end;
            } else {
                float x = particle->position.x;
                float y = particle->position.y;
                float z = particle->position.z;

                particle->color = color - particle->step;
                SET_VERTEX(vertex, color, x, y, z);
                vertex++;
                particle++;
            }
        } while (particle != end);
        block->count = end - first;
    }
    return vertex - vertices;
}
