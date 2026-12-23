/* RAC5 role
 * Symbol: func_0FA188
 * Name: DrawBendingTube
 * Kind: descriptive
 * Subsystem: Effects / Ribbon geometry
 * Confidence: high
 * Behavior: Draws a tube around an axis as one textured strip per ring. It
 *   reserves vertices in the frame buffer area, returns when there is no room
 *   or the tube has fewer than 3 or more than 32 segments, builds the first
 *   circle from the axis and a reference vector, and then adds rings whose
 *   radius goes from the near to the far value. The rings bend against the
 *   movement vector, and their alpha falls to zero from a given ring on. At
 *   the end it advances and wraps the angle and the texture scroll stored in
 *   the tube record.
 * Evidence: cosf and sinf fill the circle tables, func_08E2F8 submits the
 *   reserved vertices whose cursor and space are kept in D_0026DA48 and
 *   D_0026DA50, and the wrap limits are plus and minus pi and 0x8000. The
 *   accepted caller belongs to the effect of the enemy named Mootator.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0FA188; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0FA188 */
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
    unsigned int rings;
    float spin;
    float angle;
    int scroll_speed;
    int scroll;
    unsigned int segments;
    float bend_scale;
    float bend_most;
    float bend_start;
    unsigned int fade_ring;
    unsigned int color;
} Tube;

extern int D_001E3AF8[];
extern int D_001E3B20[];
extern Vec3 D_001EAFD8;
extern int D_0026DA48[];
extern int D_0026DA50[];
extern int D_0026DA68[];
extern int D_0026DA70[];
extern int D_0026DA78[];

extern float cosf(float angle);
extern float sinf(float angle);
extern float sqrtf(float x);
extern int func_08E2F8(int vertices, int count, int state, int d, int e, void *mesh, unsigned int view);
extern unsigned int func_1BE6B8(float value) __attribute__((const));

static __inline__ Vertex *Reserve(int count, unsigned int state, unsigned int view)
{
    int cursor = D_0026DA48[view];
    int mask = D_001E3B20[(state >> 2) & 0xF] - 1;
    int start = (cursor + mask) & ~mask;
    int left = D_0026DA50[view] - (start - cursor);
    int size = count * D_001E3AF8[(state >> 2) & 0xF];

    if (left < size)
        return 0;
    D_0026DA68[view] = 0;
    D_0026DA70[view] = 0;
    D_0026DA78[view] = -1;
    D_0026DA50[view] = left - size;
    D_0026DA48[view] = start + size;
    if (!func_08E2F8(start, count, state, 0, 0, 0, view))
        return 0;
    return (Vertex *)start;
}

