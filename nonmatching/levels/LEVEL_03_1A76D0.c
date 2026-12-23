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
 * Compiled 2940 bytes; 23 differing words by position, 25 after alignment; first difference
 * +0x148. No matching credit.
 * Remaining difference: the registers of the block limits, the order of three loads after
 * the call and the register of the converted depth. Size, control flow, stack slots, matrix
 * registers and the six vertices agree.
 * Reopen with new evidence for the set-up of the block limits; the depth part reacts to
 * checks before the division, of which retail shows no instruction.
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
    float color[4];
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
    float scaleX;
    float scaleY;
} View;

typedef struct {
    View *view;
    unsigned short width;
    unsigned short height;
} Setup;

extern float fabsf(float x);
extern unsigned int func_11F1C0(unsigned int color0, unsigned int color1, float blend);

#define SET_UV(vertex, uv)                                      \
    (vertex)->u = ((uv) & 0xFFFF);                              \
    (vertex)->v = (((uv) >> 16) & 0xFFFF);                      \
    (vertex)->q = 1.0f

#define SET_COLOR(vertex, rgba)                                 \
    (vertex)->color[0] = ((rgba) & 0xFF) * 0.5f;                \
    (vertex)->color[1] = (((rgba) & 0xFF00) >> 8) * 0.5f;       \
    (vertex)->color[2] = (((rgba) & 0xFF0000) >> 16) * 0.5f;    \
    (vertex)->color[3] = (((rgba) & 0xFF000000) >> 24) * 0.5f

#define SET_CLEAR(vertex)                                       \
    (vertex)->color[0] = 0.0f;                                  \
    (vertex)->color[1] = 0.0f;                                  \
    (vertex)->color[2] = 0.0f;                                  \
    (vertex)->color[3] = 0.0f

#define SET_POSITION(vertex, px, py, pz)                        \
    (vertex)->x = (px);                                         \
    (vertex)->y = (py);                                         \
    (vertex)->z = (pz);                                         \
    (vertex)->w = 1.0f

#define WRITE_CORNER(vertex, uv, rgba, px, py, pz)              \
    do {                                                        \
        Vertex *corner = (vertex);                              \
                                                                \
        SET_UV(corner, uv);                                     \
        SET_COLOR(corner, rgba);                                \
        SET_POSITION(corner, px, py, pz);                       \
    } while (0)

#define WRITE_CLEAR_CORNER(vertex, uv, px, py, pz)              \
    do {                                                        \
        Vertex *corner = (vertex);                              \
                                                                \
        SET_UV(corner, uv);                                     \
        SET_CLEAR(corner);                                      \
        SET_POSITION(corner, px, py, pz);                       \
    } while (0)

int func_1A76D0(Vertex *out, int capacity, Block *list, Setup *setup)
{
    Vertex *vertex = out;
    Vertex *limit = out + capacity;
    View *view = setup->view;
    unsigned int uv0 = setup->height << 16;
    unsigned int uv3 = setup->width;
    unsigned int uv2 = uv3 | uv0;
    unsigned int uv1 = 0;
    float centerX = view->center.x;
    float centerY = view->center.y;
    float centerZ = view->center.z;
    float width = view->width;
    float height = view->height;
    float scaleX = view->scaleX;
    float scaleY = view->scaleY;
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
        Sprite *sprite;
        Sprite *end;

        if (room < block->count * 6) {
            block->count = room / 6;
            if (block->count == 0)
                continue;
        }
        first = block->sprites + block->first;
        sprite = first;
        end = sprite + block->count;
        do {
            unsigned int color = func_11F1C0(sprite->color0, sprite->color1, sprite->blend);
            float x = sprite->position.x;
            float cosine = sprite->cosine;
            float size = sprite->size;
            float y = sprite->position.y;
            float sine = sprite->sine;
            float z = sprite->position.z;
            float clipX, clipY;
            int x0, y0, x1, y1, x2, y2, x3, y3, depth;

            do {
                float px = x * m00 + y * m10 + z * m20 + m30;
                float py = x * m01 + y * m11 + z * m21 + m31;
                float pz = x * m02 + y * m12 + z * m22 + m32;
                float w = x * m03 + y * m13 + z * m23 + m33;
                float inverse;
                float screenSize;
                float sizeX, sizeY;
                float screenY;
                float middleX, middleY;
                float alongX, alongY;
                float acrossX, acrossY;

                if (w < size) {
                    sprite++;
                    goto test;
                }
                inverse = 1.0f / w;
                screenSize = size * inverse;
                x = px * inverse;
                screenY = py * inverse;
                sizeX = scaleX * screenSize;
                sizeY = scaleY * screenSize;
                middleX = centerX + x;
                middleY = centerY + screenY;
                alongX = cosine * sizeX;
                alongY = sine * sizeY;
                acrossX = sine * sizeX;
                acrossY = cosine * sizeY;
                clipX = fabsf(x) - fabsf(alongX) - fabsf(acrossX);
                clipY = fabsf(screenY) - fabsf(alongY) - fabsf(acrossY);
                x0 = middleX - alongX - acrossX;
                y0 = middleY - alongY + acrossY;
                x1 = middleX - alongX + acrossX;
                y1 = middleY - alongY - acrossY;
                x2 = middleX + alongX - acrossX;
                y2 = middleY + alongY + acrossY;
                x3 = middleX + alongX + acrossX;
                y3 = middleY + alongY - acrossY;
                depth = centerZ + pz * inverse;
                if (width < clipX)
                    goto next;
                if (height < clipY) {
                    sprite++;
                    goto test;
                }
            } while (0);

            do {
                WRITE_CLEAR_CORNER(vertex, uv0, x0, y0, depth);
                WRITE_CORNER(vertex + 1, uv0, color, x0, y0, depth);
                WRITE_CORNER(vertex + 2, uv1, color, x1, y1, depth);
                WRITE_CORNER(vertex + 3, uv2, color, x2, y2, depth);
                WRITE_CORNER(vertex + 4, uv3, color, x3, y3, depth);
                WRITE_CLEAR_CORNER(vertex + 5, uv3, x3, y3, depth);
                vertex += 6;
            } while (0);
        next:
            sprite++;
        test:
            ;
        } while (sprite != end);
        block->count = end - first;
    }
    return vertex - out;
}
