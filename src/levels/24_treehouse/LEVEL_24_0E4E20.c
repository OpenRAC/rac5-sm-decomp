/* RAC5 role
 * Symbol: func_0E4E20
 * Name: DrawScrollingBoxes
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Draw callback of a particle type whose particles are boxes. A
 *   box ends when its time is over or, when it is bound to an object, when
 *   that object has one of two flags; it is then dropped from its batch. For
 *   each other box it scrolls the texture offsets, computes two opposite
 *   corners from the center, three axes and the size, and writes 22 strip
 *   vertices for the upper side, the four sides around it and the lower side
 *   in the color of the box. Batches that do not fit are cut. Returns the
 *   number of vertices written.
 * Evidence: No direct call exists: LEVEL_04:0x0F45C8 registers this function
 *   with a record size of 64 bytes. LEVEL_04:0x0F4628 fills the record with
 *   the position, the size, the axes, the color and the texture values, and
 *   LEVEL_04:0x0F4718 adds the owner and sets the byte at 0x3C. The two owner
 *   flags are not identified.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0E4E20; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0E4E20 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float u, v, q;
    int pad_0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

typedef struct {
    char pad_00[0x64];
    unsigned int flags;
} Owner;

typedef struct {
    Vec3 position;
    Vec3 size;
    const Vec4 *axes;
    union {
        float time;
        Owner *owner;
    } life;
    unsigned int color;
    float width;
    float height;
    float speed_v;
    float speed_u;
    float offset_v;
    float offset_u;
    unsigned char follows_owner;
} Box;

typedef struct Batch {
    struct Batch *previous;
    struct Batch *next;
    Box *boxes;
    unsigned short first;
    unsigned short count;
} Batch;

#define SET_COLOR(vertex, color) \
    (vertex)->r = ((color) & 0xFF) * 0.5f; \
    (vertex)->g = (((color) & 0xFF00) >> 8) * 0.5f; \
    (vertex)->b = (((color) & 0xFF0000) >> 16) * 0.5f; \
    (vertex)->a = (((color) & 0xFF000000) >> 24) * 0.5f

#define SET_VERTEX(vertex, tu, tv, color, px, py, pz) \
    do { \
        Vertex *corner = (vertex); \
 \
        corner->u = (tu); \
        corner->v = (tv); \
        corner->q = 1.0f; \
        SET_COLOR(corner, color); \
        corner->x = (px); \
        corner->y = (py); \
        corner->z = (pz); \
        corner->w = 1.0f; \
    } while (0)

/* A strip starts and ends with a vertex without color, so that no visible triangle joins it to the next strip. */
#define SET_BLANK(vertex, tu, tv, px, py, pz) \
    do { \
        Vertex *blank = (vertex); \
 \
        blank->u = (tu); \
        blank->v = (tv); \
        blank->q = 1.0f; \
        blank->r = 0.0f; \
        blank->g = 0.0f; \
        blank->b = 0.0f; \
        blank->a = 0.0f; \
        blank->x = (px); \
        blank->y = (py); \
        blank->z = (pz); \
        blank->w = 1.0f; \
    } while (0)

/* The four corners of a quad are followed by its blank last vertex. */
#define END_QUAD(quad, tu, tv, px, py, pz) \
    do { \
        Vertex *corner = (quad); \
 \
        corner[4].u = (tu); \
        corner[4].v = (tv); \
        corner[4].q = 1.0f; \
        corner[4].r = 0.0f; \
        corner[4].g = 0.0f; \
        corner[4].b = 0.0f; \
        corner[4].a = 0.0f; \
        corner[4].x = (px); \
        corner[4].y = (py); \
        corner[4].z = (pz); \
        corner[4].w = 1.0f; \
    } while (0)

