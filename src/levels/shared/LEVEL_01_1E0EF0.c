/* RAC5 role
 * Symbol: func_1E0EF0
 * Name: TessellateFallingDrops
 * Kind: descriptive
 * Subsystem: Particles / Vertex output
 * Confidence: high
 * Behavior: Writes six screen-space strip vertices for every visible falling
 *   particle of a group and returns the number of vertices written. The sprite
 *   of a particle is turned so that its long side follows the velocity as seen
 *   from the view, is scaled by the width and length of the particle and the
 *   distance, and is left out in front of the near distance or outside the
 *   screen limits. A random draw chooses the upper or the lower half of the
 *   texture for each sprite. When the output has no room for a block, the
 *   count of the block is cut to what fits.
 * Evidence: The accepted registration function at 0x1E1D28 passes this
 *   address with a particle size of 0x34 bytes together with the update at
 *   0x1E0B80, whose particle record has the same position and velocity fields.
 *   The vertex layout is the one of the accepted LEVEL_01:0x105050. The two
 *   view rows used for the turn are read at 0x40 and 0x50 of the view; the
 *   meaning of the two unused particle fields is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1E0EF0, LEVEL_02.REL + 0x1F5B88,
 *   LEVEL_03.REL + 0x1F7E80 and 14 more placements of this source; 17 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x1E0EF0 */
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
    float life;
    float life_step;
    Vec3 pos;
    Vec3 velocity;
    unsigned int color;
    float width;
    float w_28;
    float length;
    float w_30;
} Particle;

