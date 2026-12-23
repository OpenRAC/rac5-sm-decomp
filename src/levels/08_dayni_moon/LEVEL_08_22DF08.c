/* RAC5 role
 * Symbol: func_22DF08
 * Name: DrawGroundQuads
 * Kind: descriptive
 * Subsystem: Particles / Quad
 * Confidence: high
 * Behavior: Draw callback of a particle group. It lowers the life of every
 *   quad by one ninetieth and removes a finished one: the first one by moving
 *   the start of the batch, any other one by copying the last quad over it.
 *   For every other quad it writes a strip of six world-space vertices from
 *   the four stored corners and the common height, white with an alpha that
 *   follows the life; the first and the last vertex have no color. A batch
 *   that does not fit is shortened. Returns the number of vertices written.
 *   The context argument is not read.
 * Evidence: The accepted LEVEL_08:0x22D368 registers this address for
 *   records of 40 bytes, and LEVEL_08:0x22DE18 fills the corners, the height
 *   and the life of 1 that are read here; no direct call exists. The effect
 *   that owns the quads is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x22DF08; one complete USA placement
 */

/* LEVEL_08.REL:0x22DF08 */
typedef struct {
    float u, v, q, pad_0C;
    float red, green, blue, alpha;
    float x, y, z, w;
} Vertex;

typedef struct {
    float x, z;
} Point;

typedef struct {
    float y;
    Point corners[4];
    float life;
} Quad;

typedef struct Batch {
    struct Batch *previous;
    struct Batch *next;
    Quad *quads;
    unsigned short first;
    unsigned short count;
} Batch;

#define SET_VERTEX(VERTEX, S, T, COLOR, X, Y, Z) \
    do { \
        Vertex *vertex = (VERTEX); \
 \
        vertex->u = (S); \
        vertex->v = (T); \
        vertex->q = 1.0f; \
        vertex->red = ((COLOR) & 0xFF) * 0.5f; \
        vertex->green = (((COLOR) & 0xFF00) >> 8) * 0.5f; \
        vertex->blue = (((COLOR) & 0xFF0000) >> 16) * 0.5f; \
        vertex->alpha = (((COLOR) & 0xFF000000) >> 24) * 0.5f; \
        vertex->x = (X); \
        vertex->y = (Y); \
        vertex->z = (Z); \
        vertex->w = 1.0f; \
    } while (0)

int func_22DF08(Vertex *vertices, int capacity, Batch *list, void *context)
{
    Vertex *out = vertices;
    Vertex *end = vertices + capacity;
    Batch *batch;

    for (batch = list->next; batch != list; batch = batch->next) {
        Quad *first;
        Quad *last;
        Quad *quad;

        if (end - out < batch->count * 6) {
            batch->count = (end - out) / 6;
            if (batch->count == 0)
                continue;
        }
        first = batch->quads + batch->first;
        last = first + batch->count;
        quad = first;
        do {
            quad->life -= 0.011111111f;
            if (quad->life <= 0.0f) {
                if (quad == first) {
                    first++;
                    quad++;
                } else {
                    *quad = *--last;
                }
            } else {
                unsigned int color = ((int)(quad->life * 255.9f) << 24) | 0xFFFFFF;

                do {
                    Vertex *v = out;

                    SET_VERTEX(v + 0, 0.0f, 0.0f, 0, quad->corners[0].x, quad->y, quad->corners[0].z);
                    SET_VERTEX(v + 1, 0.0f, 0.0f, color, quad->corners[0].x, quad->y, quad->corners[0].z);
                    SET_VERTEX(v + 2, 0.0f, 1.0f, color, quad->corners[1].x, quad->y, quad->corners[1].z);
                    SET_VERTEX(v + 3, 1.0f, 0.0f, color, quad->corners[2].x, quad->y, quad->corners[2].z);
                    SET_VERTEX(v + 4, 1.0f, 1.0f, color, quad->corners[3].x, quad->y, quad->corners[3].z);
                    SET_VERTEX(v + 5, 1.0f, 1.0f, 0, quad->corners[3].x, quad->y, quad->corners[3].z);
                } while (0);
                out += 6;
                quad++;
            }
        } while (quad != last);
        batch->count = last - first;
        batch->first = first - batch->quads;
    }
    return out - vertices;
}
