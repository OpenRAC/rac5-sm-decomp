/* RAC5 role
 * Symbol: func_10B0D0
 * Name: BuildGroundQuadVertices
 * Kind: descriptive
 * Subsystem: Particles / Ground quads
 * Confidence: high
 * Behavior: Fills a vertex array with flat quads that lie on the ground.
 *   Each particle of a list of blocks gives six vertices from its position,
 *   size and turn, the first and last without color to break the strip; the
 *   color alpha is scaled by the particle fade. When the array is too small
 *   the block count is cut. It returns the number of vertices written.
 * Evidence: Two axes are built on the ground from the cosine and sine at
 *   0x24 and 0x28 of the particle and scaled by the size at 0x18. The vertex
 *   and block layouts are those of LEVEL_01:0x0FEAD8 and LEVEL_01:0x093128.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x10B0D0, LEVEL_02.REL + 0x111418,
 *   LEVEL_03.REL + 0x108D98 and 17 more placements of this source; 20 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x10B0D0 */
typedef struct Vec3 {
    union {
        struct {
            float x, y, z;
        };
        float v[3];
    };
} Vec3;

typedef struct Particle {
    Vec3 pos;
    char pad0C[0xC];
    float size;
    float alpha;
    char pad20[4];
    float cosine;
    float sine;
    char pad2C[0x10];
    unsigned int color;
} Particle;

typedef struct Block {
    struct Block *prev;
    struct Block *next;
    Particle *particles;
    unsigned short start;
    unsigned short count;
} Block;

typedef struct Group {
    Block *last;
    Block *first;
} Group;

typedef struct Vertex {
    float s, t, q;
    int pad0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

static inline void SetColor(Vertex *out, unsigned int color)
{
    out->r = (color & 0xFF) * 0.5f;
    out->g = ((color & 0xFF00) >> 8) * 0.5f;
    out->b = ((color & 0xFF0000) >> 16) * 0.5f;
    out->a = ((color & 0xFF000000) >> 24) * 0.5f;
}

static inline void Clear(Vertex *out)
{
    out->r = 0.0f;
    out->g = 0.0f;
    out->b = 0.0f;
    out->a = 0.0f;
}

extern "C" int func_10B0D0(Vertex *vertices, int max, Group *group)
{
    Vertex *out = vertices;
    Vertex *end = vertices + max;
    Block *block;

    for (block = group->first; block != (Block *)group; block = block->next) {
        int room = end - out;
        Particle *first;
        Particle *last;
        Particle *p;

        if (room < block->count * 6) {
            block->count = room / 6;
            if (block->count == 0)
                continue;
        }
        first = &block->particles[block->start];
        last = first + block->count;
        p = first;
        do {
            unsigned int alpha = (int)((p->color >> 24) * p->alpha);
            unsigned int color = (p->color & 0xFFFFFF) | (alpha << 24);
            float size = p->size;
            float x = p->pos.x;
            float y = p->pos.y;
            float z = p->pos.z;
            float cosine = p->cosine;
            float sine = p->sine;
            Vec3 side = { { { cosine, 0.0f, sine } } };
            Vec3 front = { { { -sine, 0.0f, cosine } } };
            float rx, ry, rz, fx, fy, fz;
            float ax, ay, az, bx, by, bz;
            float cx, cy, cz, dx, dy, dz, ex, ey, ez, gx, gy, gz;
            Vertex *v;
            Vertex *w;

            rx = side.x * size;
            ry = side.y * size;
            rz = side.z * size;
            bx = x - rx;
            by = y - ry;
            bz = z - rz;
            ax = x + rx;
            ay = y + ry;
            az = z + rz;
            fx = front.x * size;
            fy = front.y * size;
            fz = front.z * size;
            ex = bx - fx;
            ey = by - fy;
            ez = bz - fz;
            dx = bx + fx;
            dy = by + fy;
            dz = bz + fz;
            gx = ax - fx;
            gy = ay - fy;
            gz = az - fz;
            cx = ax + fx;
            cy = ay + fy;
            cz = az + fz;
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 53 of 501 words differ */
                out[0].t = out[0].s = 0.0f;
                out[0].q = 1.0f;
                Clear(&out[0]);
                out[0].x = ex;
                out[0].y = ey;
                out[0].z = ez;
                out[0].w = 1.0f;
            } while (0);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 20 of 501 words differ */
                w = &out[1];
                w->t = w->s = 0.0f;
                w->q = 1.0f;
                SetColor(w, color);
                w->x = ex;
                w->y = ey;
                w->z = ez;
                w->w = 1.0f;
            } while (0);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 50 of 501 words differ */
                v = &out[2];
                out[2].s = 0.0f;
                out[2].t = 1.0f;
                out[2].q = 1.0f;
                SetColor(v, color);
                v->x = dx;
                v->y = dy;
                v->z = dz;
                v->w = 1.0f;
            } while (0);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes shorter */
                v = &out[3];
                out[3].s = 1.0f;
                out[3].t = 0.0f;
                out[3].q = 1.0f;
                SetColor(v, color);
                v->x = gx;
                v->y = gy;
                v->z = gz;
                v->w = 1.0f;
            } while (0);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes shorter */
                v = &out[4];
                out[4].s = 1.0f;
                out[4].t = 1.0f;
                out[4].q = 1.0f;
                SetColor(v, color);
                v->x = cx;
                v->y = cy;
                v->z = cz;
                v->w = 1.0f;
            } while (0);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
                out[5].s = 1.0f;
                out[5].t = 1.0f;
                out[5].q = 1.0f;
                Clear(&out[5]);
                out[5].x = cx;
                out[5].y = cy;
                out[5].z = cz;
                out[5].w = 1.0f;
            } while (0);
            out += 6;
        } while (++p != last);
        block->count = last - first;
        block->start = first - block->particles;
    }
    return out - vertices;
}
