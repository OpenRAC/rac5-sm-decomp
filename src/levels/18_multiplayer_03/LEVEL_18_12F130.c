/* RAC5 role
 * Symbol: func_12F130
 * Name: DrawBeam
 * Kind: descriptive
 * Subsystem: effects / weapons
 * Confidence: medium
 * Behavior: Draws the beam behind an object into the vertex buffer of one
 *   view when 20 vertices are free: a wide strip of three quads that fades to
 *   a second color at its far end, then a narrower core over it. Both strips
 *   turn around the beam direction to face the camera, scroll their texture
 *   and take widths and colors from the preset of the beam.
 * Evidence: D_001D29D0 is the table of 0x48-byte presets that the accepted
 *   LEVEL_16:0x12FEB0 and LEVEL_16:0x1325D8 read with the same index. The
 *   cross product of the camera and object directions gives the strip sides,
 *   the length field of the state gives the far point, and func_088E38 submits
 *   14 and 6 vertices with the two states D_001BE9F4 and D_001BE9F8.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x12F130; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x12F130 */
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
    Vec4 right;
    Vec4 up;
    Vec4 front;
    Vec4 position;
} Matrix;

typedef struct {
    char pad_00[0x1C];
    int preset;
    char pad_20[0x7C];
    float length;
    float scroll;
} Beam;

typedef struct {
    Matrix transform;
    char pad_40[0x18];
    Beam *beam;
} Object;

typedef struct {
    char pad_00[0x0C];
    unsigned int near_color;
    unsigned int far_color;
    unsigned int core_near_color;
    unsigned int core_far_color;
    float half_width;
    float core_half_width;
    char pad_24[0x24];
} Preset;

typedef struct {
    float u;
    float v;
    float q;
    float pad_0C;
    float red;
    float green;
    float blue;
    float alpha;
    float x;
    float y;
    float z;
    float w;
} Vertex;

/* One bit for each view that is being drawn. */
typedef struct {
    unsigned int views;
} ViewMask;

extern ViewMask D_001A58C4;
extern int D_001BE9F4;
extern int D_001BE9F8;
extern int D_001C6C28[];
extern const Preset D_001D29D0[];
extern int D_002544D0[2];
extern int D_002544D8[2];
extern int D_002544F0[2];
extern int D_002544F8[2];
extern int D_00254500[2];

extern int func_088E38(int data, unsigned int count, int key, int blend, int texture, const void *material, unsigned int channel);
extern float sqrtf(float x);
void func_12F130(const Object *object, const Matrix *camera, int view);

#define SET_VERTEX(vertex, s, t, color, point) \
    do { \
        Vertex *target = (vertex); \
        target->u = (s); \
        target->v = (t); \
        target->q = 1.0f; \
        target->red = ((color) & 0xFF) * 0.5f; \
        target->green = (((color) & 0xFF00) >> 8) * 0.5f; \
        target->blue = (((color) & 0xFF0000) >> 16) * 0.5f; \
        target->alpha = (((color) & 0xFF000000) >> 24) * 0.5f; \
        target->x = (point).x; \
        target->y = (point).y; \
        target->z = (point).z; \
        target->w = 1.0f; \
    } while (0)

static __inline__ float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Lerp(Vec3 *out, const Vec3 *a, const Vec3 *b, float t)
{
    out->x = (b->x - a->x) * t + a->x;
    out->y = (b->y - a->y) * t + a->y;
    out->z = (b->z - a->z) * t + a->z;
}

static __inline__ void SetLength(Vec3 *out, const Vec3 *in, float length)
{
    float k = length / sqrtf(LengthSquared(in));

    out->x = k * in->x;
    out->y = k * in->y;
    out->z = k * in->z;
}

static __inline__ void TrySetLength(Vec3 *out, const Vec3 *in, float length)
{
    float squared = LengthSquared(in);
    float k;

    if (squared < 2.3841858e-7f)
        return;

    k = length / sqrtf(squared);

    out->x = k * in->x;
    out->y = k * in->y;
    out->z = k * in->z;
}

static __inline__ void ResetView(unsigned int i)
{
    D_002544F0[i] = 0;
    D_002544F8[i] = 0;
    D_00254500[i] = -1;
}

static __inline__ Vertex *GetVertices(int view)
{
    return (Vertex *)D_002544D0[view];
}

static __inline__ unsigned int IsViewActive(unsigned int i)
{
    return D_001A58C4.views & (1 << i);
}

static __inline__ int VertexBytes(int count, int key)
{
    return count * D_001C6C28[(key & 0x3C) >> 2];
}

static __inline__ void Advance(int bytes, unsigned int i)
{
    D_002544D0[i] += bytes;
    D_002544D8[i] -= bytes;
}

