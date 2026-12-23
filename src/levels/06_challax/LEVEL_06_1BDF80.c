/* RAC5 role
 * Symbol: func_1BDF80
 * Name: DrawParticleBand
 * Kind: descriptive
 * Subsystem: Effects / Shields
 * Confidence: medium
 * Behavior: Draws a closed band made of quads that runs around a center in
 *   the plane of the given matrix. Each step turns the current point by a
 *   fixed angle and finds the next one with a second, slowly changing
 *   rotation, so the band curls and swings; the strength blends that swing
 *   toward none. When a pull distance is given, the points are shifted toward
 *   the target and kept on the circle. Along the band it emits a particle
 *   every spacing distance and carries the leftover length to the next frame.
 * Evidence: func_091680 submits the vertices reserved in the vertex buffer,
 *   func_090408 hands out free particles and func_090338, the accepted
 *   PAR_Emit, commits them. An accepted function of the same module advances
 *   the same rotation pairs, and the next body draws a second kind of band
 *   from the same tables. What object the effect belongs to is not known.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x1BDF80; 7 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x1BDF80 */
typedef struct {
    float x;
    float y;
} Vec2;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 position;
} Matrix34;

typedef struct {
    float u;
    float v;
    float q;
    float pad0C;
    float red;
    float green;
    float blue;
    float alpha;
    float x;
    float y;
    float z;
    float w;
} Vertex;

typedef struct {
    int kind;

    const void *transform;
    Vec2 offset;
    Vec2 scale;
    unsigned int color;
} Mesh;

typedef struct {
    unsigned int color;
    float width;
    float swing;
    char pad0C[8];
    int segments;
    char pad18[8];
    int state;
    char pad24[4];
    float spacing;
    char pad2C[0x10];
    char settings[0x20];
    int emitter;
    float turn_sine;
    float turn_cosine;
    float curl_sine;
    float curl_cosine;
} Band;

typedef struct {
    Vec2 point;
    Vec2 drift;
    float phase;
} Spin;

typedef struct {
    float strength;
    Vec3 position;
    const char *settings;
} Spark;

extern int D_001FF7F8[];
extern int D_001FF820[];
extern int D_00289388[];
extern int D_00289390[];
extern int D_002893A8[];
extern int D_002893B0[];
extern int D_002893B8[];

extern float cosf(float x);
extern float sqrtf(float x);
extern void *func_090338(int *result, int emitter, int count);
extern Spark *func_090408(int *count, int emitter);
extern int func_091680(int vertices, int count, int state, int kind, int e, Mesh *mesh, unsigned int view);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float SineFromCosine(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ void LerpVec(Vec3 *out, float x0, float y0, float z0, float x1, float y1, float z1, float t)
{
    out->x = x0 + (x1 - x0) * t;
    out->y = y0 + (y1 - y0) * t;
    out->z = z0 + (z1 - z0) * t;
}

static __inline__ Vertex *Submit(int count, int state, int strip, Mesh *mesh)
{
    int size = count * D_001FF7F8[(state >> 2) & 15];
    int align = D_001FF820[(state >> 2) & 15] - 1;
    int start = (D_00289388[0] + align) & ~align;
    int left = D_00289390[0] - (start - D_00289388[0]);

    if (left < size)
        return 0;
    D_002893A8[0] = 0;
    D_002893B0[0] = 0;
    D_002893B8[0] = -1;
    D_00289390[0] = left - size;
    D_00289388[0] = start + size;
    if (func_091680(start, count, state, strip, 0, mesh, 0) == 0)
        start = 0;
    return (Vertex *)start;
}

static __inline__ void Commit(const Band *band, int count)
{
    int result;

    if (count != 0)
        func_090338(&result, band->emitter, count);
}

#define SET_VERTEX(vertex, u_, v_, x_, y_) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it the code is 8 bytes shorter */ \
        Vertex *p_ = (vertex);             \
        p_->u = (u_);                      \
        p_->v = (v_);                      \
        p_->q = 1.0f;                      \
        p_->red = 127.5f;                  \
        p_->green = 127.5f;                \
        p_->blue = 127.5f;                 \
        p_->alpha = 127.5f;                \
        p_->x = (x_);                      \
        p_->y = (y_);                      \
        p_->z = 0.0f;                      \
        p_->w = 1.0f;                      \
    } while (0)

static __inline__ void SetVertex(Vertex *p, float u, float v, float x, float y)
{
    SET_VERTEX(p, u, v, x, y);
}

static __inline__ void AddQuad(Vertex *vertex, float ax, float ay, float bx, float by, float cx, float cy, float dx, float dy)
{
    Vertex *quad = vertex;

    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 40 bytes shorter */
        SetVertex(&quad[0], 0.0f, 0.0f, ax, ay);
        SetVertex(&quad[1], 0.0f, 0.0f, ax, ay);
        SetVertex(&quad[2], 0.0f, 1.0f, bx, by);
        SetVertex(&quad[3], 1.0f, 0.0f, cx, cy);
        SetVertex(&quad[4], 1.0f, 1.0f, dx, dy);
        SetVertex(&quad[5], 1.0f, 1.0f, dx, dy);
    } while (0);
}

static __inline__ float Positive(float x)
{
    return (x + __builtin_fabsf(x)) * 0.5f;
}

