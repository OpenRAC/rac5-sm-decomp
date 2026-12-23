/* RAC5 role
 * Symbol: func_097BC0
 * Name: DrawScreenSprite
 * Kind: descriptive
 * Subsystem: Drawing / Sprites
 * Confidence: high
 * Behavior: Draws a textured sprite that always faces the screen at a world
 *   position. It projects the point with the camera's matrix, scales the given
 *   width and height by the distance, and returns without drawing if the point
 *   is too close or the sprite lies fully outside the view. Otherwise it
 *   reserves two corner vertices in the view's vertex buffer, clamps the depth
 *   after adding the bias, and writes texture coordinates in texels, color and
 *   screen position for both corners.
 * Evidence: func_095220 submits a run of vertices for a view, D_00283D88 and
 *   D_00283D90 are the accepted write position and free size of the vertex
 *   buffer of each view, and func_095C00 is DRAW_GetTextureSize. The camera
 *   offsets are read as center, limits and scale from the way they are used in
 *   the projection.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x097BC0; one complete USA placement
 */

/* LEVEL_09.REL:0x097BC0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float m[16];
} Mat4;

typedef struct {
    Mat4 projection;
    char pad_40[0x80];
    float center_x;
    float center_y;
    float center_z;
    float limit_x;
    float limit_y;
    float scale_x;
    float scale_y;
    int pad_DC;
    int view;
} Camera;

typedef struct {
    float u;
    float v;
    float q;
    float pad_0C;
    float r;
    float g;
    float b;
    float a;
    float x;
    float y;
    float z;
    float w;
} Vertex;

extern int D_001FA578[];
extern int D_001FA5A0[];
extern int D_00283D88[];
extern int D_00283D90[];
extern int D_00283DA8[];
extern int D_00283DB0[];
extern int D_00283DB8[];

extern float fabsf(float x);
extern int func_095220(int vertices, int count, unsigned int state, int d, int e, void *mesh, unsigned int view);
extern void func_095C00(int *width, int *height, int texture);
extern unsigned int func_1D50E0(float value);

static __inline__ int Min(int a, int b)
{
    int result = b;

    if (a < b)
        result = a;
    return result;
}

static __inline__ int Reserve(int count, unsigned int state, int view)
{
    int mask = D_001FA5A0[(state >> 2) & 1] - 1;
    int base = D_00283D88[view];
    int start = (base + mask) & ~mask;
    int left = D_00283D90[view] - (start - base);
    int size = D_001FA578[(state >> 2) & 1] * count;
    int result = 0;

    if (left >= size) {
        D_00283DB8[view] = -1;
        D_00283D90[view] = left - size;
        D_00283D88[view] = start + size;
        D_00283DA8[view] = 0;
        D_00283DB0[view] = 0;
        if (func_095220(start, count, state, 0, 0, 0, view))
            result = start;
    }
    return result;
}

static __inline__ void SetColor(Vertex *v, unsigned int color)
{
    v->r = (color & 0xFF) * 0.5f;
    v->g = ((color & 0xFF00) >> 8) * 0.5f;
    v->b = ((color & 0xFF0000) >> 16) * 0.5f;
    v->a = ((color & 0xFF000000) >> 24) * 0.5f;
}

static __inline__ void SetPosition(Vertex *v, int x, int y, int z)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = 1.0f;
}

static __inline__ void SetTexture(Vertex *v, unsigned int uv)
{
    v->u = uv & 0xFFFF;
    v->v = (uv >> 16) & 0xFFFF;
}

static __inline__ unsigned int PackTexture(float u, float v, const int *width, const int *height)
{
    return func_1D50E0(u * *width) | func_1D50E0(v * *height) << 16;
}

void func_097BC0(Camera *camera, Vec3 *position, unsigned int state, unsigned int color, int bias, float width, float height, float u0, float u1, float v0, float v1)
{
    float center_x, center_y, center_z, limit_x, limit_y, scale_x, scale_y;
    float size;
    float m0, m1, m2, m3, m4, m5, m6, m7, m8, m9, m10, m11, m12, m13, m14, m15;
    float px;
    float py;
    float pz;
    float x;
    float y;
    float z;
    float w;
    float inverse;
    float screen_x;
    float screen_y;
    float half_x;
    float half_y;
    float outside_x;
    float outside_y;
    int left;
    int top;
    int right;
    int bottom;
    int depth;
    int view;
    int texture_width;
    int texture_height;
    unsigned int first;
    unsigned int second;
    Vertex *vertex;

    center_x = camera->center_x;
    center_y = camera->center_y;
    center_z = camera->center_z;
    limit_x = camera->limit_x;
    limit_y = camera->limit_y;
    scale_x = camera->scale_x;
    scale_y = camera->scale_y;
    px = position->x;
    py = position->y;
    pz = position->z;
    m0 = camera->projection.m[0];
    m1 = camera->projection.m[1];
    m2 = camera->projection.m[2];
    m3 = camera->projection.m[3];
    m4 = camera->projection.m[4];
    m5 = camera->projection.m[5];
    m6 = camera->projection.m[6];
    m7 = camera->projection.m[7];
    m8 = camera->projection.m[8];
    m9 = camera->projection.m[9];
    m10 = camera->projection.m[10];
    m11 = camera->projection.m[11];
    m12 = camera->projection.m[12];
    m13 = camera->projection.m[13];
    m14 = camera->projection.m[14];
    m15 = camera->projection.m[15];
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 28 bytes shorter */
        x = px * m0 + py * m4 + pz * m8 + m12;
        y = px * m1 + py * m5 + pz * m9 + m13;
        z = px * m2 + py * m6 + pz * m10 + m14;
        w = px * m3 + py * m7 + pz * m11 + m15;
        size = height;
        if (height < width)
            size = width;
        if (w < size)
            return;
        inverse = 1.0f / w;
        half_x = scale_x * (width * inverse);
        screen_x = x * inverse;
        screen_y = y * inverse;
        depth = center_z + z * inverse;
        half_y = scale_y * (height * inverse);
        outside_y = fabsf(screen_y) - half_y;
        outside_x = fabsf(screen_x) - half_x;
        left = center_x + screen_x - half_x;
        top = center_y + screen_y - half_y;
        right = center_x + screen_x + half_x;
        bottom = center_y + screen_y + half_y;
        if (outside_x > limit_x)
            return;
        if (outside_y > limit_y)
            return;
    } while (0);
    view = camera->view;
    state = (state & 0xFFFFFFC3) | 4;
    state &= 0xFFFFFFFC;
    vertex = (Vertex *)Reserve(2, state, view);
    if (vertex == 0)
        return;
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 22 of 506 words differ */
        depth = Min(depth + bias, 0xFFFFFF);
        if (depth < 0)
            depth = 0;
        func_095C00(&texture_width, &texture_height, (state >> 16) & 0x7FF);
    } while (0);
    first = PackTexture(u0, v0, &texture_width, &texture_height);
    second = PackTexture(u1, v1, &texture_width, &texture_height);
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes longer */
        SetTexture(vertex, first);
        SetPosition(vertex, left, top, depth);
        SetColor(vertex, color);
    } while (0);
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
        vertex++;
        SetTexture(vertex, second);
        vertex->q = 1.0f;
        SetColor(vertex, color);
        SetPosition(vertex, right, bottom, depth);
    } while (0);
}
