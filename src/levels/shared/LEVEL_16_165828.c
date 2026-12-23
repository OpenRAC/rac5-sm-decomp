/* RAC5 role
 * Symbol: func_165828
 * Name: DrawTrailSpriteChains
 * Kind: descriptive
 * Subsystem: Rendering / Sprite chains
 * Confidence: high
 * Behavior: Draw callback of a particle group. Every live particle is a
 *   trail: starting at the position of its source, one screen-aligned sprite
 *   is placed per segment along the direction of the particle, with a size and
 *   a step taken from the settings of the trail; the size fades in with the
 *   age. Points behind the camera or outside the view are skipped. Two
 *   vertices are written per sprite and the number of vertices is returned.
 * Evidence: LEVEL_16:0x165CF0 registers the function with a record size of
 *   24 bytes, which is the size of the particle read here. The camera record
 *   gives the projection matrix, the screen offset, the clip limits and the
 *   scale. Near the end of the life, from an age of 0.975, only half of the
 *   segments are drawn. When the remaining vertex capacity is too small, the
 *   rest of the page is dropped from the list. Which effect owns the trails is
 *   not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x165828, LEVEL_17.REL + 0x160308,
 *   LEVEL_18.REL + 0x16C978 and 1 more placements of this source; 4 complete
 *   USA placements share this behavior
 */

/* LEVEL_16.REL:0x165828 */
typedef struct {
    float m[4][4];
    unsigned char pad40[0x80];
    float offsetX, offsetY, offsetZ;
    float clipX, clipY;
    float scaleX, scaleY;
} Camera;

typedef struct {
    Camera *camera;
    unsigned short u;
    unsigned short v;
} DrawContext;

typedef struct {
    float u, v, q;
    unsigned int pad0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

typedef struct {
    unsigned char pad00[4];
    float size;
    float distance;
    unsigned char pad0C[8];
    int segments;
    unsigned char pad18[0x0C];
    float fadeRate;
    float sizeStep;
    float distanceStep;
} Trail;

typedef struct {
    unsigned char pad00[0x30];
    float x, y, z;
} Source;

typedef struct {
    float elapsed;
    float dx, dy, dz;
    Source *source;
    Trail *trail;
} Particle;

typedef struct Page {
    struct Page *prev;
    struct Page *next;
    Particle *particles;
    unsigned short start;
    unsigned short count;
} Page;

static __inline__ float Min(float a, float b)
{
    return (a + b - __builtin_fabsf(a - b)) * 0.5f;
}

static __inline__ float Max(float a, float b)
{
    return (a + b + __builtin_fabsf(a - b)) * 0.5f;
}

static __inline__ float Row(float x, float y, float z, float a, float b, float c, float d)
{
    return x * a + y * b + z * c + d;
}

#define SET_VERTEX(vertex, tu, tv, red, green, blue, alpha, px, py, pz) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 56 of 306 words differ */ \
        Vertex *second = (vertex); \
 \
        second->u = (tu); \
        second->v = (tv); \
        second->q = 1.0f; \
        second->r = (red); \
        second->g = (green); \
        second->b = (blue); \
        second->a = (alpha); \
        second->x = (px); \
        second->y = (py); \
        second->z = (pz); \
        second->w = 1.0f; \
    } while (0)

#define SET_SPRITE(vertex, u0, v0, u1, v1, red, green, blue, alpha, left, top, right, bottom, depth) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 57 of 306 words differ */ \
        Vertex *first = (vertex); \
 \
        first->u = (u0); \
        first->v = (v0); \
        first->x = (left); \
        first->y = (top); \
        first->z = (depth); \
        first->w = 1.0f; \
        first->r = (red); \
        first->g = (green); \
        first->b = (blue); \
        first->a = (alpha); \
        SET_VERTEX((vertex) + 1, u1, v1, red, green, blue, alpha, right, bottom, depth); \
    } while (0)

