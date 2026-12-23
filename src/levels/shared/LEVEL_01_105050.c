/* RAC5 role
 * Symbol: func_105050
 * Name: WriteTrailQuads
 * Kind: descriptive
 * Subsystem: Graphics / Particle geometry
 * Confidence: high
 * Behavior: Writes six strip vertices for every pose after the first one of
 *   a trail and returns the next free vertex. Each quad is rotated by the
 *   pose, scaled by the frame size and centred on a point that moves by a
 *   fixed step; the first and last vertex of a quad repeat a corner with a
 *   zero color to join the strips.
 * Evidence: The four corners come from the right and up vectors and the sine
 *   and cosine of the pose; which pose field is the sine is inferred from the
 *   rotation. Packed 16-bit texture coordinates are scaled by 1/32768 and the
 *   color bytes by one half. A caller in level 15 passes a buffer, a pose list
 *   and a count.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x105050, LEVEL_02.REL + 0x10B200,
 *   LEVEL_03.REL + 0x1038E8 and 11 more placements of this source; 14 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x105050 */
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

static __inline__ void SetTexture(Vertex *v, unsigned int uv)
{
    v->s = (float)(uv & 0xFFFF) * 3.0517578125e-05f;
    v->t = (float)((uv >> 16) & 0xFFFF) * 3.0517578125e-05f;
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

static __inline__ void SetVertex(Vertex *v, unsigned int uv, unsigned int color, float x, float y, float z)
{
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 194 of 619 words differ */
        SetTexture(v, uv);
        SetColor(v, color);
        SetPosition(v, x, y, z);
    } while (0);
}

static __inline__ void SetClearVertex(Vertex *v, unsigned int uv, float x, float y, float z)
{
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 40 of 619 words differ */
        SetTexture(v, uv);
        ClearColor(v);
        SetPosition(v, x, y, z);
    } while (0);
}

Vertex *func_105050(Vertex *out, Pose *pose, Header *header, int count, Vec3 *up, Vec3 *right, Vec3 *direction,
                    Vec3 *origin, float scale)
{
    Pose *p;
    Pose *end;
    Frame *frame;
    float size;
    float step;
    float ux, uy, uz;
    float rx, ry, rz;
    float cx, cy, cz;
    float dx, dy, dz;

    size = scale * (header->size_00 + pose->c);
    step = size * header->stretch_04;
    ux = up->x;
    uy = up->y;
    uz = up->z;
    rx = right->x;
    ry = right->y;
    rz = right->z;
    dx = step * direction->x;
    dy = step * direction->y;
    dz = step * direction->z;
    cx = origin->x;
    cy = origin->y;
    cz = origin->z;
    p = pose + 1;
    end = p + count;
    frame = (Frame *)(header + 1);
    do {
        float r = size * (frame->size_18 + p->size);
        float c = r * p->c;
        float s = r * p->s;
        float ox = s * rx + c * ux;
        float oy = s * ry + c * uy;
        float oz = s * rz + c * uz;
        float px = c * rx - s * ux;
        float py = c * ry - s * uy;
        float pz = c * rz - s * uz;
        float bx = cx - ox;
        float by = cy - oy;
        float bz = cz - oz;
        float ax = cx + ox;
        float ay = cy + oy;
        float az = cz + oz;
        float x0 = bx - px;
        float y0 = by - py;
        float z0 = bz - pz;
        float x1 = bx + px;
        float y1 = by + py;
        float z1 = bz + pz;
        float x2 = ax - px;
        float y2 = ay - py;
        float z2 = az - pz;
        float x3 = ax + px;
        float y3 = ay + py;
        float z3 = az + pz;
        unsigned int color = frame->color_2C;
        unsigned int uv0 = frame->uv_1C[0];
        unsigned int uv1 = frame->uv_1C[1];
        unsigned int uv2 = frame->uv_1C[2];
        unsigned int uv3 = frame->uv_1C[3];

        /* The strip starts with a transparent vertex. */
        SetClearVertex(out, uv0, x0, y0, z0);

        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 38 of 619 words differ */
            SetVertex(out + 1, uv0, color, x0, y0, z0);
        } while (0);
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 76 of 619 words differ */
            SetVertex(out + 2, uv1, color, x1, y1, z1);
        } while (0);
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 35 of 619 words differ */
            SetVertex(out + 3, uv2, color, x2, y2, z2);
        } while (0);
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 56 of 619 words differ */
            SetVertex(out + 4, uv3, color, x3, y3, z3);
        } while (0);
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 40 of 619 words differ */
            SetClearVertex(out + 5, uv3, x3, y3, z3);
        } while (0);
        out += 6;
        cx += dx;
        cy += dy;
        cz += dz;
        p++;
        frame++;
    } while (p != end);
    return out;
}