static __inline__ int IsOver(Box *box)
{
    if (box->follows_owner) {
        return (box->life.owner->flags & 6) != 0;
    }
    box->life.time -= 0.033333335f;
    return box->life.time < 0.0f;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ float ToUnit(float x)
{
    return (x + 1.0f) * 0.5f;
}

int func_0E4E20(Vertex *out, int capacity, Batch *head, const void *target)
{
    Vertex *vertex = out;
    Vertex *limit = out + capacity;
    Batch *batch;

    for (batch = head->next; batch != head; batch = batch->next) {
        Box *first;
        Box *box;
        Box *end;
        int room = limit - vertex;

        if (room < batch->count * 22) {
            batch->count = room / 22;
            if (batch->count == 0)
                continue;
        }
        first = batch->boxes + batch->first;
        end = first + batch->count;
        box = first;
        while (box != end) {
            Vec3 low;
            Vec3 high;
            float left, right, top, bottom;

            if (IsOver(box)) {
                if (box == first) {
                    first++;
                    box++;
                } else {
                    *box = *--end;
                }
                continue;
            }
            AddScaled(&low, &box->position, &box->axes[0], -box->size.x * 0.5f);
            AddScaled(&low, &low, &box->axes[1], -box->size.y * 0.5f);
            AddScaled(&low, &low, &box->axes[2], -box->size.z * 0.5f);
            AddScaled(&high, &box->position, &box->axes[0], box->size.x * 0.5f);
            AddScaled(&high, &high, &box->axes[1], box->size.y * 0.5f);
            AddScaled(&high, &high, &box->axes[2], box->size.z * 0.5f);
            box->offset_u += box->speed_u;
            box->offset_v += box->speed_v;
            right = ToUnit(box->width) + box->offset_u;
            left = ToUnit(-box->width) + box->offset_u;
            bottom = ToUnit(box->height) + box->offset_v;
            top = ToUnit(-box->height) + box->offset_v;
            /* The upper side of the box, then the four sides around it. */
            SET_BLANK(vertex, right, top, low.x, high.y, high.z);
            SET_VERTEX(vertex + 1, right, top, box->color, low.x, high.y, high.z);
            SET_VERTEX(vertex + 2, left, top, box->color, high.x, high.y, high.z);
            SET_VERTEX(vertex + 3, right, bottom, box->color, low.x, high.y, low.z);
            SET_VERTEX(vertex + 4, left, bottom, box->color, high.x, high.y, low.z);
            END_QUAD(vertex + 1, left, bottom, high.x, high.y, low.z);
            SET_VERTEX(vertex + 6, right, top, box->color, low.x, high.y, low.z);
            SET_VERTEX(vertex + 7, right, bottom, box->color, high.x, high.y, low.z);
            SET_VERTEX(vertex + 8, left, bottom, box->color, high.x, low.y, low.z);
            SET_VERTEX(vertex + 9, right, top, box->color, high.x, high.y, high.z);
            SET_VERTEX(vertex + 10, left, top, box->color, high.x, low.y, high.z);
            SET_VERTEX(vertex + 11, right, bottom, box->color, low.x, high.y, high.z);
            SET_VERTEX(vertex + 12, left, bottom, box->color, low.x, low.y, high.z);
            SET_VERTEX(vertex + 13, right, top, box->color, low.x, high.y, low.z);
            SET_VERTEX(vertex + 14, left, top, box->color, low.x, low.y, low.z);
            SET_VERTEX(vertex + 15, left, bottom, box->color, high.x, low.y, low.z);
            vertex += 16;
            /* The lower side. */
            SET_BLANK(vertex, right, top, low.x, low.y, high.z);
            SET_VERTEX(vertex + 1, right, top, box->color, low.x, low.y, high.z);
            SET_VERTEX(vertex + 2, left, top, box->color, high.x, low.y, high.z);
            SET_VERTEX(vertex + 3, right, bottom, box->color, low.x, low.y, low.z);
            SET_VERTEX(vertex + 4, left, bottom, box->color, high.x, low.y, low.z);
            END_QUAD(vertex + 1, left, bottom, high.x, low.y, low.z);
            vertex += 6;
            box++;
        }
        batch->count = end - first;
        batch->first = first - batch->boxes;
    }
    return vertex - out;
}
