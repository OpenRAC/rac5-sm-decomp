/* RAC5 role
 * Symbol: func_100340
 * Name: DrawFadingTurnedSprites
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Walks a circular list of particle blocks and writes six strip
 *   vertices for every particle that lies in front of the camera and inside
 *   the screen limits. A particle's size and alpha follow its remaining life,
 *   and its card is turned by the stored axis pair. When the output buffer has
 *   less room than a block needs, the block's count is cut to what fits.
 *   Returns the number of vertices written.
 * Evidence: The registration function beside it passes this body as the draw
 *   callback of a 76-byte particle, together with the callback that moves the
 *   same particles. func_203908 converts the scaled alpha to an integer that
 *   is placed in the top byte of the color. Which effect emits these particles
 *   is not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x100340; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x100340 */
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
    Vec3 position;
    Vec3 velocity;
    unsigned int color;
    float gravity;
    float size;
    float size_range;
    float axis_x;
    float axis_y;
    float turn_cosine;
    float turn_sine;
    float alpha;
    float drag;
    float lift;
} Sprite;

typedef struct Block {
    struct Block *previous;
    struct Block *next;
    Sprite *sprites;
    unsigned short first;
    unsigned short count;
} Block;

typedef struct {
    float matrix[16];
    char pad40[0x80];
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

extern unsigned int func_203908(float value);

static __inline__ unsigned int PackUv(unsigned short u, unsigned short v)
{
    return u | (v << 16);
}

static __inline__ float Abs(float x)
{
    return __builtin_fabsf(x);
}

static __inline__ float Max(float a, float b)
{
    return (a + b + Abs(a - b)) * 0.5f;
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

int func_100340(Vertex *out, int capacity, Block *list, Setup *setup)
{
    View *view = setup->view;
    Vertex *vertex = out;
    Vertex *limit = out + capacity;
    unsigned int uv_right = PackUv(setup->u, 0);
    unsigned int uv_bottom = PackUv(0, setup->v);
    unsigned int uv_corner = PackUv(setup->u, setup->v);
    float center_x = view->center.x;
    float center_y = view->center.y;
    float center_z = view->center.z;
    float width = view->width;
    float height = view->height;
    float scale_x = view->scale_x;
    float scale_y = view->scale_y;
    float m00 = view->matrix[0];
    float m01 = view->matrix[1];
    float m02 = view->matrix[2];
    float m03 = view->matrix[3];
    float m10 = view->matrix[4];
    float m11 = view->matrix[5];
    float m12 = view->matrix[6];
    float m13 = view->matrix[7];
    float m20 = view->matrix[8];
    float m21 = view->matrix[9];
    float m22 = view->matrix[10];
    float m23 = view->matrix[11];
    float m30 = view->matrix[12];
    float m31 = view->matrix[13];
    float m32 = view->matrix[14];
    float m33 = view->matrix[15];
    Block *block;

    for (block = list->next; block != list; block = block->next) {
        int room = limit - vertex;
        Sprite *first;
        Sprite *end;
        Sprite *sprite;

        if (room < block->count * 6) {
            block->count = room / 6;
            if (block->count == 0)
                continue;
        }
        first = block->sprites + block->first;
        end = first + block->count;
        sprite = first;
        do {
            float life = Max(0.0f, sprite->life);
            float x = sprite->position.x;
            float y = sprite->position.y;
            float z = sprite->position.z;
            float radius = sprite->size + life * sprite->size_range;
            int x0, y0, x1, y1, x2, y2, x3, y3, depth;
            unsigned int color;

            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 16 bytes longer */
                float px = x * m00 + y * m10 + z * m20 + m30;
                float py = x * m01 + y * m11 + z * m21 + m31;
                float pz = x * m02 + y * m12 + z * m22 + m32;
                float w = x * m03 + y * m13 + z * m23 + m33;
                float inverse;
                float size_x, size_y;
                float right_x, right_y;
                float up_x, up_y;
                float edge_x, edge_y;
                float size;
                float sx, sy, sz;
                float cx, cy;

                if (w < radius)
                    goto next;
                inverse = 1.0f / w;
                sx = px * inverse;
                sy = py * inverse;
                sz = pz * inverse;
                size = radius * inverse;
                size_x = scale_x * size;
                size_y = scale_y * size;
                right_x = sprite->axis_x * size_x;
                up_x = sprite->axis_y * size_x;
                right_y = sprite->axis_y * size_y;
                up_y = sprite->axis_x * size_y;
                cx = center_x + sx;
                cy = center_y + sy;
                edge_x = Abs(sx) - Abs(right_x) - Abs(up_x);
                edge_y = Abs(sy) - Abs(right_y) - Abs(up_y);
                x0 = cx - right_x - up_x;
                y0 = cy - right_y + up_y;
                x1 = cx - right_x + up_x;
                y1 = cy - right_y - up_y;
                x2 = cx + right_x - up_x;
                y2 = cy + right_y + up_y;
                x3 = cx + right_x + up_x;
                y3 = cy + right_y - up_y;
                depth = center_z + sz;
                if (width < edge_x || height < edge_y)
                    goto next;
                color = sprite->color | (func_203908(sprite->alpha * life) << 24);
            } while (0);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 12 bytes longer */
                Vertex *v = vertex;

                SET_VERTEX(v + 0, 0u, 0u, x0, y0, depth);
                SET_VERTEX(v + 1, 0u, color, x0, y0, depth);
                SET_VERTEX(v + 2, uv_bottom, color, x1, y1, depth);
                SET_VERTEX(v + 3, uv_right, color, x2, y2, depth);
                SET_VERTEX(v + 4, uv_corner, color, x3, y3, depth);
                SET_VERTEX(v + 5, uv_corner, 0u, x3, y3, depth);
            } while (0);
            vertex += 6;
        next:
            sprite++;
        } while (sprite != end);
        block->count = end - first;
        block->first = first - block->sprites;
    }
    return vertex - out;
}
