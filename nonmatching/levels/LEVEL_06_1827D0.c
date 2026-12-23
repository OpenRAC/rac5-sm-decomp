/* RAC5 role
 * Symbol: func_1827D0
 * Name: UpdateGrowingSquares
 * Kind: descriptive
 * Subsystem: Particles / Render callback
 * Confidence: high
 * Behavior: Moves every particle of a list of batches by one frame: it
 *   lowers the life by one, adds 0.005 to the size, replaces a dead
 *   particle by the last one of its batch and lets the color fade out
 *   during the last 15 frames. For each living particle it writes six
 *   vertices of a flat square around its position, perpendicular to its
 *   direction and rotated by its stored cosine and sine, as long as there
 *   is room. It returns the number of vertices written.
 * Evidence: The accepted function at LEVEL_06:0x183080 registers this
 *   address as the callback for 44-byte particles. The square axes are
 *   cross products of D_00206D08, the up vector, and the direction at
 *   offset 0x10. The vertex layout and the batch list are those of the
 *   exact callbacks LEVEL_01:0x1E2A98 and LEVEL_04:0x1FD8E8. Which effect
 *   uses it is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x1827D0; 1 USA placements
 */

/* USA LEVEL_06.REL:0x1827D0, 2224 bytes, 1 placement; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Compiled 2224 bytes; 4 differing words by position, 4 after alignment; first difference
 * +0x2CC. No matching credit.
 * Remaining difference: two exchanged pairs: retail subtracts for x0 before y0 in the first
 * corner. The order x, y, z of the source gives every instruction in place but exchanges
 * $f4 and $f5, because one slot at the head of the block is filled by the load of the
 * cosine while the product with D_00206D08.x waits for its load. About 400 orders of the
 * cross product, the direction and the view reads confirm the order x, y, z.
 * Reopen with a form that loads D_00206D08.x earlier or has one more instruction before the
 * product of z and dx.
 */
