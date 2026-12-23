/* RAC5 role
 * Symbol: func_171B90
 * Name: DrawBeamTrail
 * Kind: descriptive
 * Subsystem: Effects / Beams
 * Confidence: high
 * Behavior: Draws a beam behind an object. It returns when the vertex buffer
 *   of the current view has no room for twelve vertices. The width direction
 *   is the cross product of the view direction and the front of the object, or
 *   the up vector of the object when both are parallel. A first quad of six
 *   strip vertices, 0.7 wide to each side and 3 long, goes from an opaque
 *   light red at the object to the same color with no alpha; a second white
 *   quad is 0.2 wide and 2.5 long. The texture coordinate along the first axis
 *   comes from a scroll value that is moved back a fixed step and kept between
 *   0 and 1. Each quad is submitted for every active view.
 * Evidence: D_002542D0 and D_002542D8 are the vertex pointer and the room of
 *   each view, used the same way in the accepted LEVEL_16_088558, and
 *   func_0899A0 submits a vertex range. D_001BF4E8 and D_001BF4EC are the
 *   material keys of the two quads. The object that owns the beam is not
 *   known.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x171B90; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x171B90 */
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
    char pad_00[0x38];
    float scroll;
} Beam;

typedef struct {
    Matrix transform;
    char pad_40[0x18];
    Beam *beam;
} Object;

typedef struct {
    char pad_00[0x60];
    Vec4 front;
} RenderContext;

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

extern "C" {
extern int D_0019C020;
extern unsigned int D_001A55C4;
extern int D_001BF4E8;
extern int D_001BF4EC;
extern int D_001C68A8[];
extern int D_002542D0[2];
extern int D_002542D8[2];
extern int D_002542F0[2];
extern int D_002542F8[2];
extern int D_00254300[2];

extern RenderContext *func_08A358(int view, int mode);
extern int func_0899A0(int data, unsigned int count, int key, int blend, int texture, const void *material, unsigned int channel);
extern float sqrtf(float x);
void func_171B90(const Object *object);
}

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

static inline float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void SetLength(Vec3 *out, const Vec3 *in, float length)
{
    float k = length / sqrtf(LengthSquared(in));

    out->x = k * in->x;
    out->y = k * in->y;
    out->z = k * in->z;
}

static inline void TrySetLength(Vec3 *out, const Vec3 *in, float length)
{
    float squared = LengthSquared(in);

    if (squared < 2.3841858e-7f)
        return;

    float k = length / sqrtf(squared);

    out->x = k * in->x;
    out->y = k * in->y;
    out->z = k * in->z;
}

static inline void ResetView(unsigned int i)
{
    D_002542F0[i] = 0;
    D_002542F8[i] = 0;
    D_00254300[i] = -1;
}

static inline bool IsViewActive(unsigned int i)
{
    return D_001A55C4 & (1 << i);
}

static inline void DrawVertices(int count, int key)
{
    for (unsigned int i = 0; i < 2; i++) {
        if (IsViewActive(i)) {
            int data = D_002542D0[i];

            ResetView(i);
            int size = count * D_001C68A8[(key & 0x3C) >> 2];
            D_002542D0[i] = data + size;
            D_002542D8[i] -= size;
            func_0899A0(data, count, key, 0, 0, 0, i);
        }
    }
}

void func_171B90(const Object *object)
{
    Beam *beam = object->beam;
    int view = D_0019C020;

    if (D_002542D8[view] < 12 * (int)sizeof(Vertex))
        return;

    Vertex *vertices = (Vertex *)D_002542D0[view];
    int mode = 0;
    Vertex *out = vertices;
    const RenderContext *context = func_08A358(view, mode);
    float scroll = beam->scroll;
    Vec3 side;
    Vec3 half;
    Vec3 corner0;
    Vec3 corner1;
    Vec3 corner2;
    Vec3 corner3;
    Vec3 end;

    Cross(&side, (const Vec3 *)&context->front, (const Vec3 *)&object->transform.front);
    if (LengthSquared(&side) < 2.3841858e-7f)
        Copy(&side, (const Vec3 *)&object->transform.up);
    SetLength(&half, &side, 0.7f);
    Add(&corner0, (const Vec3 *)&object->transform.position, &half);
    Subtract(&corner1, (const Vec3 *)&object->transform.position, &half);
    SetLength(&end, (const Vec3 *)&object->transform.front, -3.0f);
    Add(&end, &end, (const Vec3 *)&object->transform.position);
    Add(&corner2, &end, &half);
    Subtract(&corner3, &end, &half);

    unsigned int near_color = 0xFFFF8080;
    unsigned int far_color = 0x00FF8080;
    float u0 = scroll + 0.0f;
    float u1 = scroll + 1.0f;

    SET_VERTEX(&out[0], u0, 0.0f, near_color, corner0);
    SET_VERTEX(&out[1], u0, 0.0f, near_color, corner0);
    SET_VERTEX(&out[2], u0, 1.0f, near_color, corner1);
    SET_VERTEX(&out[3], u1, 0.0f, far_color, corner2);
    SET_VERTEX(&out[4], u1, 1.0f, far_color, corner3);
    SET_VERTEX(&out[5], u1, 1.0f, far_color, corner3);

    beam->scroll += -12.0f * (1.0f / 60.0f);
    if (beam->scroll < 0.0f)
        beam->scroll += 1.0f;
    else if (beam->scroll > 1.0f)
        beam->scroll -= 1.0f;

    out += 6;

    DrawVertices(6, D_001BF4E8);

    TrySetLength(&half, &side, 0.2f);
    Add(&corner0, (const Vec3 *)&object->transform.position, &half);
    Subtract(&corner1, (const Vec3 *)&object->transform.position, &half);
    TrySetLength(&end, (const Vec3 *)&object->transform.front, -2.5f);
    Add(&end, &end, (const Vec3 *)&object->transform.position);
    Add(&corner2, &end, &half);
    Subtract(&corner3, &end, &half);

    near_color = 0xFFFFFFFF;
    far_color = 0x00FFFFFF;
    SET_VERTEX(&out[0], u0, 0.0f, near_color, corner0);
    SET_VERTEX(&out[1], u0, 0.0f, near_color, corner0);
    SET_VERTEX(&out[2], u0, 1.0f, near_color, corner1);
    SET_VERTEX(&out[3], u1, 0.0f, far_color, corner2);
    SET_VERTEX(&out[4], u1, 1.0f, far_color, corner3);
    SET_VERTEX(&out[5], u1, 1.0f, far_color, corner3);
    DrawVertices(6, D_001BF4EC);
}
