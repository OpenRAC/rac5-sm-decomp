/* RAC5 role
 * Symbol: func_0A2AB0
 * Name: BuildScreenGridStrip
 * Kind: descriptive
 * Subsystem: Rendering / Screen effects
 * Confidence: high
 * Behavior: Fills a table of 48-byte vertices that forms one triangle strip
 *   over the whole screen, divided into the given columns and rows. Positions
 *   run from -1 to 1 and texture coordinates from 0 to 1 in steps of a 32768
 *   scale; every color channel is 128. Each row goes in the opposite direction
 *   to the row before it, so the strip never jumps back.
 * Evidence: Two vertices are written per column with the upper and lower row
 *   values, and the horizontal steps change sign after each row. The accepted
 *   caller LEVEL_04_19C8F0 passes a table, the value 0x18 and a 3 by 3 grid;
 *   the second argument is not read here.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0A2AB0, LEVEL_08.REL + 0x0A8198; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_04.REL:0x0A2AB0 */
typedef struct {
    float s, t, q;
    float pad0C;
    float r, g, b, a;
    float x, y;
    int z;
    float w;
} Vertex;

#define TEXEL (1.0f / 32768.0f)

#define SET_VERTEX(v, s0, t0, x0, y0) \
    do { \
        (v)->s = (s0); \
        (v)->t = (t0); \
        (v)->q = 1.0f; \
        (v)->r = 128.0f; \
        (v)->g = 128.0f; \
        (v)->b = 128.0f; \
        (v)->a = 128.0f; \
        (v)->x = (x0); \
        (v)->y = (y0); \
        (v)->z = 0; \
        (v)->w = 1.0f; \
    } while (0)

void func_0A2AB0(Vertex *out, int unused, int columns, int rows)
{
    float dx = 2.0f / columns;
    float dy = 2.0f / rows;
    int dv = 0x8000 / rows;
    int du = 0x8000 / columns;
    float x = -1.0f;
    float y = 1.0f;
    int u = 0;
    int v = 0;
    unsigned int row;
    unsigned int column;
    Vertex *next;

    for (row = 0; row < (unsigned int)rows; row++) {
        float t = (float)v * TEXEL;
        float bottom = y - dy;
        unsigned int nextV = v + dv;

        for (column = 0; column <= (unsigned int)columns; column++) {
            SET_VERTEX(out, (float)u * TEXEL, t, x, y);
            next = out + 1;
            SET_VERTEX(next, (float)u * TEXEL, (float)nextV * TEXEL, x, bottom);
            x += dx;
            u += du;
            out += 2;
        }
        v = nextV;
        y = bottom;
        dx = -dx;
        du = -du;
        x += dx;
        u += du;
    }
}
