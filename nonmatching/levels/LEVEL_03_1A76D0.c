/* RAC5 role
 * Symbol: func_1A76D0
 * Name: WriteRotatedSprites
 * Kind: descriptive
 * Subsystem: Graphics / Sprites
 * Confidence: medium
 * Behavior: Writes a turned square sprite as a strip of six vertices for
 *   every element of a list of blocks. It projects the position with the
 *   view matrix, leaves out elements that are nearer than their size or
 *   outside the screen, limits each block to the room in the output buffer,
 *   and returns the number of vertices written.
 * Evidence: The matrix, the screen center, the half width and height and
 *   the two scales come from the view record; each element holds a
 *   position, a size, a sine and cosine, two colors and a blend factor for
 *   func_11F1C0. The first and last vertex of a strip have a clear color.
 *   Which effect owns the list is not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1A76D0; 5 USA placements
 */

/* USA LEVEL_03.REL:0x1A76D0, 2940 bytes, 5 placements; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Compiled 2940 bytes; 11 differing words by position, 14 after alignment; first difference
 * +0x1C4. No matching credit.
 * Remaining difference: three places after the call: the size is loaded third in retail and
 * first here (3 words), the transformed x is in $f6 in retail and in $f0 here (2), and the
 * converted depth is in $f7 in retail and in $f4 here (6). They have one cause: this source
 * uses x again for the screen position, so it is allocated over several blocks. With a
 * screen position of its own the depth is right, but x then gets $f0. Size, control flow,
 * stack slots, the matrix registers and the six vertices agree. The registers of the 16
 * matrix values follow from the number of instructions in the loops.
 * Reopen with a form that keeps x in one block with three more instructions in its life.
 */
/* LEVEL_03:0x1A76D0 -- writes a turned square sprite for every element of a list that is on the screen, as a strip of six vertices. */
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

extern unsigned int func_11F1C0(unsigned int color0, unsigned int color1, float blend);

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

int func_1A76D0(Vertex *out, int capacity, Block *list, Setup *setup)
{
    View *view = setup->view;
    Vertex *vertex = out;
    Vertex *limit = out + capacity;
    unsigned int uv0 = PackUv(0, setup->v);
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
        unsigned int uv1 = 0;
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
            unsigned int color = func_11F1C0(sprite->color0, sprite->color1, sprite->blend);
            float cosine = sprite->cosine;
            float sine = sprite->sine;
            float radius = sprite->size;
            float x = sprite->position.x;
            float y = sprite->position.y;
            float z = sprite->position.z;
            int x0, y0, x1, y1, x2, y2, x3, y3, depth;

            do {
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
                float sy, sz;
                float cx, cy;

                if (w < radius)
                {
                    sprite++;
                    goto test;
                }
                inverse = 1.0f / w;
                x = px * inverse;
                sy = py * inverse;
                sz = pz * inverse;
                size = radius * inverse;
                size_x = scale_x * size;
                size_y = scale_y * size;
                right_x = cosine * size_x;
                up_x = sine * size_x;
                right_y = sine * size_y;
                up_y = cosine * size_y;
                cx = center_x + x;
                cy = center_y + sy;
                edge_x = Abs(x) - Abs(right_x) - Abs(up_x);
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
            do {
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
        test:
            ;
        } while (sprite != end);
        block->count = end - first;
    }
    return vertex - out;
}