static __inline__ void DrawVertices(int count, int key)
{
    unsigned int i;

    for (i = 0; i < 2; i++) {
        if (IsViewActive(i)) {
            int data = D_002544D0[i];

            ResetView(i);
            Advance(VertexBytes(count, key), i);
            func_088E38(data, count, key, 0, 0, 0, i);
        }
    }
}

void func_12F130(const Object *object, const Matrix *camera, int view)
{
    Beam *beam = object->beam;
    float scroll;
    Vertex *vertices;
    Vertex *out;
    unsigned int near_color;
    unsigned int far_color;
    float u0;
    float u1;
    Vec3 side;
    Vec3 half;
    Vec3 near0;
    Vec3 near1;
    Vec3 middle0;
    Vec3 middle1;
    Vec3 middle2;
    Vec3 middle3;
    Vec3 far0;
    Vec3 far1;
    Vec3 end;

    if (D_002544D8[view] < 20 * (int)sizeof(Vertex))
        return;

    D_001A58C4.views = 1 << view;
    scroll = beam->scroll;
    vertices = GetVertices(view);
    out = vertices;

    /* the strip turns around the beam to face the camera */
    Cross(&side, (const Vec3 *)&camera->front, (const Vec3 *)&object->transform.front);
    if (LengthSquared(&side) < 2.3841858e-7f)
        Copy(&side, (const Vec3 *)&object->transform.up);
    SetLength(&half, &side, D_001D29D0[beam->preset].half_width);
    Add(&near0, (const Vec3 *)&object->transform.position, &half);
    Subtract(&near1, (const Vec3 *)&object->transform.position, &half);
    SetLength(&end, (const Vec3 *)&object->transform.front, -(beam->length + 1.0f));
    Add(&end, &end, (const Vec3 *)&object->transform.position);
    Add(&far0, &end, &half);
    Subtract(&far1, &end, &half);
    Lerp(&middle0, &near0, &far0, 0.3f);
    Lerp(&middle1, &near1, &far1, 0.3f);
    Lerp(&middle2, &near0, &far0, 0.7f);
    Lerp(&middle3, &near1, &far1, 0.7f);

    near_color = D_001D29D0[beam->preset].near_color;
    far_color = D_001D29D0[beam->preset].far_color;
    u0 = scroll + 0.0f;
    u1 = scroll + 1.0f;

    /* three quads, the last one fades to the far color; the first and the last vertex are repeated */
    SET_VERTEX(&out[0], u0, 0.0f, near_color, near0);
    SET_VERTEX(&out[1], u0, 0.0f, near_color, near0);
    SET_VERTEX(&out[2], u0, 1.0f, near_color, near1);
    SET_VERTEX(&out[3], u1, 0.0f, near_color, middle0);
    SET_VERTEX(&out[4], u1, 1.0f, near_color, middle1);
    SET_VERTEX(&out[5], u0, 0.0f, near_color, middle0);
    SET_VERTEX(&out[6], u0, 1.0f, near_color, middle1);
    SET_VERTEX(&out[7], u1, 0.0f, near_color, middle2);
    SET_VERTEX(&out[8], u1, 1.0f, near_color, middle3);
    SET_VERTEX(&out[9], u0, 0.0f, near_color, middle2);
    SET_VERTEX(&out[10], u0, 1.0f, near_color, middle3);
    SET_VERTEX(&out[11], u1, 0.0f, far_color, far0);
    SET_VERTEX(&out[12], u1, 1.0f, far_color, far1);
    SET_VERTEX(&out[13], u1, 1.0f, far_color, far1);
    out += 14;

    DrawVertices(14, D_001BE9F4);

    /* the core: one narrower quad between the same points */
    TrySetLength(&half, &side, D_001D29D0[beam->preset].core_half_width);
    Add(&near0, (const Vec3 *)&object->transform.position, &half);
    Subtract(&near1, (const Vec3 *)&object->transform.position, &half);
    TrySetLength(&end, (const Vec3 *)&object->transform.front, -beam->length);
    Add(&end, &end, (const Vec3 *)&object->transform.position);
    Add(&middle0, &end, &half);
    Subtract(&middle1, &end, &half);

    near_color = D_001D29D0[beam->preset].core_near_color;
    far_color = D_001D29D0[beam->preset].core_far_color;
    SET_VERTEX(&out[0], u0, 0.0f, near_color, near0);
    SET_VERTEX(&out[1], u0, 0.0f, near_color, near0);
    SET_VERTEX(&out[2], u0, 1.0f, near_color, near1);
    SET_VERTEX(&out[3], u1, 0.0f, far_color, middle0);
    SET_VERTEX(&out[4], u1, 1.0f, far_color, middle1);
    SET_VERTEX(&out[5], u1, 1.0f, far_color, middle1);
    DrawVertices(6, D_001BE9F8);
}
