/* RAC5 role
 * Symbol: func_105C18
 * Name: WriteTrailScreenQuads
 * Kind: descriptive
 * Subsystem: Graphics / Particle geometry
 * Confidence: high
 * Behavior: Writes six screen-space strip vertices for every visible pose
 *   after the first one of a trail and returns the next free vertex. The
 *   centre of each quad is projected with the matrix of the render context,
 *   the quad is rotated by the pose and scaled by the frame size, and quads in
 *   front of the near distance or outside the screen limits are skipped. The
 *   depth gets a bias and is limited to 24 bits, and the centre moves by a
 *   fixed step for each pose.
 * Evidence: The caller LEVEL_01:0x0EAB50 passes a vertex buffer, a pose
 *   list, a table with a size header and frames, and the render context from
 *   LEVEL_01:0x099328. The first and last vertex of a quad repeat a corner
 *   with a zero color, as in the sibling at 0x105050. Which pose field is the
 *   sine is inferred from the rotation.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x105C18, LEVEL_02.REL + 0x10BDC8,
 *   LEVEL_03.REL + 0x1044B0 and 11 more placements of this source; 14 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x105C18 */
typedef struct {
    float s;
    float t;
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

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 x;
    Vec4 y;
    Vec4 z;
    Vec4 t;
} Matrix;

typedef struct {
    float c;
    float s;
    float size;
    float pad_0C;
} Pose;

typedef struct {
    float size_00;
    float stretch_04;
    char pad_08[0x10];
} Header;

typedef struct {
    char pad_00[0x18];
    float size_18;
    unsigned int uv_1C[4];
    unsigned int color_2C;
    char pad_30[0x10];
} Frame;

typedef struct {
    Matrix projection;
    Matrix camera;
    char pad_80[0x40];
    float center_x;
    float center_y;
    float center_z;
    float limit_x;
    float limit_y;
    float scale_x;
    float scale_y;
} RenderContext;

extern float fabsf(float x);

static __inline__ void SetTexture(Vertex *v, unsigned int uv)
{
    v->s = (float)(uv & 0xFFFF);
    v->t = (float)((uv >> 16) & 0xFFFF);
    v->q = 1.0f;
}

static __inline__ void SetColor(Vertex *v, unsigned int color)
{
    v->r = (float)(color & 0xFF) * 0.5f;
    v->g = (float)((color & 0xFF00) >> 8) * 0.5f;
    v->b = (float)((color & 0xFF0000) >> 16) * 0.5f;
    v->a = (float)((color & 0xFF000000) >> 24) * 0.5f;
}

static __inline__ void ClearColor(Vertex *v)
{
    v->r = 0.0f;
    v->g = 0.0f;
    v->b = 0.0f;
    v->a = 0.0f;
}

static __inline__ void SetPosition(Vertex *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = 1.0f;
}

static __inline__ void SetVertex(Vertex *v, unsigned int uv, unsigned int color, int x, int y, int z)
{
    SetTexture(v, uv);
    SetColor(v, color);
    SetPosition(v, x, y, z);
}

static __inline__ void SetClearVertex(Vertex *v, unsigned int uv, int x, int y, int z)
{
    SetTexture(v, uv);
    ClearColor(v);
    SetPosition(v, x, y, z);
}

static __inline__ int Min(int a, int b)
{
    return a < b ? a : b;
}

static __inline__ int Max(int a, int b)
{
    return a > b ? a : b;
}

