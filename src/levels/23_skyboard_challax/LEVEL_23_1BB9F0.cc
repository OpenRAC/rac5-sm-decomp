/* RAC5 role
 * Symbol: func_1BB9F0
 * Name: UpdateAndTessellateTrails
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Batch callback of a trail effect. It lowers the time of every
 *   trail of the listed blocks, waits while the start delay runs and removes
 *   trails whose time is over. A living trail blends six colors from two rows
 *   over its life and fades them at the end, steers its first point toward the
 *   next point of its emitter, and picks the following target or starts to end
 *   when it is close enough. The other five points are pulled along so that no
 *   gap is larger than allowed. It then writes a strip of fourteen vertices
 *   that faces along the view, with a scrolling texture. Returns the number of
 *   vertices written.
 * Evidence: The registration code of the same module passes this function
 *   with a record size of 0xF0, and the emitter that fills those records gives
 *   the points, colors, coordinates, gap and target their meaning. func_1BCF30
 *   moves a point toward a target with a speed limit. The three bytes
 *   D_001DCBBC, D_001DCBBD and D_001DCBBE switch the coloring, the steering
 *   and the pulling and are all 1 in the file.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x1BB9F0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x1BB9F0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right, up, forward, position;
} Matrix;

typedef struct {
    float s;
    float t;
    float q;
    float pad_0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

typedef struct {
    char pad00[0x30];
    Vec3 position;
} Anchor;

typedef struct {
    char pad00[0x84];
    float reach;
    char pad88[4];
    float fade_time;
    char pad90[8];
    float scroll;
    char pad9C[2];
    unsigned char loops;
} Settings;

typedef struct {
    Vec3 *points;
    Anchor **anchors;
    unsigned int count;
} Emitter;

typedef struct {
    Vec3 points[6];
    Vec3 target;
    Vec3 velocity;
    float widths[6];
    unsigned int inner[6];
    unsigned int outer[6];
    unsigned int coordinates[6];
    float fade;
    int width;
    unsigned int period;
    float gap_squared;
    float gap;
    unsigned int next;
    float field_D8;
    float speed;
    Settings *settings;
    Emitter *emitter;
    float time;
    float duration;
} Trail;

typedef struct Block {
    struct Block *previous;
    struct Block *next;
    Trail *trails;
    unsigned short first;
    unsigned short count;
} Block;

typedef struct {
    Matrix projection;
    Matrix camera;
} View;

typedef struct {
    View *view;
} Setup;

extern "C" {
extern unsigned int D_001C73B8;
extern unsigned char D_001DCBBC;
extern unsigned char D_001DCBBD;
extern unsigned char D_001DCBBE;
extern const Vec3 D_001EAFD8;
extern const Vec3 D_001EB008;

extern float sqrtf(float x);
extern float fabsf(float x);
extern unsigned int func_1BE6B8(float value);
extern void func_1BCF30(Vec3 *position, Vec3 *target, Vec3 *velocity, float acceleration, float brake);

int func_1BB9F0(Vertex *vertices, int capacity, Block *list, Setup *setup);
}

inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

inline void Add(Vec3 *v, const Vec3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

inline void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

inline void Scale(Vec3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

inline void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

inline void SubtractScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float scale)
{
    out->x = a->x - b->x * scale;
    out->y = a->y - b->y * scale;
    out->z = a->z - b->z * scale;
}

inline float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

template <class T> inline void Cross(Vec3 *out, const Vec3 *a, const T *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

inline void Normalize(Vec3 *v)
{
    float square = LengthSquared(v);

    if (!(square < 2.3841858e-7f))
        Scale(v, 1.0f / sqrtf(square));
}

inline bool IsNear(float a, float b)
{
    return fabsf(a - b) <= 1e-05f;
}

template <class A, class B> inline bool IsSame(const A *a, const B *b)
{
    return IsNear(a->x, b->x) && IsNear(a->y, b->y) && IsNear(a->z, b->z);
}

inline unsigned int BlendColor(unsigned int from, unsigned int to, float t)
{
    float rest = 1.0f - t;
    int red = (int)((from & 0xFF) * rest + (to & 0xFF) * t);
    int green = (int)(((from >> 8) & 0xFF) * rest + ((to >> 8) & 0xFF) * t);
    int blue = (int)(((from >> 16) & 0xFF) * rest + ((to >> 16) & 0xFF) * t);
    int alpha = (int)(((from >> 24) & 0xFF) * rest + ((to >> 24) & 0xFF) * t);

    return (alpha << 24) | (blue << 16) | (green << 8) | red;
}

inline unsigned int FadeColor(unsigned int color, float share)
{
    return (color & 0xFFFFFF) | ((int)(((color >> 24) & 0xFF) * share) << 24);
}

#define SET_VERTEX(vertex, uv, color, point)            \
    do {                                                \
        Vertex *out = (vertex);                         \
        out->s = ((uv) & 0xFFFF) * 3.0517578125e-05f;   \
        out->t = (((uv) >> 16) & 0xFFFF) * 3.0517578125e-05f; \
        out->q = 1.0f;                                  \
        out->r = ((color) & 0xFF) * 0.5f;               \
        out->g = (((color) & 0xFF00) >> 8) * 0.5f;      \
        out->b = (((color) & 0xFF0000) >> 16) * 0.5f;   \
        out->a = (((color) & 0xFF000000) >> 24) * 0.5f; \
        out->x = (point).x;                             \
        out->y = (point).y;                             \
        out->z = (point).z;                             \
        out->w = 1.0f;                                  \
    } while (0)

int func_1BB9F0(Vertex *vertices, int capacity, Block *list, Setup *setup)
{
    Vertex *vertex = vertices;
    Vertex *limit = vertices + capacity;
    const Matrix *camera = &setup->view->camera;
    Block *block;

    if (!camera)
        return 0;
    for (block = list->next; block != list; block = block->next) {
        int room = limit - vertex;
        Trail *first;
        Trail *end;
        Trail *trail;

        if (room < block->count * 14) {
            block->count = room / 14;
            if (block->count == 0)
                continue;
        }
        first = block->trails + block->first;
        end = first + block->count;
        trail = first;
        do {
            unsigned int colors[6];
            unsigned int scroll;
            unsigned char i;

            trail->time -= 1.0f;
            if (trail->time > trail->duration) {
                trail++;
                continue;
            }
            if (trail->time <= 0.0f) {
                if (trail == first) {
                    first++;
                    trail++;
                } else {
                    end--;
                    *trail = *end;
                }
                continue;
            }
            scroll = func_1BE6B8(trail->settings->scroll * 32768.0f * (D_001C73B8 % trail->period));
            if (D_001DCBBC) {
                float share = 1.0f - trail->time / trail->duration;

                for (i = 0; i < 6; i++)
                    colors[i] = BlendColor(trail->inner[i], trail->outer[i], share);
                if (trail->time < trail->settings->fade_time) {
                    float fade = trail->time / trail->settings->fade_time;

                    for (i = 0; i < 6; i++) {
                        unsigned int *color = &colors[i];

                        *color = FadeColor(*color, fade);
                    }
                }
            }
            if (D_001DCBBD)
                func_1BCF30(&trail->points[0], &trail->target, &trail->velocity, trail->speed, trail->speed);
            Vec3 direction;

            Subtract(&direction, &trail->target, &trail->points[0]);
            if (LengthSquared(&direction) < trail->settings->reach * trail->settings->reach) {
                if (trail->settings->loops || trail->next != trail->emitter->count - 1) {
                    trail->next = (trail->next + 1) % trail->emitter->count;
                    Copy(&trail->target, &trail->emitter->points[trail->next]);
                    if (trail->emitter->anchors[trail->next])
                        Add(&trail->target, &trail->emitter->anchors[trail->next]->position);
                } else {
                    if (trail->time > trail->settings->fade_time)
                        trail->time = trail->settings->fade_time;
                    trail->gap_squared *= (trail->settings->fade_time - 1.0f) / trail->settings->fade_time;
                }
            }
            if (D_001DCBBE) {
                for (i = 1; i < 6; i++) {
                    Vec3 step;
                    float square;

                    Subtract(&step, &trail->points[i - 1], &trail->points[i]);
                    square = LengthSquared(&step);
                    if (square > trail->gap_squared) {
                        float length = sqrtf(square);

                        Scale(&step, 1.0f - trail->gap / length);
                        Add(&trail->points[i], &step);
                    }
                }
            }

            unsigned char n = 0;
            Vec3 side;
            Vec3 point;

            if (IsSame(&direction, &camera->forward) || IsSame(&direction, &D_001EAFD8) || IsSame(&camera->forward, &D_001EAFD8))
                Copy(&side, &D_001EB008);
            else
                Cross(&side, &direction, &camera->forward);
            Normalize(&side);
            for (i = 0; i < 6; i++) {
                AddScaled(&point, &trail->points[i], &side, trail->widths[i]);
                SET_VERTEX(vertex + n++, trail->coordinates[i] + scroll, colors[i], point);
                if (i == 0)
                    SET_VERTEX(vertex + n++, trail->coordinates[i] + scroll, colors[i], point);
                SubtractScaled(&point, &trail->points[i], &side, trail->widths[i]);
                SET_VERTEX(vertex + n++, (trail->coordinates[i] + scroll) | (trail->width << 16), colors[i], point);
                if (i == 5)
                    SET_VERTEX(vertex + n++, (trail->coordinates[i] + scroll) | (trail->width << 16), colors[i], point);
            }
            vertex += 14;
            trail++;
        } while (trail != end);
        block->count = end - first;
        block->first = first - block->trails;
    }
    return vertex - vertices;
}
