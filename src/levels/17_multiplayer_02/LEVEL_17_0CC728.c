/* RAC5 role
 * Symbol: func_0CC728
 * Name: BuildTurnedSpriteVertices
 * Kind: descriptive
 * Subsystem: Particles / Screen sprites
 * Confidence: high
 * Behavior: Fills a vertex array with turned screen quads. For each particle
 *   of a list of blocks it takes a point moved toward the camera, projects it,
 *   skips it when it is too near or off the screen, and writes six vertices
 *   with the whole texture and one color; the first and last have no color to
 *   break the strip. When the array is too small the block count is cut. It
 *   returns the number of vertices written.
 * Evidence: func_0CBA48 gives the point of the particle pulled toward the
 *   view position. The corners are built from the cosine and sine at 0x10 and
 *   0x14 of the particle and its size at 0x28, and the texture corners from
 *   the width and height of the view. The camera, block and vertex layouts are
 *   those of LEVEL_01:0x0FEAD8.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0CC728; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0CC728 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Particle {
    char pad00[0x10];
    float cosine;
    float sine;
    char pad18[0xC];
    unsigned int color;
    float size;
    char pad2C[0xC];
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

typedef struct Camera {
    float m[4][4];
    float view[4][4];
    char pad80[0x40];
    Vec3 center;
    float clip_x;
    float clip_y;
    float scale_x;
    float scale_y;
} Camera;

typedef struct View {
    Camera *camera;
    unsigned short width;
    unsigned short height;
} View;

typedef struct Vertex {
    float s, t, q;
    int pad0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

extern float fabsf(float x);
extern void func_0CBA48(Vec3 *out, Particle *particle, void *view);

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

int func_0CC728(Vertex *vertices, int max, Group *group, View *view)
{
    Vertex *out = vertices;
    Vertex *end = vertices + max;
    Camera *camera = view->camera;
    unsigned int uv1 = view->height << 16;
    unsigned int uv2 = view->width;
    unsigned int uv3 = view->width | (view->height << 16);
    float center_x = camera->center.x;
    float center_y = camera->center.y;
    float center_z = camera->center.z;
    float clip_x = camera->clip_x;
    float clip_y = camera->clip_y;
    float scale_x = camera->scale_x;
    float scale_y = camera->scale_y;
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
        first = block->particles + block->start;
        last = first + block->count;
        p = first;
        do {
            Vec3 pos;
            float size = p->size;
            unsigned int color = p->color;
            int x0, y0, x1, y1, x2, y2, x3, y3, depth;
            Vertex *v;
            Vertex *w;

            func_0CBA48(&pos, p, view->camera->view);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 16 bytes longer */
                float x = pos.x * m00 + pos.y * m10 + pos.z * m20 + m30;
                float y = pos.x * m01 + pos.y * m11 + pos.z * m21 + m31;
                float z = pos.x * m02 + pos.y * m12 + pos.z * m22 + m32;
                float depth_w = pos.x * m03 + pos.y * m13 + pos.z * m23 + m33;
                float inv, radius, nx, ny, nz, rx, ry, cx, cy, cz;
                float right_x, right_y, up_x, up_y, over_x, over_y;

                if (depth_w < size)
                    goto next;
                inv = 1.0f / depth_w;
                radius = size * inv;
                nx = x * inv;
                ny = y * inv;
                nz = z * inv;
                rx = scale_x * radius;
                ry = scale_y * radius;
                right_x = p->sine * rx;
                right_y = p->cosine * ry;
                up_x = p->cosine * rx;
                up_y = p->sine * ry;
                cx = center_x + nx;
                cy = center_y + ny;
                cz = center_z + nz;
                over_x = fabsf(nx) - fabsf(right_x) - fabsf(up_x);
                over_y = fabsf(ny) - fabsf(right_y) - fabsf(up_y);
                x0 = cx - right_x - up_x;
                y0 = cy - right_y + up_y;
                x1 = cx - right_x + up_x;
                y1 = cy - right_y - up_y;
                x2 = cx + right_x - up_x;
                y2 = cy + right_y + up_y;
                x3 = cx + right_x + up_x;
                y3 = cy + right_y - up_y;
                depth = cz;
                if (over_x > clip_x || over_y > clip_y)
                    goto next;
            } while (0);

            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 65 of 732 words differ */

                out[0].s = 0.0f;
                out[0].t = 0.0f;
                out[0].q = 1.0f;
                Clear(&out[0]);
                out[0].x = x0;
                out[0].y = y0;
                out[0].z = depth;
                out[0].w = 1.0f;

                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes longer */
                    w = &out[1];
                    w->s = 0.0f;
                    w->t = 0.0f;
                    w->q = 1.0f;
                    SetColor(w, color);
                    w->x = x0;
                    w->y = y0;
                    w->z = depth;
                    w->w = 1.0f;
                } while (0);
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 57 of 732 words differ */
                    v = &out[2];
                    v->s = uv1 & 0xFFFF;
                    v->t = (uv1 >> 16) & 0xFFFF;
                    v->q = 1.0f;
                    SetColor(v, color);
                    v->x = x1;
                    v->y = y1;
                    v->z = depth;
                    v->w = 1.0f;
                } while (0);
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes shorter */
                    v = &out[3];
                    v->s = uv2 & 0xFFFF;
                    v->t = (uv2 >> 16) & 0xFFFF;
                    v->q = 1.0f;
                    SetColor(v, color);
                    v->x = x2;
                    v->y = y2;
                    v->z = depth;
                    v->w = 1.0f;
                } while (0);
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 156 of 732 words differ */
                    v = &out[4];
                    v->s = uv3 & 0xFFFF;
                    v->t = (uv3 >> 16) & 0xFFFF;
                    v->q = 1.0f;
                    SetColor(v, color);
                    v->x = x3;
                    v->y = y3;
                    v->z = depth;
                    v->w = 1.0f;
                } while (0);
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 49 of 732 words differ */
                    v = &out[5];
                    v->s = uv3 & 0xFFFF;
                    v->t = (uv3 >> 16) & 0xFFFF;
                    v->q = 1.0f;
                    Clear(v);
                    v->x = x3;
                    v->y = y3;
                    v->z = depth;
                    v->w = 1.0f;
                } while (0);
            } while (0);
            out += 6;
        next:
            ;
        } while (++p != last);
        block->count = last - first;
        block->start = first - block->particles;
    }
    return out - vertices;
}
