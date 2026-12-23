/* RAC5 role
 * Symbol: func_117578
 * Name: DrawScrollingRing
 * Kind: descriptive
 * Subsystem: Graphics / Effects
 * Confidence: high
 * Behavior: Draws a band between two circles around an axis as one textured
 *   strip with a single color. The near circle lies at the given position, the
 *   far circle is moved along the axis by a height, and both have their own
 *   radius. Nothing is drawn with fewer than three segments or when the vertex
 *   pool has no room. The reference direction sets where the band starts; when
 *   it is parallel to the axis a constant direction is used. After drawing,
 *   the angle of the ring advances and is wrapped between minus pi and pi, and
 *   the texture scroll advances and is wrapped between 0 and 0x8000.
 * Evidence: The accepted UpdateRatchetDecoyInner (LEVEL_01_19F088) passes a
 *   texture handle, a position, two axes and a ring record whose first two
 *   fields it grows as width and height. The vertex reservation is the one of
 *   LEVEL_01_09AEB8, the vertex fields are texture, color and position in 0x30
 *   bytes. func_233E00 is the accepted conversion of a float to an unsigned
 *   number.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x117578; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x117578 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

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
    float near_radius;
    float far_radius;
    float height;
    unsigned int segments;
    float spin;
    float angle;
    int scroll_speed;
    int scroll;
    unsigned int color;
} Ring;

extern int D_0025A5F8[];
extern int D_0025A620[];
extern Vec3 D_00261B18;
extern int D_002EB888[];
extern int D_002EB890[];
extern int D_002EB8A8[];
extern int D_002EB8B0[];
extern int D_002EB8B8[];

extern "C" {
extern float cosf(float angle);
extern float sinf(float angle);
extern float sqrtf(float x);
extern int func_0A0A10(int vertices, int count, int state, int d, int e, void *mesh, unsigned int view);
extern unsigned int func_233E00(float value);
void func_117578(unsigned int state, const Vec3 *position, const Vec3 *axis, Ring *ring, const Vec3 *reference);
}

static __inline__ Vertex *Reserve(int count, int state, unsigned int view)
{
    int cursor = D_002EB888[view];
    int mask = D_0025A620[(state >> 2) & 0xF] - 1;
    int start = (cursor + mask) & ~mask;
    int left = D_002EB890[view] - (start - cursor);
    int size = count * D_0025A5F8[(state >> 2) & 0xF];
    int end;
    int rest;

    if (left < size)
        return 0;
    end = start + size;
    rest = left - size;
    D_002EB8A8[view] = 0;
    D_002EB8B0[view] = 0;
    D_002EB8B8[view] = -1;
    D_002EB890[view] = rest;
    D_002EB888[view] = end;
    if (!func_0A0A10(start, count, state, 0, 0, 0, view))
        return 0;
    return (Vertex *)start;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Abs(float x)
{
    return __builtin_fabsf(x);
}

static __inline__ bool IsZero(const Vec3 *v)
{
    return Abs(Dot(v, v)) <= 0.00001f;
}

static __inline__ void Normalize(Vec3 *v)
{
    float square = Dot(v, v);
    float scale;

    if (!(square < 2.384185791015625e-07f)) {
        scale = 1.0f / sqrtf(square);
        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void AddScaled2(Vec3 *out, const Vec3 *a, const Vec3 *b, float s, const Vec3 *c, float t)
{
    out->x = a->x + b->x * s + c->x * t;
    out->y = a->y + b->y * s + c->y * t;
    out->z = a->z + b->z * s + c->z * t;
}

static __inline__ float WrapFloat(float *value, float low, float high)
{
    float v = *value;

    if (v < low)
        v = *value = high - (low - v);
    else if (v > high)
        v = *value = v - high + low;
    return v;
}

static __inline__ int WrapInt(int *value, int low, int high)
{
    int v = *value;

    if (v < low)
        v = *value = high - (low - v);
    else if (v > high)
        v = *value = v - high + low;
    return v;
}

void func_117578(unsigned int state, const Vec3 *position, const Vec3 *axis, Ring *ring, const Vec3 *reference)
{
    Vec3 side;
    Vec3 front;
    Vec3 top;
    Vec3 near_point;
    Vec3 far_point;
    unsigned int segments = ring->segments;
    unsigned int i;
    unsigned int distance;
    int count;
    float step;
    float turn;
    float angle;
    Vertex *vertices;

    state = (state & ~0x3C) | 0x18;
    state = (state & ~3) | 1;
    if (segments < 3)
        return;
    count = segments * 2 + 2;
    step = 1.0f / segments;
    turn = step * 6.2831855f;
    vertices = Reserve(count, state, 0);
    if (vertices == 0)
        return;
    Cross(&side, reference, axis);
    if (IsZero(&side))
        Cross(&side, &D_00261B18, axis);
    Normalize(&side);
    Cross(&front, axis, &side);
    AddScaled(&top, position, axis, ring->height);
    angle = ring->angle;
    for (i = 0, distance = 0; i <= ring->segments; i++) {
        float c = cosf(angle);
        float s = sinf(angle);
        unsigned int near_coord;
        unsigned int far_coord;

        AddScaled2(&near_point, position, &side, c * ring->near_radius, &front, s * ring->near_radius);
        AddScaled2(&far_point, &top, &side, c * ring->far_radius, &front, s * ring->far_radius);
        near_coord = func_233E00(distance * step) | (ring->scroll << 16);
        far_coord = func_233E00(distance * step) | ((ring->scroll + 0x8000) << 16);
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 131 of 618 words differ */
            Vertex *v = &vertices[i * 2];

            v->s = (near_coord & 0xFFFF) * 3.0517578125e-05f;
            v->t = ((near_coord >> 16) & 0xFFFF) * 3.0517578125e-05f;
            v->q = 1.0f;
            v->r = (ring->color & 0xFF) * 0.5f;
            v->g = ((ring->color & 0xFF00) >> 8) * 0.5f;
            v->b = ((ring->color & 0xFF0000) >> 16) * 0.5f;
            v->a = ((ring->color & 0xFF000000) >> 24) * 0.5f;
            v->x = near_point.x;
            v->y = near_point.y;
            v->z = near_point.z;
            v->w = 1.0f;
        } while (0);
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 20 of 618 words differ */
            Vertex *v = &vertices[i * 2 + 1];

            v->s = (far_coord & 0xFFFF) * 3.0517578125e-05f;
            v->t = ((far_coord >> 16) & 0xFFFF) * 3.0517578125e-05f;
            v->q = 1.0f;
            v->r = (ring->color & 0xFF) * 0.5f;
            v->g = ((ring->color & 0xFF00) >> 8) * 0.5f;
            v->b = ((ring->color & 0xFF0000) >> 16) * 0.5f;
            v->a = ((ring->color & 0xFF000000) >> 24) * 0.5f;
            v->x = far_point.x;
            v->y = far_point.y;
            v->z = far_point.z;
            v->w = 1.0f;
        } while (0);
        angle += turn;
        distance += 0x8000;
    }
    ring->angle += ring->spin;
    WrapFloat(&ring->angle, -3.1415927f, 3.1415927f);
    ring->scroll += ring->scroll_speed;
    WrapInt(&ring->scroll, 0, 0x8000);
}
