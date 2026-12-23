/* RAC5 role
 * Symbol: func_11DEA8
 * Name: DrawWavingBeam
 * Kind: descriptive
 * Subsystem: Effects / Giant Clank laser
 * Confidence: high
 * Behavior: Draws a camera-facing strip along a direction whose centre line
 *   waves sideways with the sum of three rotating oscillators. The beam length
 *   is clipped against five planes, the oscillators are first advanced to the
 *   visible start, and two vertices are written for every segment into the
 *   frame draw buffer, which is then submitted as one batch. A trail effect is
 *   extended along the strip and its handle is returned; nothing is drawn when
 *   the direction points at the camera, the visible part is empty or the
 *   buffer is full.
 * Evidence: func_0E0490 is the accepted plane clip of a ray interval,
 *   func_115BF8 the accepted trail step and func_07C908 the mesh submission
 *   used with D_001B4648 and D_001B4650. LEVEL_15:0x11DDA0 fills the
 *   oscillator pairs and the rotation pairs of the same record. The names of
 *   the style fields are inferred from their use.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x11DEA8, LEVEL_21.REL + 0x11DEA8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x11DEA8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
} Vec2;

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
    float phase_00;
    float phase_04;
    Vec2 waves[3];
    Vec2 start_waves[3];
    Vec2 turns[3];
    void *trail;
    float texture_54;
    char pad_58[0x3C];
    Vec3 origin;
    int unknown_A0;
} Beam;

typedef struct {
    char pad_00[0x3C];
    int trail;
    char pad_40[0x18];
    float segment;
    float width;
    float texture_step;
    char pad_64[4];
    unsigned int color;
    int key;
} BeamStyle;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 position;
} Frame;

extern char *D_0014ADC0;
extern int D_0014B0F4;
extern int D_001650F8[];
extern int D_001B4648[];
extern int D_001B4650[];
extern int D_001B4668[];
extern int D_001B4670[];
extern int D_001B4678[];
extern Frame D_002F3D68;

extern float sqrtf(float x);
extern float fabsf(float x);
extern int func_07C908(int start, int count, int key, int state, int e, int f, unsigned int context);
extern void func_0E0490(float *low, float *high, Vec3 *origin, Vec3 *direction, void *planes, float length, int count, float radius);
extern void *func_115BF8(unsigned int index, Vec3 *from, Vec3 *to, float *axes, void *trail);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ unsigned char Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float k;

    if (square < 2.384185791015625e-07f)
        return 0;
    length = Sqrt(square);
    k = 1.0f / length;
    v->x = k * v->x;
    v->y = k * v->y;
    v->z = k * v->z;
    return 1;
}

static __inline__ float Max(float a, float b)
{
    return (a + b + fabsf(b - a)) * 0.5f;
}

static __inline__ float Min(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
}

static __inline__ void Turn(Vec2 *first, const Vec2 *turns)
{
    Vec2 *wave = first;
    Vec2 *end = first + 3;
    const Vec2 *turn = turns;

    do {
        float c = turn->x;
        float s = turn->y;
        float x = wave->x;
        float y = wave->y;

        wave->x = c * x - s * y;
        wave->y = c * y + s * x;
        wave++;
        turn++;
    } while (wave != end);
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ int IsFull(int count)
{
    unsigned int i;

    for (i = 0; i < 1; i++) {
        int bit = D_0014B0F4 & (1 << i);
        if (bit) {
            int start = D_001B4648[i];
            int aligned = (start + 3) & -4;
            D_001B4648[i] = aligned;
            D_001B4650[i] -= aligned - start;
        }
    }
    return D_001B4650[0] / 48u < count;
}

static __inline__ void ResetState(unsigned int view)
{
    D_001B4668[view] = 0;
    D_001B4670[view] = 0;
    D_001B4678[view] = -1;
}

static __inline__ void DrawVertices(int count, int texture)
{
    int used = count;
    unsigned int i;

    for (i = 0; i < 1; i++) {
        int active = D_0014B0F4 & (1 << i);

        if (active) {
            int vertices = D_001B4648[i];
            int size;

            ResetState(i);
            size = used * D_001650F8[(texture >> 2) & 15];
            D_001B4648[i] += size;
            D_001B4650[i] -= size;
            func_07C908(vertices, count, texture, 0, 0, 0, i);
        }
    }
}

static __inline__ void SetVertex(Vertex *v, float s, float t, unsigned int color, const Vec3 *position)
{
    v->s = s;
    v->t = t;
    v->q = 1.0f;
    v->r = (float)(color & 0xFF) * 0.5f;
    v->g = (float)((color & 0xFF00) >> 8) * 0.5f;
    v->b = (float)((color & 0xFF0000) >> 16) * 0.5f;
    v->a = (float)((color & 0xFF000000) >> 24) * 0.5f;
    v->x = position->x;
    v->y = position->y;
    v->z = position->z;
    v->w = 1.0f;
}

void *func_11DEA8(Beam *beam, Vec3 *direction, float length, float fade, BeamStyle *style, float *axes)
{
    Frame *frame = &D_002F3D68;
    Vec3 side;
    Vec2 waves[3];
    Vec3 across;
    Vec3 from;
    Vec3 to;
    Vec3 left;
    Vec3 right;
    float low;
    float high;
    void *trail = beam->trail;
    float segment;
    float texture_step;
    float distance;
    float texture;
    float rise;
    unsigned int color;
    int steps;
    int i;
    int j;
    int count;
    int index;
    Vertex *vertices;
    Vertex *v;

    Cross(&side, &frame->forward, direction);
    if (!Normalize(&side))
        return trail;
    segment = style->segment;
    {
        int k;

        for (k = 0; k < 3; k++)
            *(waves + k) = beam->waves[k];
    }
    steps = (int)(length / segment) + 1;
    func_0E0490(&low, &high, &beam->origin, direction, D_0014ADC0 + 0x60, length, 5, -0.5f);
    low = Max(low, (1.0f - fade) * length);
    if (low >= high)
        return trail;
    distance = 0.0f;
    for (i = 0; i < steps; i++) {
        if (distance >= low)
            break;
        Turn(waves, beam->turns);
        distance += segment;
    }
    texture_step = style->texture_step;
    texture = beam->texture_54 + texture_step * i;
    count = (steps - i + 1) * 2;
    if (count < 3)
        return trail;
    if (IsFull(count))
        return trail;
    vertices = (Vertex *)D_001B4648[0];
    color = style->color;
    across.x = style->width * side.x * fade;
    across.y = style->width * side.y * fade;
    across.z = style->width * side.z * fade;
    rise = waves[0].y;
    for (j = 1; j < 3; j++)
        rise += waves[j].y;
    AddScaled(&from, &beam->origin, direction, distance);
    AddScaled(&from, &from, &side, rise);
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 32 of 839 words differ */
        SetVertex(vertices, 0.05000000074505806f, texture, color, &from);
    } while (0);
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 32 of 839 words differ */
        SetVertex(vertices + 1, 0.949999988079071f, texture, color, &from);
    } while (0);
    texture += texture_step;
    distance += segment;
    v = vertices + 2;
    index = style->trail;
    for (; i < steps; i++) {
        float total;

        Turn(waves, beam->turns);
        total = waves[0].y;
        for (j = 1; j < 3; j++)
            total += waves[j].y;
        AddScaled(&to, &beam->origin, direction, distance);
        AddScaled(&to, &to, &side, total);
        left.x = to.x - across.x;
        left.y = to.y - across.y;
        left.z = to.z - across.z;
        right.x = to.x + across.x;
        right.y = to.y + across.y;
        right.z = to.z + across.z;
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes shorter */
            SetVertex(v, 0.05000000074505806f, texture, color, &left);
        } while (0);
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes shorter */
            SetVertex(v + 1, 0.949999988079071f, texture, color, &right);
        } while (0);
        texture += texture_step;
        v += 2;
        trail = func_115BF8(index, &from, &to, axes, trail);
        from = to;
        distance = Min(distance + segment, length);
        if (distance >= high)
            break;
    }
    DrawVertices(v - vertices, style->key);
    return trail;
}
