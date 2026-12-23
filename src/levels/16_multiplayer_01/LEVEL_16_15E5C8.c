/* RAC5 role
 * Symbol: func_15E5C8
 * Name: BuildSpriteStrips
 * Kind: descriptive
 * Subsystem: Rendering / Sprites
 * Confidence: high
 * Behavior: Walks a list of sprite blocks and writes six vertices for every
 *   sprite that is in front of the camera and on the screen. It moves the
 *   position through the view matrix, divides by the depth, turns the corners
 *   by the stored sine and cosine and lowers the count of a block when the
 *   output has no room. It returns the number of vertices written.
 * Evidence: func_101378 mixes the two colors of the sprite. The first and
 *   last vertex of a sprite have color zero, which hides the joints of the
 *   strip. In LEVEL_16 the setup of the mushroom cloud registers the same body
 *   as the draw callback of a 72-byte particle; the caller in LEVEL_03 is not
 *   named.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x15E5C8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x15E5C8 */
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
    Vec3 position;
    char pad0C[0x18];
    float blend;
    unsigned int color1;
    unsigned int color0;
    float sine;
    float cosine;
    char pad38[4];
    float size;
    char pad40[8];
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

extern unsigned int func_101378(unsigned int color0, unsigned int color1, float blend);

static __inline__ unsigned int PackUv(unsigned short u, unsigned short v)
{
    return u | (v << 16);
}

static __inline__ float Abs(float x)
{
    return __builtin_fabsf(x);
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

int func_15E5C8(Vertex *out, int capacity, Block *list, Setup *setup)
{
    View *view = setup->view;
    Vertex *vertex = out;
    Vertex *limit = out + capacity;
    unsigned int uv0 = PackUv(0, setup->v);
    unsigned int uv1 = PackUv(0, 0);
    unsigned int uv2 = PackUv(setup->u, setup->v);
    unsigned int uv3 = PackUv(setup->u, 0);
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
            unsigned int color = func_101378(sprite->color0, sprite->color1, sprite->blend);
            float cosine, sine, radius, x, y, z;
            int x0, y0, x1, y1, x2, y2, x3, y3, depth;

            x = sprite->position.x;
            y = sprite->position.y;
            z = sprite->position.z;
            radius = sprite->size;
            cosine = sprite->cosine;
            sine = sprite->sine;
            /* FAKEMATCH: writes the position back unchanged, where the sibling draw functions store the moved position.
             * The compiler drops the three stores after register allocation; load order and registers need them. */
            sprite->position.x = x;
            sprite->position.y = y;
            sprite->position.z = z;

            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes longer */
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
                right_x = cosine * size_x;
                up_x = sine * size_x;
                right_y = sine * size_y;
                up_y = cosine * size_y;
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
            } while (0);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 37 of 735 words differ */
                Vertex *v = vertex;

                SET_VERTEX(v + 0, uv0, 0u, x0, y0, depth);
                SET_VERTEX(v + 1, uv0, color, x0, y0, depth);
                SET_VERTEX(v + 2, uv1, color, x1, y1, depth);
                SET_VERTEX(v + 3, uv2, color, x2, y2, depth);
                SET_VERTEX(v + 4, uv3, color, x3, y3, depth);
                SET_VERTEX(v + 5, uv3, 0u, x3, y3, depth);
            } while (0);
            vertex += 6;
        next:
            sprite++;
        } while (sprite != end);
        block->count = end - first;
    }
    return vertex - out;
}