Vertex *func_105C18(Vertex *out, Pose *pose, Header *header, int count, Vec3 *origin,
                    float scale, float width, float height, int bias, RenderContext *context)
{
    Pose *p;
    Pose *end;
    Frame *frame;
    Matrix *camera;
    float size;
    float step;
    float dx, dy, dz;
    float cx, cy, cz;
    float center_x, center_y, center_z;
    float limit_x, limit_y;
    float scale_x, scale_y;
    float xx, xy, xz, xw;
    float yx, yy, yz, yw;
    float zx, zy, zz, zw;
    float tx, ty, tz, tw;

    size = scale * (header->size_00 + pose->c);
    step = -size * header->stretch_04;
    camera = &context->camera;
    dx = step * camera->z.x;
    dy = step * camera->z.y;
    dz = step * camera->z.z;
    center_x = context->center_x;
    center_y = context->center_y;
    center_z = context->center_z;
    limit_x = context->limit_x;
    limit_y = context->limit_y;
    scale_x = context->scale_x;
    scale_y = context->scale_y;
    xx = context->projection.x.x;
    xy = context->projection.x.y;
    xz = context->projection.x.z;
    xw = context->projection.x.w;
    yx = context->projection.y.x;
    yy = context->projection.y.y;
    yz = context->projection.y.z;
    yw = context->projection.y.w;
    zx = context->projection.z.x;
    zy = context->projection.z.y;
    zz = context->projection.z.z;
    zw = context->projection.z.w;
    tx = context->projection.t.x;
    ty = context->projection.t.y;
    tz = context->projection.t.z;
    tw = context->projection.t.w;
    cx = origin->x;
    cy = origin->y;
    cz = origin->z;
    p = pose + 1;
    end = p + count;
    frame = (Frame *)(header + 1);
    do {
        float r = size * (frame->size_18 + p->size);
        float cw = p->c * width;
        float sh = p->s * height;
        float sw = p->s * width;
        float ch = p->c * height;
        float x, y, z, w;
        float k, radius, px, py, pz, rx, ry, ax, ay, bx, by, sx, sy, sz;
        float reach_x, reach_y;
        int x0, y0, x1, y1, x2, y2, x3, y3, raw, depth;
        unsigned int uv0, uv1, uv2, uv3, color;

        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes longer */
            x = cx * xx + cy * yx + cz * zx + tx;
            y = cx * xy + cy * yy + cz * zy + ty;
            z = cx * xz + cy * yz + cz * zz + tz;
            w = cx * xw + cy * yw + cz * zw + tw;
            if (w < r)
                goto next;
            k = 1.0f / w;
            radius = r * k;
            px = x * k;
            py = y * k;
            pz = z * k;
            rx = scale_x * radius;
            ry = scale_y * radius;
            sx = center_x + px;
            sy = center_y + py;
            sz = center_z + pz;
            ax = cw * rx;
            ay = sh * ry;
            bx = sw * rx;
            by = ch * ry;
            y0 = sy - ay + by;
            x0 = sx - ax - bx;
            x1 = sx - ax + bx;
            y1 = sy - ay - by;
            reach_x = fabsf(px) - fabsf(ax) - fabsf(bx);
            reach_y = fabsf(py) - fabsf(ay) - fabsf(by);
            x2 = sx + ax - bx;
            y2 = sy + ay + by;
            x3 = sx + ax + bx;
            y3 = sy + ay - by;
            raw = sz;
            if (reach_x > limit_x)
                goto next;
            if (reach_y > limit_y)
                goto next;
        } while (0);
        uv0 = frame->uv_1C[0];
        uv1 = frame->uv_1C[1];
        uv2 = frame->uv_1C[2];
        uv3 = frame->uv_1C[3];
        color = frame->color_2C;
        depth = Min(raw + bias, 0xFFFFFF);
        if (depth < 0)
            depth = 0;
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 211 of 774 words differ */
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 30 of 774 words differ */
                SetClearVertex(out, uv0, x0, y0, depth);
            } while (0);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 86 of 774 words differ */
                SetVertex(out + 1, uv0, color, x0, y0, depth);
            } while (0);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 41 of 774 words differ */
                SetVertex(out + 2, uv1, color, x1, y1, depth);
            } while (0);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 68 of 774 words differ */
                SetVertex(out + 3, uv2, color, x2, y2, depth);
            } while (0);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 69 of 774 words differ */
                SetVertex(out + 4, uv3, color, x3, y3, depth);
            } while (0);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 65 of 774 words differ */
                SetClearVertex(out + 5, uv3, x3, y3, depth);
            } while (0);
        } while (0);
        out += 6;
    next:
        cx += dx;
        cy += dy;
        cz += dz;
        p++;
        frame++;
    } while (p != end);
    return out;
}
