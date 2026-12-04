/* LEVEL_06:0x094020 -- projects a textured quad and reserves its draw packet. */
struct QuadView {
    float transform[4][4];
    unsigned char pad_40[0x80];
    float center_x;
    float center_y;
    float depth_offset;
    float limit_x;
    float limit_y;
    float scale_x;
    float scale_y;
    unsigned char pad_DC[4];
    unsigned int buffer_index;
};

struct QuadVertex {
    float u, v, q;
    unsigned int reserved;
    float r, g, b, a;
    float x, y, z, w;
};

extern int D_001FF7F8[];
extern unsigned int D_001FF820[];
extern int *D_00289388[];
extern int D_00289390[];
extern int D_002893A8[];
extern int D_002893B0[];
extern int D_002893B8[];

extern int func_091680(int, int, int, int, int, int, unsigned int);
extern void func_092060(unsigned int *, unsigned int *, unsigned int);
extern unsigned int func_1DA1C0(float);

#define PROJECT_COMPONENT(n) \
    (x * view->transform[0][n] + y * view->transform[1][n] + \
     z * view->transform[2][n] + view->transform[3][n])

#define SET_VERTEX(vertex, tex_u, tex_v, px, py) do { \
    (vertex).u = (float)((tex_u) & 0xffffu); \
    (vertex).v = (float)(((tex_u) | ((tex_v) << 16)) >> 16); \
    (vertex).q = 1.0f; \
    (vertex).r = (float)(rgba & 0xffu) * 0.5f; \
    (vertex).g = (float)((rgba & 0xff00u) >> 8) * 0.5f; \
    (vertex).b = (float)((rgba & 0xff0000u) >> 16) * 0.5f; \
    (vertex).a = (float)(rgba >> 24) * 0.5f; \
    (vertex).x = (float)(px); \
    (vertex).y = (float)(py); \
    (vertex).z = (float)depth; \
    (vertex).w = 1.0f; \
} while (0)

void func_094020(const struct QuadView *view, const float *point,
                 unsigned int texture, unsigned int rgba, int depth_bias,
                 float half_width, float half_height, float cosine, float sine,
                 float u0, float u1, float v0, float v1)
{
    float x = point[0];
    float y = point[1];
    float z = point[2];
    float clip_x = PROJECT_COMPONENT(0);
    float clip_y = PROJECT_COMPONENT(1);
    float clip_z = PROJECT_COMPONENT(2);
    float clip_w = PROJECT_COMPONENT(3);
    float min_w = half_height < half_width ? half_width : half_height;
    float reciprocal, extent_x, extent_y;
    float pos_x, pos_y, x_a, x_b, y_a, y_b;
    int x0, y0, x1, y1, x2, y2, x3, y3;
    unsigned int buffer, format, mask, aligned;
    int capacity, words, depth;
    int *cursor;
    struct QuadVertex *packet;
    unsigned int width, height, left, right, top, bottom;

    if (clip_w < min_w) {
        return;
    }

    reciprocal = 1.0f / clip_w;
    extent_x = clip_x * reciprocal;
    extent_y = clip_y * reciprocal;
    x_a = cosine * (view->scale_x * (half_width * reciprocal));
    x_b = sine * (view->scale_x * (half_height * reciprocal));
    y_a = sine * (view->scale_y * (half_width * reciprocal));
    y_b = cosine * (view->scale_y * (half_height * reciprocal));
    pos_x = view->center_x + extent_x;
    pos_y = view->center_y + extent_y;
    x0 = (int)((pos_x - x_a) - x_b);
    y0 = (int)((pos_y - y_a) + y_b);
    x1 = (int)((pos_x - x_a) + x_b);
    y1 = (int)((pos_y - y_a) - y_b);
    x2 = (int)((pos_x + x_a) - x_b);
    y2 = (int)((pos_y + y_a) + y_b);
    x3 = (int)((pos_x + x_a) + x_b);
    y3 = (int)((pos_y + y_a) - y_b);
    if (view->limit_x < (__builtin_fabsf(extent_x) - __builtin_fabsf(x_a)) - __builtin_fabsf(x_b) ||
        view->limit_y < (__builtin_fabsf(extent_y) - __builtin_fabsf(y_a)) - __builtin_fabsf(y_b)) {
        return;
    }
    depth = (int)(view->depth_offset + clip_z * reciprocal);

    buffer = view->buffer_index;
    format = (texture >> 2) & 15;
    mask = D_001FF820[format] - 1u;
    cursor = D_00289388[buffer];
    aligned = ((unsigned int)cursor + mask) & ~mask;
    words = D_001FF7F8[format];
    capacity = D_00289390[buffer] - (int)(aligned - (unsigned int)cursor);
    if (capacity < words * 4) {
        return;
    }

    D_002893B8[buffer] = -1;
    D_00289390[buffer] = capacity - words * 4;
    D_00289388[buffer] = (int *)aligned + words;
    D_002893A8[buffer] = 0;
    D_002893B0[buffer] = 0;
    if (func_091680((int)aligned, 4, (int)texture, 0, 0, 0, buffer) == 0 || aligned == 0) {
        return;
    }
    packet = (struct QuadVertex *)aligned;
    depth = (int)((unsigned int)depth + (unsigned int)depth_bias);
    if (depth > 0xffffff) {
        depth = 0xffffff;
    }
    if (depth < 0) {
        depth = 0;
    }
    func_092060(&width, &height, (texture >> 16) & 0x7ffu);
    left = func_1DA1C0(u0 * (float)(int)width);
    right = func_1DA1C0(u1 * (float)(int)width);
    top = func_1DA1C0(v0 * (float)(int)height);
    bottom = func_1DA1C0(v1 * (float)(int)height);
    SET_VERTEX(packet[0], left, top, x0, y0);
    SET_VERTEX(packet[1], left, bottom, x1, y1);
    SET_VERTEX(packet[2], right, top, x2, y2);
    SET_VERTEX(packet[3], right, bottom, x3, y3);
}


/*
 * USA LEVEL_06 body [0x094020, 0x094C38). Pinned GCC -O2 -G0 and
 * gnu-ee-trial assembler link 2964 of 3096 bytes with 747 differing
 * words from +0x00. The frame extent differs before the first calculation.
 * Revisit the live ranges of the view fields and projected corners before
 * revisiting the four repeated vertex stores. Independently bind the
 * packet tables and helpers for the other placements.
 */