static __inline__ float Abs(float x)
{
    return __builtin_fabsf(x);
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ int IsZero(float x)
{
    return Abs(x) <= 0.00001f;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ float Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (square < 2.384185791015625e-07f)
        return 0.0f;
    length = Sqrt(square);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

static __inline__ void WrapAngle(float *value, const float *low, const float *high)
{
    if (*value < *low)
        *value = *high - (*low - *value);
    else if (*value > *high)
        *value = *value - *high + *low;
}

static __inline__ void WrapScroll(int *value, const int *low, const int *high)
{
    if (*value < *low)
        *value = *high - (*low - *value);
    else if (*value > *high)
        *value = *value - *high + *low;
}

static __inline__ unsigned int PackCoord(unsigned int s, unsigned int t)
{
    return s | (t << 16);
}

#define SET_VERTEX(vertex, coord, color, position) \
    do { \
        Vertex *dst = (vertex); \
 \
        dst->s = ((coord) & 0xFFFF) * 3.0517578125e-05f; \
        dst->t = (((coord) >> 16) & 0xFFFF) * 3.0517578125e-05f; \
        dst->q = 1.0f; \
        dst->r = ((color) & 0xFF) * 0.5f; \
        dst->g = (((color) & 0xFF00) >> 8) * 0.5f; \
        dst->b = (((color) & 0xFF0000) >> 16) * 0.5f; \
        dst->a = (((color) & 0xFF000000) >> 24) * 0.5f; \
        dst->x = (position).x; \
        dst->y = (position).y; \
        dst->z = (position).z; \
        dst->w = 1.0f; \
    } while (0)

void func_0FA188(unsigned int state, const Vec3 *center, const Vec3 *movement, const Vec3 *axis, Tube *tube, const Vec3 *reference)
{
    Vec3 points[33];
    float cosines[33];
    float sines[33];
    Vec3 side;
    Vec3 front;
    Vec3 bend;
    Vec3 drift;
    Vec3 position;
    unsigned int segments = tube->segments;
    unsigned int view;
    int stride;
    int count;

    state = (state & ~0x3C) | 0x18;
    state = (state & ~3) | 1;
    if (segments < 3 || segments > 32 || tube->rings == 0)
        return;
    stride = segments * 2 + 2;
    count = stride * tube->rings;
    for (view = 0; view < 1; view++) {
        Vertex *vertices = Reserve(count, state, view);
        float segment_step;
        float ring_step;
        float turn;
        float angle;
        float height;
        float length;
        float amount;
        unsigned char still;
        float low_angle;
        float high_angle;
        int low_scroll;
        int high_scroll;
        unsigned int i;

        if (vertices == 0)
            continue;
        segment_step = 1.0f / tube->segments;
        ring_step = 1.0f / tube->rings;
        angle = tube->angle;
        turn = segment_step * 6.2831855f;
        height = tube->height * ring_step;
        Cross(&side, reference, axis);
        Normalize(&side);
        Cross(&front, axis, &side);
        Copy(&bend, &D_001EAFD8);
        Copy(&drift, movement);
        length = Normalize(&drift);
        amount = length * tube->bend_scale - tube->bend_start;
        still = IsZero(length);
        if (!still && amount > 0.0f) {
            if (amount > tube->bend_most)
                amount = tube->bend_most;
            AddScaled(&bend, &bend, &drift, -amount * ring_step);
        }
        Copy(&position, center);
        for (i = 0; i <= tube->segments; i++) {
            cosines[i] = cosf(angle);
            sines[i] = sinf(angle);
            angle += turn;
            AddScaled(&points[i], &position, &side, cosines[i] * tube->near_radius);
            AddScaled(&points[i], &points[i], &front, sines[i] * tube->near_radius);
        }
        {
            float fade = 1.0f / ((tube->rings - tube->fade_ring) + 1.0f);
            float share;
            float radius;
            unsigned int near_coord;
            unsigned int far_coord;
            unsigned int near_color;
            unsigned int far_color;
            unsigned int alpha;
            unsigned int k;
            unsigned int j;

            for (j = 1; j <= tube->rings; j++) {
                Vec3 direction;
                Vec3 ring_side;
                Vec3 ring_front;
                Vec3 next;

                share = j * ring_step;
                radius = (tube->far_radius - tube->near_radius) * share + tube->near_radius;
                AddScaled(&direction, axis, &bend, j);
                Normalize(&direction);
                Cross(&ring_side, &front, &direction);
                Normalize(&ring_side);
                Cross(&ring_front, &direction, &ring_side);
                AddScaled(&next, &position, &direction, height);
                for (k = 0; k <= tube->segments; k++) {
                    Vec3 point;

                    AddScaled(&point, &next, &ring_side, cosines[k] * radius);
                    AddScaled(&point, &point, &ring_front, sines[k] * radius);
                    near_coord = PackCoord(func_1BE6B8(k * 0x8000 * segment_step), func_1BE6B8(tube->scroll + (j - 1) * ring_step * 32768.0f));
                    far_coord = PackCoord(func_1BE6B8(k * 0x8000 * segment_step), func_1BE6B8(tube->scroll + share * 32768.0f));
                    near_color = tube->color;
                    far_color = tube->color;
                    alpha = tube->color >> 24;
                    if (j >= tube->fade_ring) {
                        unsigned int near_alpha = func_1BE6B8((tube->rings - j + 1) * fade * alpha);
                        unsigned int far_alpha = func_1BE6B8((tube->rings - j) * fade * alpha);

                        near_color = (tube->color & 0xFFFFFF) | (near_alpha << 24);
                        far_color = (tube->color & 0xFFFFFF) | (far_alpha << 24);
                    }
                    SET_VERTEX(&vertices[k * 2], near_coord, near_color, points[k]);
                    SET_VERTEX(&vertices[k * 2 + 1], far_coord, far_color, point);
                    Copy(&points[k], &point);
                }
                vertices += stride;
                Copy(&position, &next);
            }
        }
        tube->angle += tube->spin;
        low_angle = -3.1415927f;
        high_angle = 3.1415927f;
        WrapAngle(&tube->angle, &low_angle, &high_angle);
        tube->scroll += tube->scroll_speed;
        low_scroll = 0;
        high_scroll = 0x8000;
        WrapScroll(&tube->scroll, &low_scroll, &high_scroll);
    }
}