typedef struct Block {
    struct Block *previous;
    struct Block *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Block;

typedef struct {
    float matrix[16];
    Vec3 right;
    float pad4C;
    Vec3 up;
    char pad5C[0x64];
    Vec3 center;
    float width;
    float height;
    float scale_x;
    float scale_y;
} View;

typedef struct {
    View *view;
    unsigned short u;
    unsigned short v;
} Setup;

extern float fabsf(float x);
extern float sqrtf(float x);
extern int rand(void);

#define MAX(a, b) ((a) < (b) ? (b) : (a))

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ unsigned int PackUv(unsigned int u, unsigned int v)
{
    return u | (v << 16);
}

#define SET_VERTEX(vertex, uv, color, px, py, pz)      \
    do {                                               \
        Vertex *out = (vertex);                        \
        out->u = (uv) & 0xFFFF;                        \
        out->v = ((uv) >> 16) & 0xFFFF;                \
        out->q = 1.0f;                                 \
        out->r = ((color) & 0xFF) * 0.5f;              \
        out->g = (((color) & 0xFF00) >> 8) * 0.5f;     \
        out->b = (((color) & 0xFF0000) >> 16) * 0.5f;  \
        out->a = (((color) & 0xFF000000) >> 24) * 0.5f; \
        out->x = (px);                                 \
        out->y = (py);                                 \
        out->z = (pz);                                 \
        out->w = 1.0f;                                 \
    } while (0)

int func_1E0EF0(Vertex *out, int capacity, Block *group, Setup *setup)
{
    Vertex *vertex = out;
    Vertex *limit = out + capacity;
    unsigned int u = setup->u;
    unsigned int half = setup->v / 2;
    unsigned int height = setup->v;
    View *view = setup->view;
    float right_x, right_y, right_z;
    float up_x, up_y, up_z;
    float center_x, center_y, center_z;
    float limit_x, limit_y;
    float scale_x, scale_y;
    float m00, m01, m02, m03;
    float m10, m11, m12, m13;
    float m20, m21, m22, m23;
    float m30, m31, m32, m33;
    Block *block;

    right_x = view->right.x;
    right_y = view->right.y;
    right_z = view->right.z;
    up_x = view->up.x;
    up_y = view->up.y;
    up_z = view->up.z;
    center_x = view->center.x;
    center_y = view->center.y;
    center_z = view->center.z;
    limit_x = view->width;
    limit_y = view->height;
    scale_x = view->scale_x;
    scale_y = view->scale_y;
    m00 = view->matrix[0];
    m01 = view->matrix[1];
    m02 = view->matrix[2];
    m03 = view->matrix[3];
    m10 = view->matrix[4];
    m11 = view->matrix[5];
    m12 = view->matrix[6];
    m13 = view->matrix[7];
    m20 = view->matrix[8];
    m21 = view->matrix[9];
    m22 = view->matrix[10];
    m23 = view->matrix[11];
    m30 = view->matrix[12];
    m31 = view->matrix[13];
    m32 = view->matrix[14];
    m33 = view->matrix[15];
    for (block = group->next; block != group; block = block->next) {
        int room = limit - vertex;
        Particle *first;
        Particle *p;
        Particle *end;

        if (room < block->count * 6) {
            block->count = room / 6;
            if (block->count == 0)
                continue;
        }
        first = block->particles + block->first;
        end = first + block->count;
        p = first;
        do {
            int x0, y0, x1, y1, x2, y2, x3, y3, depth;
            float x, y, z, vx, vy, vz, width, length;
            float sine, cosine;
            float square;
            int lower;
            unsigned int bottom, top;
            unsigned int uv0, uv1, uv2, uv3;

            x = p->pos.x;
            y = p->pos.y;
            z = p->pos.z;
            vx = p->velocity.x;
            vy = p->velocity.y;
            vz = p->velocity.z;
            width = p->width;
            length = p->length;
            square = vx * vx + vy * vy + vz * vz;
            if (square < 1.0000001e-06f) {
                cosine = 1.0f;
                sine = 0.0f;
            } else {
                float inverse = -1.0f / Sqrt(square);

                cosine = inverse * (vx * right_x + vy * right_y + vz * right_z);
                sine = inverse * (vx * up_x + vy * up_y + vz * up_z);
            }
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 131 of 909 words differ */
                float px = x * m00 + y * m10 + z * m20 + m30;
                float py = x * m01 + y * m11 + z * m21 + m31;
                float pz = x * m02 + y * m12 + z * m22 + m32;
                float w = x * m03 + y * m13 + z * m23 + m33;
                float inverse;
                float size_a, size_b;
                float ax, ay, bx, by;
                float edge_x, edge_y;
                float sx, sy, sz;

                if (w < MAX(width, length))
                    goto next;
                inverse = 1.0f / w;
                sx = px * inverse;
                sy = py * inverse;
                sz = pz * inverse;
                size_a = width * inverse;
                size_b = length * inverse;
                ax = cosine * (scale_x * size_b);
                bx = sine * (scale_x * size_a);
                ay = sine * (scale_y * size_b);
                by = cosine * (scale_y * size_a);
                edge_x = fabsf(sx) - fabsf(ax) - fabsf(bx);
                edge_y = fabsf(sy) - fabsf(ay) - fabsf(by);
                x0 = (int)(center_x + sx - ax - bx);
                y0 = (int)(center_y + sy - ay + by);
                x1 = (int)(center_x + sx - ax + bx);
                y1 = (int)(center_y + sy - ay - by);
                x2 = (int)(center_x + sx + ax - bx);
                y2 = (int)(center_y + sy + ay + by);
                x3 = (int)(center_x + sx + ax + bx);
                y3 = (int)(center_y + sy + ay - by);
                depth = (int)(center_z + sz);
                if (limit_x < edge_x || limit_y < edge_y)
                    goto next;
            } while (0);
            lower = (rand() >> 30) != 0;
            top = lower ? 0 : half;
            bottom = lower ? half : height;
            uv0 = PackUv(0, top);
            uv1 = PackUv(0, bottom);
            uv2 = PackUv(u, top);
            uv3 = PackUv(u, bottom);
            {
                Vertex *v = vertex;

                SET_VERTEX(v + 0, uv0, 0u, x0, y0, depth);
                SET_VERTEX(v + 1, uv0, p->color, x0, y0, depth);
                SET_VERTEX(v + 2, uv1, p->color, x1, y1, depth);
                SET_VERTEX(v + 3, uv2, p->color, x2, y2, depth);
                SET_VERTEX(v + 4, uv3, p->color, x3, y3, depth);
                SET_VERTEX(v + 5, uv3, 0u, x3, y3, depth);
            }
            vertex += 6;
        next:
            p++;
        } while (p != end);
        block->count = end - first;
        block->first = first - block->particles;
    }
    return vertex - out;
}