/* LEVEL_06:0x1827D0 -- moves growing ring particles by one frame, removes the dead ones, fades the old ones and writes a flat square turned to the direction of each particle as a six-vertex strip. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned int color;
    Vec3 position;
    Vec3 direction;
    float size;
    float cosine;
    float sine;
    float life;
} Particle;

typedef struct Batch {
    struct Batch *previous;
    struct Batch *next;
    Particle *records;
    unsigned short first;
    unsigned short count;
} Batch;

typedef struct {
    float u, v, q, pad_0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

extern Vec3 D_00206D08;

#define SET_TEXTURE(vertex, s, t) \
    (vertex)->u = (s); \
    (vertex)->v = (t); \
    (vertex)->q = 1.0f

#define CLEAR_COLOR(vertex) \
    (vertex)->r = 0.0f; \
    (vertex)->g = 0.0f; \
    (vertex)->b = 0.0f; \
    (vertex)->a = 0.0f

#define SET_COLOR(vertex, color) \
    (vertex)->r = ((color) & 0xFF) * 0.5f; \
    (vertex)->g = (((color) & 0xFF00) >> 8) * 0.5f; \
    (vertex)->b = (((color) & 0xFF0000) >> 16) * 0.5f; \
    (vertex)->a = (((color) & 0xFF000000) >> 24) * 0.5f

#define SET_POSITION(vertex, left, top, depth) \
    (vertex)->x = (left); \
    (vertex)->y = (top); \
    (vertex)->z = (depth); \
    (vertex)->w = 1.0f

#define SET_VERTEX(vertex, s, t, color, left, top, depth) \
    do { \
        Vertex *corner = (vertex); \
        SET_TEXTURE(corner, s, t); \
        SET_COLOR(corner, color); \
        SET_POSITION(corner, left, top, depth); \
    } while (0)

#define SET_CLEAR_VERTEX(vertex, s, t, left, top, depth) \
    do { \
        SET_TEXTURE(vertex, s, t); \
        CLEAR_COLOR(vertex); \
        SET_POSITION(vertex, left, top, depth); \
    } while (0)

static __inline__ const float *Larger(const float *a, const float *b)
{
    return *b < *a ? a : b;
}

static __inline__ float Max(float a, float b)
{
    return *Larger(&a, &b);
}

int func_1827D0(Vertex *vertices, int capacity, Batch *list)
{
    Vertex *out = vertices;
    Vertex *end = vertices + capacity;
    Batch *batch;
    Batch *next;

    for (batch = list->next, next = batch->next; batch != list; batch = next, next = batch->next) {
        Particle *particle = batch->records + batch->first;
        Particle *stop = particle + batch->count;

        do {
            particle->life -= 1.0f;
            particle->size += 0.005f;
            if (particle->life <= 0.0f) {
                stop--;
                *particle = *stop;
            } else {
                if (particle->life < 15.0f)
                    particle->color = ((int)Max(((particle->color >> 24) & 0xFF) - 17.0f, 0.0f) << 24) | 0xFFFFCC;
                if (end - out >= 6) {
                    unsigned int color = particle->color;
                    const Vec3 *direction = &particle->direction;
                    Vertex *strip;
                    float outer = particle->size * (particle->cosine + particle->sine);
                    float inner = particle->size * (particle->cosine - particle->sine);
                    float x = particle->position.x;
                    float y = particle->position.y;
                    float z = particle->position.z;
                    float dx = direction->x;
                    float dy = direction->y;
                    float dz = direction->z;
                    float right_x = D_00206D08.y * dz - D_00206D08.z * dy;
                    float right_y = D_00206D08.z * dx - D_00206D08.x * dz;
                    float right_z = D_00206D08.x * dy - D_00206D08.y * dx;
                    float up_x = dy * right_z - dz * right_y;
                    float up_y = dz * right_x - dx * right_z;
                    float up_z = dx * right_y - dy * right_x;
                    float outer_right_x = outer * right_x;
                    float outer_right_y = outer * right_y;
                    float outer_right_z = outer * right_z;
                    float inner_right_x = inner * right_x;
                    float inner_right_y = inner * right_y;
                    float inner_right_z = inner * right_z;
                    float outer_up_x = outer * up_x;
                    float outer_up_y = outer * up_y;
                    float outer_up_z = outer * up_z;
                    float inner_up_x = inner * up_x;
                    float inner_up_y = inner * up_y;
                    float inner_up_z = inner * up_z;
                    float y0 = y - outer_right_y - inner_up_y;
                    float x0 = x - outer_right_x - inner_up_x;
                    float z0 = z - outer_right_z - inner_up_z;
                    float x1 = x + inner_right_x - outer_up_x;
                    float y1 = y + inner_right_y - outer_up_y;
                    float z1 = z + inner_right_z - outer_up_z;
                    float x2 = x - inner_right_x + outer_up_x;
                    float y2 = y - inner_right_y + outer_up_y;
                    float z2 = z - inner_right_z + outer_up_z;
                    float x3 = x + outer_right_x + inner_up_x;
                    float y3 = y + outer_right_y + inner_up_y;
                    float z3 = z + outer_right_z + inner_up_z;

                    strip = out;
                    SET_CLEAR_VERTEX(strip, 0.0f, 0.0f, x0, y0, z0);
                    SET_VERTEX(strip + 1, 0.0f, 0.0f, color, x0, y0, z0);
                    SET_VERTEX(strip + 2, 0.0f, 1.0f, color, x1, y1, z1);
                    SET_VERTEX(strip + 3, 1.0f, 0.0f, color, x2, y2, z2);
                    SET_VERTEX(strip + 4, 1.0f, 1.0f, color, x3, y3, z3);
                    SET_CLEAR_VERTEX(strip + 5, 1.0f, 1.0f, x3, y3, z3);
                    out += 6;
                }
                particle++;
            }
        } while (particle != stop);
        batch->count = stop - (batch->records + batch->first);
    }
    return out - vertices;
}
