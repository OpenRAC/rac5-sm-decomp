/* RAC5 role
 * Symbol: func_126280
 * Name: BuildRotatedSprites
 * Kind: descriptive
 * Subsystem: Particles / Sprite drawing
 * Confidence: high
 * Behavior: Draw callback of a particle group. For every particle in front
 *   of the camera it projects the position, builds a rotated rectangle from
 *   the particle direction and the screen scale, skips it when it lies outside
 *   the clip range and writes a triangle strip of six vertices with texture
 *   size, neutral color and depth. Stops filling a block when the output has
 *   no room and returns the number of vertices.
 * Evidence: LEVEL_15:0x126950 registers it as the draw callback of the 0x38
 *   byte particles that LEVEL_15:0x125EF0 moves; the matrix, center, clip and
 *   scale fields are read from the camera of the view argument, and the
 *   texture coordinates come from the two halfwords after it.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x126280, LEVEL_21.REL + 0x126280; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x126280 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Particle {
    float life;
    Vec3 pos;
    Vec3 target;
    Vec3 bend;
    float dir_x;
    float dir_y;
    float cosine;
    float sine;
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
    char pad40[0x80];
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

static inline void Fill(Vertex *out, int x, int y, int z)
{
    out->q = 1.0f;
    out->r = 128.0f;
    out->g = 128.0f;
    out->b = 128.0f;
    out->a = 128.0f;
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = 1.0f;
}

static inline void PutTopLeft(Vertex *out, int x, int y, int z)
{
    out->s = 0.0f;
    out->t = 0.0f;
    out->q = 1.0f;
    out->r = 128.0f;
    out->g = 128.0f;
    out->b = 128.0f;
    out->a = 128.0f;
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = 1.0f;
}

static inline void PutBottomLeft(Vertex *out, unsigned int height, int x, int y, int z)
{
    out->s = 0.0f;
    out->t = height;
    out->q = 1.0f;
    out->r = 128.0f;
    out->g = 128.0f;
    out->b = 128.0f;
    out->a = 128.0f;
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = 1.0f;
}

static inline void PutTopRight(Vertex *out, unsigned int width, int x, int y, int z)
{
    out->s = width;
    out->t = 0.0f;
    out->q = 1.0f;
    out->r = 128.0f;
    out->g = 128.0f;
    out->b = 128.0f;
    out->a = 128.0f;
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = 1.0f;
}

static inline void PutBottomRight(Vertex *out, unsigned int width, unsigned int height, int x, int y, int z)
{
    out->s = width;
    out->t = height;
    out->q = 1.0f;
    out->r = 128.0f;
    out->g = 128.0f;
    out->b = 128.0f;
    out->a = 128.0f;
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = 1.0f;
}

int func_126280(Vertex *vertices, int max, Group *group, View *view)
{
    Vertex *out = vertices;
    Vertex *end = vertices + max;
    Camera *camera = view->camera;
    unsigned int height = view->height;
    unsigned int width = view->width;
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
        Particle *p;
        Particle *last;

        if (room < block->count * 6) {
            block->count = room / 6;
            if (block->count == 0)
                continue;
        }
        p = &block->particles[block->start];
        last = p + block->count;
        do {
            float px = p->pos.x;
            float py = p->pos.y;
            float pz = p->pos.z;
            float dir_x = p->dir_x;
            float dir_y = p->dir_y;

            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 135 of 409 words differ */
                float x = px * m00 + py * m10 + pz * m20 + m30;
                float y = px * m01 + py * m11 + pz * m21 + m31;
                float z = px * m02 + py * m12 + pz * m22 + m32;
                float w = px * m03 + py * m13 + pz * m23 + m33;

                if (!(w < 1.0f)) {
                    float inv = 1.0f / w;
                    float nx = x * inv;
                    float ny = y * inv;
                    float nz = z * inv;
                    float sx = scale_x * inv;
                    float sy = scale_y * inv;
                    float ax = dir_x * sx;
                    float bx = dir_y * sx;
                    float by = dir_y * sy;
                    float ay = dir_x * sy;
                    float cx = center_x + nx;
                    float cy = center_y + ny;
                    float cz = center_z + nz;
                    float over_x = fabsf(nx) - fabsf(ax) - fabsf(bx);
                    float over_y = fabsf(ny) - fabsf(by) - fabsf(ay);
                    float left = cx - ax;
                    float right = cx + ax;
                    float top = cy - by;
                    float bottom = cy + by;
                    int x0 = left - bx;
                    int y0 = top + ay;
                    int x1 = left + bx;
                    int y1 = top - ay;
                    int x2 = right - bx;
                    int y2 = bottom + ay;
                    int x3 = right + bx;
                    int y3 = bottom - ay;
                    int depth = cz;

                    if (!(over_x > clip_x) && !(over_y > clip_y)) {
                        Vertex *v;

                        /* The strip starts with the first corner twice. */
                        PutTopLeft(&out[0], x0, y0, depth);

                        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 42 of 409 words differ */
                            PutTopLeft(&out[1], x0, y0, depth);
                        } while (0);
                        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 71 of 409 words differ */
                            PutBottomLeft(&out[2], height, x1, y1, depth);
                        } while (0);
                        v = &out[3];
                        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 46 of 409 words differ */
                            PutTopRight(v, width, x2, y2, depth);
                        } while (0);
                        v = &out[4];
                        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 16 of 409 words differ */
                            PutBottomRight(v, width, height, x3, y3, depth);
                        } while (0);
                        v = &out[5];
                        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
                            PutBottomRight(v, width, height, x3, y3, depth);
                        } while (0);
                        out += 6;
                    }
                }
            } while (0);
        } while (++p != last);
    }
    return out - vertices;
}
