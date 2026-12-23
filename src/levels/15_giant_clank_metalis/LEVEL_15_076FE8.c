/* RAC5 role
 * Symbol: func_076FE8
 * Name: BuildRibbonVertices
 * Kind: descriptive
 * Subsystem: Effects / Ribbon vertices
 * Confidence: high
 * Behavior: Fills a vertex array with a ribbon that faces the viewer. Each
 *   visible segment of a list of blocks has two ends with their own width and
 *   color. The side direction comes from the segment and the line to the
 *   camera, the texture repeats and can be flipped, and each segment gives six
 *   vertices, the first and last without color to break the strip. It clears
 *   one global and returns the number of vertices written.
 * Evidence: The camera position at 0x70, the two ends at 0x0C and 0x20 with
 *   widths and colors, the cross product and the unit side vector are
 *   explicit. The vertex layout is the one of the other sprite builders in
 *   this list. The meaning of the cleared global is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x076FE8, LEVEL_21.REL + 0x076FE8; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x076FE8 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Segment {
    char pad00[4];
    unsigned char flip;
    unsigned char hidden;
    unsigned char frame;
    unsigned char repeat;
    unsigned int color0;
    Vec3 pos0;
    float width0;
    unsigned int color1;
    Vec3 pos1;
    float width1;
    char pad30[0x40];
} Segment;

typedef struct Block {
    struct Block *prev;
    struct Block *next;
    Segment *segments;
    unsigned short start;
    unsigned short count;
} Block;

typedef struct Group {
    Block *last;
    Block *first;
} Group;

typedef struct Camera {
    char pad00[0x70];
    Vec3 pos;
} Camera;

typedef struct View {
    Camera *camera;
} View;

typedef struct Vertex {
    float s, t, q;
    int pad0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

extern float sqrtf(float x);
typedef struct ActiveParticle {
    void *record;
} ActiveParticle;

extern ActiveParticle D_0014B018;

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void SetColor(Vertex *out, unsigned int color)
{
    out->r = (color & 0xFF) * 0.5f;
    out->g = ((color & 0xFF00) >> 8) * 0.5f;
    out->b = ((color & 0xFF0000) >> 16) * 0.5f;
    out->a = ((color & 0xFF000000) >> 24) * 0.5f;
}

int func_076FE8(Vertex *vertices, int max, Group *group, View *view)
{
    Vertex *out = vertices;
    Vertex *end = vertices + max;
    Block *block;
    Block *next;

    for (block = group->first, next = block->next; block != (Block *)group; block = next, next = block->next) {
        Segment *p = &block->segments[block->start];
        Segment *last = p + block->count;

        do {
            if (p->hidden == 0) {
                Camera *camera = view->camera;
                float ax = p->pos0.x;
                float ay = p->pos0.y;
                float az = p->pos0.z;
                float bx = p->pos1.x;
                float by = p->pos1.y;
                float bz = p->pos1.z;
                float dx = camera->pos.x - ax;
                float dy = camera->pos.y - ay;
                float dz = camera->pos.z - az;
                float ex = bx - ax;
                float ey = by - ay;
                float ez = bz - az;
                float cx = ey * dz - ez * dy;
                float cy = ez * dx - ex * dz;
                float cz = ex * dy - ey * dx;
                float square = cx * cx + cy * cy + cz * cz;
                float nx, ny, nz;
                float r0x, r0y, r0z, r1x, r1y, r1z;
                float a0x, a0y, a0z, a1x, a1y, a1z;
                float b0x, b0y, b0z, b1x, b1y, b1z;
                float unit, s0, s1;
                unsigned int color0;
                unsigned int color1;
                Vertex *v;
                Vertex *w;

                if (square < 9.999999e-09f) {
                    nx = 0.0f;
                    ny = 1.0f;
                    nz = 0.0f;
                } else {
                    float inv = 1.0f / Sqrt(square);

                    nx = cx * inv;
                    ny = cy * inv;
                    nz = cz * inv;
                }
                r0x = nx * p->width0;
                r0y = ny * p->width0;
                r0z = nz * p->width0;
                r1x = nx * p->width1;
                r1y = ny * p->width1;
                r1z = nz * p->width1;
                a1x = ax + r0x;
                a1y = ay + r0y;
                a1z = az + r0z;
                a0x = ax - r0x;
                a0y = ay - r0y;
                a0z = az - r0z;
                b1x = bx + r1x;
                b1y = by + r1y;
                b1z = bz + r1z;
                b0x = bx - r1x;
                b0y = by - r1y;
                b0z = bz - r1z;
                unit = p->repeat ? p->repeat : 1.0f;
                s1 = p->frame * unit * (1.0f / 256.0f);
                s0 = s1;
                if (p->flip)
                    s0 += unit;
                else
                    s1 += unit;
                color0 = p->color0;
                color1 = p->color1;
                if (end - out < 6)
                    continue;
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 74 of 535 words differ */

                    out[0].s = s0;
                    out[0].t = 0.0f;
                    out[0].q = 1.0f;
                    out[0].r = 0.0f;
                    out[0].g = 0.0f;
                    out[0].b = 0.0f;
                    out[0].a = 0.0f;
                    out[0].x = a1x;
                    out[0].y = a1y;
                    out[0].z = a1z;
                    out[0].w = 1.0f;

                    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 13 of 535 words differ */
                        w = &out[1];
                        w->s = s0;
                        w->t = 0.0f;
                        w->q = 1.0f;
                        SetColor(w, color0);
                        w->x = a1x;
                        w->y = a1y;
                        w->z = a1z;
                        w->w = 1.0f;
                    } while (0);
                    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 89 of 535 words differ */
                        v = &out[2];
                        out[2].s = s0;
                        out[2].t = 1.0f;
                        out[2].q = 1.0f;
                        SetColor(v, color0);
                        v->x = a0x;
                        v->y = a0y;
                        v->z = a0z;
                        v->w = 1.0f;
                    } while (0);

                    v = &out[3];
                    out[3].s = s1;
                    out[3].t = 0.0f;
                    out[3].q = 1.0f;
                    SetColor(v, color1);
                    v->x = b1x;
                    v->y = b1y;
                    v->z = b1z;
                    v->w = 1.0f;

                    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 79 of 535 words differ */
                        v = &out[4];
                        out[4].s = s1;
                        out[4].t = 1.0f;
                        out[4].q = 1.0f;
                        SetColor(v, color1);
                        v->x = b0x;
                        v->y = b0y;
                        v->z = b0z;
                        v->w = 1.0f;
                    } while (0);
                    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 21 of 535 words differ */
                        out[5].s = s1;
                        out[5].t = 1.0f;
                        out[5].q = 1.0f;
                        out[5].r = 0.0f;
                        out[5].g = 0.0f;
                        out[5].b = 0.0f;
                        out[5].a = 0.0f;
                        out[5].x = b0x;
                        out[5].y = b0y;
                        out[5].z = b0z;
                        out[5].w = 1.0f;
                    } while (0);
                } while (0);
                out += 6;
            }
        } while (++p != last);
        block->count = last - &block->segments[block->start];
    }
    D_0014B018.record = 0;
    return out - vertices;
}
