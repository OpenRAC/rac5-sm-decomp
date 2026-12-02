/* USA LEVEL_01.REL:0x09A7C0. Projects a point and queues a screen-space
 * textured rectangle in the current draw-list buffer.
 */
struct DrawContext {
    float transform[4][4];
    char pad40[0x80];
    float origin_x;
    float origin_y;
    float origin_z;
    float clip_x;
    float clip_y;
    float scale_x;
    float scale_y;
    char padDC[4];
    unsigned int buffer_index;
};

struct DrawVertex {
    float s, t, q;
    unsigned int unused_0C;
    float r, g, b, a;
    float x, y, z, w;
};

extern int D_002109A0[];
extern int D_00210978[];
extern int D_0029C608[];
extern int D_0029C610[];
extern int D_0029C628[];
extern int D_0029C630[];
extern int D_0029C638[];

extern int func_098970(int address, int count, int flags, int mode,
                       int layer, int extra, unsigned int buffer_index);
extern void func_099350(int *width, int *height, int texture);

static __inline__ void set_color(struct DrawVertex *vertex, unsigned int color)
{
    vertex->r = (float)(color & 0xFFu) * 0.5f;
    vertex->g = (float)((color & 0xFF00u) >> 8) * 0.5f;
    vertex->b = (float)((color & 0xFF0000u) >> 16) * 0.5f;
    vertex->a = (float)(color >> 24) * 0.5f;
}

void func_09A7C0(int render_context, float *point, int draw_flags,
                 float half_width, float half_height, unsigned int color,
                 int depth_bias)
{
    struct DrawContext *context = (struct DrawContext *)render_context;
    float (*m)[4] = context->transform;
    float px = point[0], py = point[1], pz = point[2];
    float x = px * m[0][0] + py * m[1][0] + pz * m[2][0] + m[3][0];
    float y = px * m[0][1] + py * m[1][1] + pz * m[2][1] + m[3][1];
    float z = px * m[0][2] + py * m[1][2] + pz * m[2][2] + m[3][2];
    float clip_w = px * m[0][3] + py * m[1][3] + pz * m[2][3] + m[3][3];
    float origin_x = context->origin_x;
    float origin_y = context->origin_y;
    float origin_z = context->origin_z;
    float clip_x = context->clip_x;
    float clip_y = context->clip_y;
    float scale_x = context->scale_x;
    float scale_y = context->scale_y;
    float max_half = half_height < half_width ? half_width : half_height;
    float inv_w, hx, hy;
    int left, top, right, bottom, depth;
    int flags, layout, cursor, aligned, bytes, remaining;
    unsigned int index, texture_size;
    int tex_width, tex_height;
    struct DrawVertex *vertex;

    if (clip_w < max_half)
        return;

    inv_w = 1.0f / clip_w;
    x *= inv_w;
    y *= inv_w;
    z *= inv_w;
    hx = scale_x * (half_width * inv_w);
    hy = scale_y * (half_height * inv_w);

    left = (int)(origin_x + x - hx);
    top = (int)(origin_y + y - hy);
    right = (int)(origin_x + x + hx);
    bottom = (int)(origin_y + y + hy);
    depth = (int)(origin_z + z);
    if (clip_x < __builtin_fabsf(x) - hx ||
        clip_y < __builtin_fabsf(y) - hy)
        return;

    index = context->buffer_index;
    flags = ((draw_flags & ~0x3C) | 4) & ~3;
    layout = (flags & 4) >> 2;
    cursor = D_0029C608[index];
    aligned = (cursor + D_002109A0[layout] - 1) & -D_002109A0[layout];
    bytes = 2 * D_00210978[layout];
    remaining = D_0029C610[index] - (aligned - cursor);
    if (remaining >= bytes) {
        D_0029C638[index] = -1;
        D_0029C610[index] = remaining - bytes;
        D_0029C608[index] = aligned + bytes;
        D_0029C628[index] = 0;
        D_0029C630[index] = 0;
        if (!func_098970(aligned, 2, flags, 0, 0, 0, index))
            aligned = 0;
    } else {
        aligned = 0;
    }
    if (aligned == 0)
        return;

    depth = (int)((unsigned int)depth + (unsigned int)depth_bias);
    if (depth > 0xFFFFFF)
        depth = 0xFFFFFF;
    if (depth < 0)
        depth = 0;
    func_099350(&tex_width, &tex_height, (flags >> 16) & 0x7FF);
    texture_size = (unsigned int)tex_width | ((unsigned int)tex_height << 16);
    vertex = (struct DrawVertex *)aligned;
    vertex[0].s = 0.0f;
    vertex[0].w = 1.0f;
    vertex[0].t = 0.0f;
    vertex[0].x = (float)left;
    vertex[0].y = (float)top;
    vertex[0].z = (float)depth;
    set_color(&vertex[0], color);

    vertex[1].s = (float)(texture_size & 0xFFFFu);
    vertex[1].t = (float)(texture_size >> 16);
    vertex[1].q = 1.0f;
    set_color(&vertex[1], color);
    vertex[1].w = 1.0f;
    vertex[1].x = (float)right;
    vertex[1].y = (float)bottom;
    vertex[1].z = (float)depth;
}
