/* RAC5 role
 * Symbol: func_0B1808
 * Name: DrawRotatedRectangle
 * Kind: descriptive
 * Subsystem: Interface / Primitive drawing
 * Confidence: high
 * Behavior: Draws a rectangle around a center point with a horizontal and a
 *   vertical scale, a rotation angle and one color per corner. It converts the
 *   scales, the cosine and the sine to fixed point with 11 fraction bits,
 *   transforms the four corners, writes them as color and position records to
 *   the scratchpad and submits the four vertices.
 * Evidence: The four corners are built from the half width and half height,
 *   scaled, rotated with cosf and sinf and moved by the center, then
 *   func_0A9D40 receives the count 4 and the scratchpad address. The caller
 *   turns two corner points into a center and a size. func_0A5B40(9) with the
 *   flag words D_002152A8 and D_002152AC switches a drawing state whose
 *   meaning is not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0B1808; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0B1808 */
typedef struct {
    short x;
    short y;
    short z;
} Point;

typedef struct {
    unsigned int color;
    float x;
    float y;
    float z;
} Vertex;

extern unsigned int D_002152A8;
extern unsigned int D_002152AC;

extern void func_0AE650(void);
extern void func_0A5B40(int state);
extern void func_0A9D40(unsigned int count, unsigned int *vertices, unsigned int depth);
extern float cosf(float x);
extern float sinf(float x);

static __inline__ int ToFixed(float value)
{
    if (value == 1.0f) {
        return 0x800;
    }
    if (value == 0.0f) {
        return 0;
    } else {
        int whole = (int)value;

        return (int)((value - (float)whole) * 2047.0f) | (whole << 11);
    }
}

static __inline__ int Multiply(int value, int factor)
{
    if (factor == 0x800) {
        return value;
    }
    return (value * factor) >> 11;
}

static __inline__ void EnableState(void)
{
    if ((D_002152A8 & 4) == 0 || (D_002152AC & 4) != 0) {
        func_0A5B40(9);
        D_002152AC &= ~4;
        D_002152A8 |= 4;
    }
}

void func_0B1808(short center_x, short center_y, short width, short height, float scale_x, float scale_y,
                 unsigned int color0, unsigned int color1, unsigned int color2, unsigned int color3, float angle)
{
    Vertex *vertex;
    int sx;
    int sy;
    int c;
    int s;
    int i;

    func_0AE650();
    EnableState();
    sx = ToFixed(scale_x);
    sy = ToFixed(scale_y);
    c = ToFixed(cosf(angle));
    s = ToFixed(sinf(angle));
    {
        short w = width >> 1;
        short h = height >> 1;
        Point points[4] = {{-w, -h}, {w, -h}, {-w, h}, {w, h}};
        unsigned int colors[4] = {color0, color1, color2, color3};

        vertex = (Vertex *)0x70000000;
        for (i = 0; i < 4; i++) {
            Point point;
            int x;
            int y;

            vertex->color = colors[i];
            point = points[i];
            point.x = Multiply(point.x, sx);
            point.y = Multiply(point.y, sy);
            x = Multiply(point.x, c) - Multiply(point.y, s);
            y = Multiply(point.y, c) + Multiply(point.x, s);
            point.x = center_x + x;
            point.y = center_y + y;
            vertex->x = (float)point.x + 0.0f;
            vertex->y = (float)point.y + 0.0f;
            vertex->z = 0.0f;
            vertex++;
        }
    }
    func_0A9D40(4, (unsigned int *)0x70000000, 0xFFFFFF);
}
