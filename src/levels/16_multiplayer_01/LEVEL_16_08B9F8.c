/* RAC5 role
 * Symbol: func_08B9F8
 * Name: DrawRotatedBillboard
 * Kind: descriptive
 * Subsystem: Graphics / Draw list
 * Confidence: high
 * Behavior: Draws a textured rectangle that always faces the camera. The
 *   position is projected with the view matrix; the function stops when the
 *   point is nearer than the half size or when the rotated rectangle lies
 *   outside the view limits. Otherwise it reserves four vertices of the format
 *   of the given state word in the vertex buffer of the view, turns the half
 *   width and half height by the given cosine and sine, clamps the biased
 *   depth to 24 bits, scales the texture coordinates by the texture size and
 *   writes the four corners with the given color.
 * Evidence: D_00254150 and D_00254158 are the vertex cursor and the free
 *   space per draw context (reset by DRAW_BeginUpdate), func_0894F0 queues the
 *   primitive, func_089ED0 is DRAW_GetTextureSize and func_196D18 converts a
 *   float to an unsigned integer. LEVEL_06:0x19A678 calls it with a random
 *   size and a random angle. The meaning of the depth bias is read from its
 *   use only.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x08B9F8; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x08B9F8 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct DrawView {
    float m[4][4];
    unsigned char pad_40[0x80];
    float center_x;
    float center_y;
    float depth_offset;
    float limit_x;
    float limit_y;
    float scale_x;
    float scale_y;
    unsigned char pad_DC[4];
    unsigned int context;
} DrawView;

typedef struct Vertex {
    float u;
    float v;
    float q;
    int pad_0C;
    float r;
    float g;
    float b;
    float a;
    float x;
    float y;
    float z;
    float w;
} Vertex;

extern int D_001C56A8[];
extern int D_001C56D0[];
extern unsigned int D_00254150[];
extern int D_00254158[];
extern int D_00254170[];
extern int D_00254178[];
extern int D_00254180[];

extern int func_0894F0(unsigned int vertices, int count, unsigned int state, int d, int e, int f, unsigned int view);
extern void func_089ED0(int *w, int *h, int fmt);
extern unsigned int func_196D18(float value);

static __inline__ float Fabs(float x)
{
    return __builtin_fabsf(x);
}

static __inline__ int Min(int a, int b)
{
    return a < b ? a : b;
}

#define SET_VERTEX(vertex_, uv_, color_, x_, y_, z_) \
    do { \
        Vertex *p = (vertex_); \
        unsigned int uv = (uv_); \
        unsigned int c = (color_); \
        p->u = (float)(uv & 0xFFFF); \
        p->v = (float)((uv >> 16) & 0xFFFF); \
        p->q = 1.0f; \
        p->r = (float)(c & 0xFF) * 0.5f; \
        p->g = (float)((c & 0xFF00) >> 8) * 0.5f; \
        p->b = (float)((c & 0xFF0000) >> 16) * 0.5f; \
        p->a = (float)((c & 0xFF000000) >> 24) * 0.5f; \
        p->x = (float)(x_); \
        p->y = (float)(y_); \
        p->z = (float)(z_); \
        p->w = 1.0f; \
    } while (0)

static __inline__ void *Reserve(unsigned int state, int count, const DrawView *owner)
{
    unsigned int mask = D_001C56D0[(state >> 2) & 0xF] - 1;
    unsigned int view = owner->context;
    unsigned int tail = D_00254150[view];
    unsigned int vertices = (tail + mask) & ~mask;
    int space = D_00254158[view] - (vertices - tail);
    int size = D_001C56A8[(state >> 2) & 0xF] * count;

    if (space < size)
        return 0;
    D_00254180[view] = -1;
    D_00254158[view] = space - size;
    D_00254150[view] = vertices + size;
    D_00254170[view] = 0;
    D_00254178[view] = 0;
    if (func_0894F0(vertices, count, state, 0, 0, 0, view) == 0)
        return 0;
    return (void *)vertices;
}

void func_08B9F8(const DrawView *view, const Vec3 *pos, unsigned int state,
                 float half_width, float half_height, float cosine, float sine, unsigned int color, int bias,
                 float u0, float u1, float v0, float v1)
{
    float center_x = view->center_x;
    float center_y = view->center_y;
    float depth_offset = view->depth_offset;
    float limit_x = view->limit_x;
    float limit_y = view->limit_y;
    float scale_x = view->scale_x;
    float scale_y = view->scale_y;
    float x = pos->x;
    float y = pos->y;
    float z = pos->z;
    float m00 = view->m[0][0];
    float m01 = view->m[0][1];
    float m02 = view->m[0][2];
    float m03 = view->m[0][3];
    float m10 = view->m[1][0];
    float m11 = view->m[1][1];
    float m12 = view->m[1][2];
    float m13 = view->m[1][3];
    float m20 = view->m[2][0];
    float m21 = view->m[2][1];
    float m22 = view->m[2][2];
    float m23 = view->m[2][3];
    float m30 = view->m[3][0];
    float m31 = view->m[3][1];
    float m32 = view->m[3][2];
    float m33 = view->m[3][3];
    float clip_x;
    float clip_y;
    float clip_z;
    float clip_w;
    float radius;
    float inv;
    float sx;
    float sy;
    float sz;
    float px;
    float py;
    float xa;
    float xb;
    float ya;
    float yb;
    float over_x;
    float over_y;
    float fx0;
    float fy0;
    float fx1;
    float fy1;
    float fx2;
    float fy2;
    float fx3;
    float fy3;
    int x0;
    int y0;
    int x1;
    int y1;
    int x2;
    int y2;
    int x3;
    int y3;
    int depth;
    Vertex *vertex;
    int w;
    int h;
    unsigned int left;
    unsigned int right;
    unsigned int top;
    unsigned int bottom;
    unsigned int uv0;
    unsigned int uv1;
    unsigned int uv2;
    unsigned int uv3;

    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 16 bytes shorter */
        clip_x = x * m00 + y * m10 + z * m20 + m30;
        clip_y = x * m01 + y * m11 + z * m21 + m31;
        clip_z = x * m02 + y * m12 + z * m22 + m32;
        clip_w = x * m03 + y * m13 + z * m23 + m33;
        radius = half_width > half_height ? half_width : half_height;
        if (clip_w < radius)
            return;
        inv = 1.0f / clip_w;
        sx = clip_x * inv;
        sy = clip_y * inv;
        sz = clip_z * inv;
        px = center_x + sx;
        py = center_y + sy;
        xa = cosine * (scale_x * (half_width * inv));
        xb = sine * (scale_x * (half_height * inv));
        ya = sine * (scale_y * (half_width * inv));
        yb = cosine * (scale_y * (half_height * inv));
        over_x = Fabs(sx) - Fabs(xa) - Fabs(xb);
        over_y = Fabs(sy) - Fabs(ya) - Fabs(yb);
        fy0 = py - ya + yb;
        fx0 = px - xa - xb;
        fy1 = py - ya - yb;
        fx1 = px - xa + xb;
        fy2 = py + ya + yb;
        fx2 = px + xa - xb;
        fy3 = py + ya - yb;
        fx3 = px + xa + xb;
        x0 = (int)fx0;
        y0 = (int)fy0;
        x1 = (int)fx1;
        y1 = (int)fy1;
        x2 = (int)fx2;
        y2 = (int)fy2;
        x3 = (int)fx3;
        y3 = (int)fy3;
        depth = (int)(depth_offset + sz);
        if (over_x > limit_x)
            return;
        if (over_y > limit_y)
            return;
    } while (0);
    vertex = Reserve(state, 4, view);
    if (vertex == 0)
        return;
    bias = Min(depth + bias, 0xFFFFFF);
    if (bias < 0)
        bias = 0;
    func_089ED0(&w, &h, (state >> 16) & 0x7FF);
    left = func_196D18(u0 * w);
    right = func_196D18(u1 * w);
    top = func_196D18(v0 * h);
    bottom = func_196D18(v1 * h);
    uv0 = left | (top << 16);
    uv1 = left | (bottom << 16);
    uv2 = right | (top << 16);
    uv3 = right | (bottom << 16);
    SET_VERTEX(vertex, uv0, color, x0, y0, bias);
    SET_VERTEX(vertex + 1, uv1, color, x1, y1, bias);
    SET_VERTEX(vertex + 2, uv2, color, x2, y2, bias);
    SET_VERTEX(vertex + 3, uv3, color, x3, y3, bias);
}