int func_165828(Vertex *out, int capacity, Page *head, DrawContext *context)
{
    Camera *camera = context->camera;
    unsigned int v = context->v;
    unsigned int u = context->u;

    float offsetX = camera->offsetX;
    float offsetY = camera->offsetY;
    float offsetZ = camera->offsetZ;
    float clipX = camera->clipX;
    float clipY = camera->clipY;
    float scaleX = camera->scaleX;
    float scaleY = camera->scaleY;
    float m00 = camera->m[0][0];
    float m01 = camera->m[0][1];
    float m02 = camera->m[0][2];
    float m03 = camera->m[0][3];
    float m10 = camera->m[1][0];
    float m11 = camera->m[1][1];
    float m12 = camera->m[1][2];
    float m13 = camera->m[1][3];
    float m20 = camera->m[2][0];
    float m21 = camera->m[2][1];
    float m22 = camera->m[2][2];
    float m23 = camera->m[2][3];
    float m30 = camera->m[3][0];
    float m31 = camera->m[3][1];
    float m32 = camera->m[3][2];
    float m33 = camera->m[3][3];
    Vertex *vertex = out;
    int budget = capacity >> 1;
    Page *page;

    for (page = head->next; page != head; page = page->next) {
        Particle *particle = page->particles + page->start;
        Particle *end = particle + page->count;

        do {
            Trail *trail = particle->trail;
            float elapsed = Max(0.0f, particle->elapsed);
            float fade = Min(1.0f, trail->fadeRate * elapsed);
            float size = trail->size * fade;
            float sizeStep = trail->sizeStep * fade;
            int segments = trail->segments;
            float dx = particle->dx;
            float dy = particle->dy;
            float dz = particle->dz;
            float distanceStep = trail->distanceStep;
            float stepX, stepY, stepZ;
            float px, py, pz;

            if (elapsed > 0.975f)
                segments /= 2;
            if (segments > budget) {
                end = particle;
                break;
            }
            budget -= segments;
            stepX = dx * distanceStep;
            stepY = dy * distanceStep;
            stepZ = dz * distanceStep;
            px = particle->source->x;
            py = particle->source->y;
            pz = particle->source->z;

            for (;;) {
                float w, x, y, z;
                float inv, extent, rx, ry, cx, cy, cz, ax, ay;
                int x0, y0, x1, y1, z0;

                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 24 bytes longer */
                    x = Row(px, py, pz, m00, m10, m20, m30);
                    y = Row(px, py, pz, m01, m11, m21, m31);
                    z = Row(px, py, pz, m02, m12, m22, m32);
                    w = Row(px, py, pz, m03, m13, m23, m33);
                    if (w < size)
                        goto skip;
                    inv = 1.0f / w;
                    x *= inv;
                    y *= inv;
                    z *= inv;
                    extent = size * inv;
                    rx = scaleX * extent;
                    ry = scaleY * extent;
                    cx = offsetX + x;
                    cy = offsetY + y;
                    cz = offsetZ + z;
                    ax = __builtin_fabsf(x) - rx;
                    ay = __builtin_fabsf(y) - ry;
                    x0 = (int)(cx - rx);
                    y0 = (int)(cy - ry);
                    x1 = (int)(cx + rx);
                    y1 = (int)(cy + ry);
                    z0 = (int)cz;
                    if (clipX < ax)
                        goto skip;
                    if (clipY < ay)
                        goto skip;
                } while (0);
                SET_SPRITE(vertex, 0.0f, 0.0f, (float)u, (float)v, 128.0f, 128.0f, 128.0f, 128.0f,
                           (float)x0, (float)y0, (float)x1, (float)y1, (float)z0);
                vertex += 2;
            skip:
                if (--segments == 0)
                    break;
                size += sizeStep;
                px += stepX;
                py += stepY;
                pz += stepZ;
            }
            particle++;
        } while (particle != end);

        page->count = end - (page->particles + page->start);
    }

    return vertex - out;
}
