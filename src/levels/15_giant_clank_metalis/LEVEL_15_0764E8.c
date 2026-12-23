/* RAC5 role
 * Symbol: func_0764E8
 * Name: DrawBeamStrips
 * Kind: descriptive
 * Subsystem: Particles / Beams
 * Confidence: high
 * Behavior: Writes the vertices for every visible beam of a list of blocks.
 *   A beam has a start and an end point, a width and a color for each end, and
 *   a texture row. The wide direction is the cross product of the beam
 *   direction and the direction to the eye, or straight up when both are
 *   parallel. Each beam becomes a strip of six vertices whose first and last
 *   vertex are clear, so that separate strips can follow each other. Beams are
 *   skipped when the output buffer has no room for six vertices. The count of
 *   each block is written back, a global counter is cleared, and the number of
 *   vertices written is returned.
 * Evidence: The 48-byte vertices are those of the other sprite writers
 *   (texture coordinates, a scale of 1, four color values, position), the
 *   elements are 0x70 bytes as registered by LEVEL_01:0x093BC8 together with
 *   this function, and texture coordinates are 16-bit fractions of the texture
 *   size. The structure names are inferred from this use.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0764E8, LEVEL_21.REL + 0x0764E8; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0764E8 */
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
    char pad00[4];
    unsigned char mirrored;
    unsigned char hidden;
    unsigned char row;
    char pad07;
    unsigned int startColor;
    Vec3 start;
    float startWidth;
    unsigned int endColor;
    Vec3 end;
    float endWidth;
    char pad30[0x40];
} Beam;

typedef struct Block {
    struct Block *previous;
    struct Block *next;
    Beam *beams;
    unsigned short first;
    unsigned short count;
} Block;

typedef struct {
    char pad00[0x70];
    Vec3 eye;
} View;

typedef struct {
    View *view;
} Setup;

extern int D_0014B018;

extern float sqrtf(float x);

#define SET_UV(vertex, uv)                                      \
    (vertex)->u = ((uv) & 0xFFFF) * (1.0f / 32768.0f);          \
    (vertex)->v = (((uv) >> 16) & 0xFFFF) * (1.0f / 32768.0f);  \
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

int func_0764E8(Vertex *out, int capacity, Block *list, Setup *setup)
{
    Vertex *vertex = out;
    Vertex *limit = out + capacity;
    Block *block;
    Block *next;

    for (block = list->next, next = block->next; block != list; block = next, next = block->next) {
        Beam *beam = block->beams + block->first;
        Beam *end = beam + block->count;

        do {
            if (!beam->hidden) {
                View *view = setup->view;
                float startX = beam->start.x;
                float startY = beam->start.y;
                float startZ = beam->start.z;
                float endX = beam->end.x;
                float endY = beam->end.y;
                float endZ = beam->end.z;
                float alongX = endX - startX;
                float alongY = endY - startY;
                float alongZ = endZ - startZ;
                float eyeX = view->eye.x - startX;
                float eyeY = view->eye.y - startY;
                float eyeZ = view->eye.z - startZ;
                float sideX = alongY * eyeZ - alongZ * eyeY;
                float sideY = alongZ * eyeX - alongX * eyeZ;
                float sideZ = alongX * eyeY - alongY * eyeX;
                float square = sideX * sideX + sideY * sideY + sideZ * sideZ;
                float x, y, z;
                float startSideX, startSideY, startSideZ;
                float endSideX, endSideY, endSideZ;
                float startLeftX, startLeftY, startLeftZ;
                float startRightX, startRightY, startRightZ;
                float endLeftX, endLeftY, endLeftZ;
                float endRightX, endRightY, endRightZ;
                unsigned int startColor;
                unsigned int endColor;
                unsigned int uv0, uv1, uv2, uv3;

                if (square < 9.999999e-9f) {
                    x = 0.0f;
                    y = 1.0f;
                    z = 0.0f;
                } else {
                    float scale = 1.0f / sqrtf(square);

                    x = sideX * scale;
                    y = sideY * scale;
                    z = sideZ * scale;
                }
                startSideX = x * beam->startWidth;
                startSideY = y * beam->startWidth;
                startSideZ = z * beam->startWidth;
                endSideX = x * beam->endWidth;
                endSideY = y * beam->endWidth;
                endSideZ = z * beam->endWidth;
                startRightX = startX + startSideX;
                startRightY = startY + startSideY;
                startRightZ = startZ + startSideZ;
                startLeftX = startX - startSideX;
                startLeftY = startY - startSideY;
                startLeftZ = startZ - startSideZ;
                endRightX = endX + endSideX;
                endRightY = endY + endSideY;
                endRightZ = endZ + endSideZ;
                endLeftX = endX - endSideX;
                endLeftY = endY - endSideY;
                endLeftZ = endZ - endSideZ;
                uv1 = beam->row << 7;
                uv0 = uv1;
                if (beam->mirrored)
                    uv0 += 0x8000;
                else
                    uv1 += 0x8000;
                uv2 = uv0 | 0x80000000;
                uv3 = uv1 | 0x80000000;
                startColor = beam->startColor;
                endColor = beam->endColor;
                if (limit - vertex >= 6) {
                    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 15 of 703 words differ */
                        WRITE_CLEAR_CORNER(vertex, uv0, startRightX, startRightY, startRightZ);
                        WRITE_CORNER(vertex + 1, uv0, startColor, startRightX, startRightY, startRightZ);
                        WRITE_CORNER(vertex + 2, uv2, startColor, startLeftX, startLeftY, startLeftZ);
                        WRITE_CORNER(vertex + 3, uv1, endColor, endRightX, endRightY, endRightZ);
                        WRITE_CORNER(vertex + 4, uv3, endColor, endLeftX, endLeftY, endLeftZ);
                        WRITE_CLEAR_CORNER(vertex + 5, uv3, endLeftX, endLeftY, endLeftZ);
                        vertex += 6;
                    } while (0);
                }
            }
            beam++;
        } while (beam != end);
        block->count = end - (block->beams + block->first);
    }
    D_0014B018 = 0;
    return vertex - out;
}