void func_1BDF80(const Spin *spin, const Band *band, const Matrix34 *m, const Vec3 *target, float strength, float radius, float pull)
{
    int segments = band->segments;
    int state = band->state;
    float turn_sine = band->turn_sine;
    float turn_cosine = band->turn_cosine;
    float swing_sine;
    float swing_cosine;
    float curl_sine;
    float curl_cosine;
    float drift_sine;
    float drift_cosine;
    float angle;
    float sine;
    float cosine;
    float x;
    float y;
    float start_x;
    float start_y;
    float next_x;
    float next_y;
    float phase;
    float side_x;
    float side_y;
    float rx, ry, rz, ux, uy, uz, tx, ty, tz;
    float pull_x;
    float pull_y;
    int pulled;
    Mesh mesh;
    Vertex *vertices;
    Vertex *vertex;
    Spark *sparks;
    Spark *spark;
    Spark *end;

    mesh.kind = 9;
    mesh.transform = m;
    mesh.color = band->color;
    vertices = Submit(segments * 6, state, 6, &mesh);
    if (vertices == 0)
        return;
    vertex = vertices;
    angle = band->swing * strength;
    cosine = cosf(angle);
    sine = SineFromCosine(angle, cosine);
    swing_sine = sine;
    swing_cosine = cosine;
    start_y = spin->point.y;
    start_x = spin->point.x;
    curl_sine = band->curl_sine;
    curl_cosine = band->curl_cosine;
    drift_sine = spin->drift.y;
    drift_cosine = spin->drift.x;
    if (strength < 1.0f) {
        float square;

        drift_sine = Lerp(0.0f, drift_sine, strength);
        drift_cosine = Lerp(1.0f, drift_cosine, strength);
        square = drift_sine * drift_sine + drift_cosine * drift_cosine;
        if (square < 2.3841858e-07f) {
            drift_sine = 0.0f;
            drift_cosine = 1.0f;
        } else {
            float k = 1.0f / Sqrt(square);

            drift_sine *= k;
            drift_cosine *= k;
        }
    }
    phase = spin->phase;
    sparks = 0;
    spark = 0;
    end = 0;
    x = radius * start_x;
    y = radius * start_y;
    next_x = cosine * x - sine * y;
    next_y = cosine * y + sine * x;
    rx = m->right.x;
    ry = m->right.y;
    rz = m->right.z;
    ux = m->up.x;
    uy = m->up.y;
    uz = m->up.z;
    tx = m->position.x;
    ty = m->position.y;
    tz = m->position.z;
    if (pull > 0.0f) {
        Vec3 away;
        float k;

        Subtract(&away, target, &m->position);
        k = pull / LengthSquared(&m->right);
        pull_x = Dot(&away, &m->right) * k;
        pull_y = Dot(&away, &m->up) * k;
        pulled = 1;
    } else {
        pulled = 0;
    }
    for (;;) {
        float dx;
        float dy;
        float square;
        float length;
        float inverse;
        float turned_x;
        float turned_y;

        if (pulled) {
            float ex = next_x + pull_x - pull * next_x - x;
            float ey = next_y + pull_y - pull * next_y - y;
            float a = ex * ex + ey * ey;

            if (a > 2.3841858e-07f) {
                float b = x * ex + y * ey;
                float c = x * x + y * y - radius * radius;
                float root = Sqrt(Positive(b * b - a * c));
                float t = (root - b) / a;

                next_x = x + ex * t;
                next_y = y + ey * t;
            }
        }
        dx = next_x - x;
        dy = next_y - y;
        square = dx * dx + dy * dy;
        if (square < 2.3841858e-07f) {
            length = 0.0f;
            inverse = 1.0f;
            side_x = 0.0f;
            side_y = 0.0f;
        } else {
            float k;

            length = Sqrt(square);
            inverse = 1.0f / length;
            k = band->width * inverse;
            side_x = dy * k;
            side_y = -dx * k;
        }
        while (phase < length) {
            float t;

            if (spark == end) {
                int available;

                Commit(band, spark - sparks);
                sparks = func_090408(&available, band->emitter);
                if (available == 0) {
                    end = 0;
                    spark = 0;
                    break;
                }
                spark = sparks;
                end = sparks + available;
            }
            t = phase * inverse;
            LerpVec(&spark->position, rx * x + ux * y + tx, ry * x + uy * y + ty, rz * x + uz * y + tz, rx * next_x + ux * next_y + tx, ry * next_x + uy * next_y + ty, rz * next_x + uz * next_y + tz, t);
            spark->settings = band->settings;
            spark->strength = strength;
            spark++;
            phase += band->spacing;
        }
        phase -= length;
        AddQuad(vertex, x - side_x, y - side_y, x + side_x, y + side_y, next_x - side_x, next_y - side_y, next_x + side_x, next_y + side_y);
        vertex += 6;
        turned_x = turn_cosine * x - turn_sine * y;
        turned_y = turn_cosine * y + turn_sine * x;
        x = turned_x;
        y = turned_y;
        if (--segments == 0)
            break;
        {
            float cosine = drift_cosine * swing_cosine - drift_sine * swing_sine;

            swing_sine = drift_cosine * swing_sine + drift_sine * swing_cosine;
            swing_cosine = cosine;
            cosine = curl_cosine * drift_cosine - curl_sine * drift_sine;
            drift_sine = curl_cosine * drift_sine + curl_sine * drift_cosine;
            drift_cosine = cosine;
        }
        next_x = swing_cosine * x - swing_sine * y;
        next_y = swing_cosine * y + swing_sine * x;
    }
    Commit(band, spark - sparks);
}
