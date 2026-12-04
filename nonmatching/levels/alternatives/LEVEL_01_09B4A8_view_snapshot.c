/* Alternative for LEVEL_01:0x09B4A8 with scalar viewport and matrix snapshots.
 * The pinned route links 2748 of 2828 expected bytes at the representative.
 * There are 688 different words, starting at byte 0 in the frame size.
 * Keep this form for comparison when the projection's original lifetimes
 * can be recovered from another measured caller or related source.
 */
struct QuadView {
    float transform[4][4];
    char pad_40[0x80];
    float center_x;
    float center_y;
    float center_z;
    float clip_x;
    float clip_y;
    float scale_x;
    float scale_y;
    char pad_DC[4];
    unsigned int channel;
};

struct QuadPoint {
    float x, y, z;
};

struct QuadVertex {
    float u, v, q;
    char pad_0C[4];
    float red, green, blue, alpha;
    float x, y, z, w;
};

extern int D_00210978[];
extern int D_002109A0[];
extern int D_0029C608[];
extern int D_0029C610[];
extern int D_0029C628[];
extern int D_0029C630[];
extern int D_0029C638[];

extern int func_098970(int address, int count, int material, int primitive,
                       int flags, const void *attributes, unsigned int channel);
extern void func_099350(int *width, int *height, int texture);

static __inline__ void write_vertex(struct QuadVertex *vertex,
                                    unsigned int uv, unsigned int color,
                                    int x, int y, int z)
{
    vertex->u = (float)(uv & 0xFFFFu);
    vertex->v = (float)((uv >> 16) & 0xFFFFu);
    vertex->q = 1.0f;
    vertex->red = (float)(color & 0xFFu) * 0.5f;
    vertex->green = (float)((color & 0xFF00u) >> 8) * 0.5f;
    vertex->blue = (float)((color & 0xFF0000u) >> 16) * 0.5f;
    vertex->alpha = (float)((color & 0xFF000000u) >> 24) * 0.5f;
    vertex->x = (float)x;
    vertex->y = (float)y;
    vertex->z = (float)z;
    vertex->w = 1.0f;
}

void func_09B4A8(const struct QuadView *view, const struct QuadPoint *point,
                 int material, unsigned int color, int depth_bias,
                 float width, float height, float axis_x, float axis_y)
{
    float scale_x = view->scale_x;
    float center_offset_x = view->center_x;
    float center_offset_y = view->center_y;
    float center_offset_z = view->center_z;
    float clip_x = view->clip_x;
    float clip_y = view->clip_y;
    float scale_y = view->scale_y;
    float px = point->x;
    float py = point->y;
    float pz = point->z;
    float m00 = view->transform[0][0], m01 = view->transform[0][1];
    float m02 = view->transform[0][2], m03 = view->transform[0][3];
    float m10 = view->transform[1][0], m11 = view->transform[1][1];
    float m12 = view->transform[1][2], m13 = view->transform[1][3];
    float m20 = view->transform[2][0], m21 = view->transform[2][1];
    float m22 = view->transform[2][2], m23 = view->transform[2][3];
    float m30 = view->transform[3][0], m31 = view->transform[3][1];
    float m32 = view->transform[3][2], m33 = view->transform[3][3];
    float x = px * m00 + py * m10 + pz * m20 + m30;
    float y = px * m01 + py * m11 + pz * m21 + m31;
    float z = px * m02 + py * m12 + pz * m22 + m32;
    float w = px * m03 + py * m13 + pz * m23 + m33;
    float minimum_w = height < width ? width : height;
    float inverse_w;
    float projected_x, projected_y;
    float width_x, width_y, height_x, height_y;
    float center_x, center_y;
    int x0, y0, x1, y1, x2, y2, x3, y3, depth;
    unsigned int channel, cursor, aligned, mask, uv_width, uv_height;
    int available, bytes, texture_width, texture_height;
    unsigned int format;
    struct QuadVertex *vertices;

    if (w < minimum_w) {
        return;
    }

    inverse_w = 1.0f / w;
    projected_x = x * inverse_w;
    projected_y = y * inverse_w;
    width_x = axis_x * (scale_x * (width * inverse_w));
    width_y = axis_y * (scale_y * (width * inverse_w));
    height_x = axis_y * (scale_x * (height * inverse_w));
    height_y = axis_x * (scale_y * (height * inverse_w));
    center_x = center_offset_x + projected_x;
    center_y = center_offset_y + projected_y;

    if (clip_x < __builtin_fabsf(projected_x) - __builtin_fabsf(width_x)
                                                  - __builtin_fabsf(height_x)
        || clip_y < __builtin_fabsf(projected_y) - __builtin_fabsf(width_y)
                                                     - __builtin_fabsf(height_y)) {
        return;
    }

    x0 = (int)((center_x - width_x) - height_x);
    y0 = (int)((center_y - width_y) + height_y);
    x1 = (int)((center_x - width_x) + height_x);
    y1 = (int)((center_y - width_y) - height_y);
    x2 = (int)((center_x + width_x) - height_x);
    y2 = (int)((center_y + width_y) + height_y);
    x3 = (int)((center_x + width_x) + height_x);
    y3 = (int)((center_y + width_y) - height_y);
    depth = (int)(center_offset_z + z * inverse_w);

    channel = view->channel;
    format = ((unsigned int)material >> 2) & 15u;
    mask = (unsigned int)D_002109A0[format] - 1u;
    cursor = D_0029C608[channel];
    aligned = (cursor + mask) & ~mask;
    available = (int)((unsigned int)D_0029C610[channel] - (aligned - cursor));
    bytes = D_00210978[format] * 4;
    if (available < bytes) {
        return;
    }

    D_0029C638[channel] = -1;
    D_0029C610[channel] = available - bytes;
    D_0029C608[channel] = (int)(aligned + (unsigned int)bytes);
    D_0029C628[channel] = 0;
    D_0029C630[channel] = 0;
    if (!func_098970((int)aligned, 4, material, 0, 0, 0, channel) || aligned == 0) {
        return;
    }

    depth = (int)((unsigned int)depth + (unsigned int)depth_bias);
    if (depth > 0xFFFFFF) {
        depth = 0xFFFFFF;
    }
    if (depth < 0) {
        depth = 0;
    }
    func_099350(&texture_width, &texture_height, ((unsigned int)material >> 16) & 0x7FFu);

    vertices = (struct QuadVertex *)aligned;
    uv_width = (unsigned int)texture_width;
    uv_height = (unsigned int)texture_height << 16;
    write_vertex(&vertices[0], 0, color, x0, y0, depth);
    write_vertex(&vertices[1], uv_height, color, x1, y1, depth);
    write_vertex(&vertices[2], uv_width, color, x2, y2, depth);
    write_vertex(&vertices[3], uv_width | uv_height, color, x3, y3, depth);
}
