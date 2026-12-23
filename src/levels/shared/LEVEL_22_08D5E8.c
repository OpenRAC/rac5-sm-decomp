/* RAC5 role
 * Symbol: func_08D5E8
 * Name: BuildStripGrid
 * Kind: descriptive
 * Subsystem: Moby / Air race speed surface
 * Confidence: high
 * Behavior: Fills an array of strip vertices for a flat grid that covers the
 *   square from -1 to 1. For each row it writes one vertex on the near edge
 *   and one on the far edge per column, and changes the column direction after
 *   each row, so that the strip continues without a break. The texture
 *   coordinates run from 0 to 1 in 16-bit steps, the color is 127.5 in all
 *   four components and the height is 0. The vertex count is not read. Returns
 *   nothing.
 * Evidence: The activate callback of AirRaceSpeedSurface at
 *   LEVEL_22:0x117000 allocates (columns + 1) * rows * 2 vertices of 48 bytes
 *   and passes them to this function with both counts.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x08D5E8, LEVEL_23.REL + 0x094FC8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_22.REL:0x08D5E8 */
typedef struct {
    float u;
    float v;
    float q;
    int pad_0C;
    float color[4];
    float x;
    float y;
    float z;
    float w;
} Vertex;

#define SET_VERTEX(p, uv, px, pz)                             \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it the code is 8 bytes shorter */ \
        (p)->u = ((uv) & 0xFFFF) * (1.0f / 32768.0f);         \
        (p)->v = (((uv) >> 16) & 0xFFFF) * (1.0f / 32768.0f); \
        (p)->q = 1.0f;                                        \
        (p)->color[0] = 127.5f;                               \
        (p)->color[1] = 127.5f;                               \
        (p)->color[2] = 127.5f;                               \
        (p)->color[3] = 127.5f;                               \
        (p)->x = (px);                                        \
        (p)->y = 0.0f;                                        \
        (p)->z = (pz);                                        \
        (p)->w = 1.0f;                                        \
    } while (0)

static inline unsigned int PackUv(unsigned short u, unsigned short v)
{
    return u | (v << 16);
}

static inline void SetVertex(Vertex *vertex, unsigned short u, unsigned short v, float x, float z)
{
    SET_VERTEX(vertex, PackUv(u, v), x, z);
}

void func_08D5E8(Vertex *vertex, unsigned int count, int columns, int rows)
{
    unsigned short u_step = 0x8000 / columns;
    unsigned short v_step = 0x8000 / rows;
    float x_step = 2.0f / columns;
    float z_step = 2.0f / rows;
    unsigned short u = 0;
    unsigned short v = 0;
    float x = -1.0f;
    float z = -1.0f;
    unsigned int row;
    unsigned int column;

    for (row = 0; row < rows; row++) {
        unsigned short next_v = v + v_step;
        float next_z = z + z_step;

        for (column = 0; column <= columns; column++) {
            SetVertex(&vertex[0], u, v, x, z);
            SetVertex(&vertex[1], u, next_v, x, next_z);
            x += x_step;
            u += u_step;
            vertex += 2;
        }
        z = next_z;
        v = next_v;
        x_step = -x_step;
        x += x_step;
        u_step = -u_step;
        u += u_step;
    }
}
