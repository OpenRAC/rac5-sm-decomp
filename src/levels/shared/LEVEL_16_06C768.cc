/* RAC5 role
 * Symbol: func_06C768
 * Name: TessellateSwirlParticles
 * Kind: descriptive
 * Subsystem: Multiplayer / Character particles
 * Confidence: high
 * Behavior: Draw callback of the particles that swirl up around a character;
 *   returns the number of vertices written. Up to the age 1 a particle circles
 *   the character: radius, height, size and color go from their start to their
 *   end values and it also turns around itself. After the age 1 it stays at
 *   the end of its circle and moves toward the camera by 3.5 times the extra
 *   age, its size goes to 0.35 and its color goes to a dim gray and then, from
 *   the extra age 0.5 on, to black. Each visible particle is written as a
 *   turned square of six strip vertices of 48 bytes; particles behind the
 *   camera or off the screen are skipped. When the output has no room for a
 *   block, the count of the block is cut to what fits.
 * Evidence: The accepted registration function at 0x6E3A0 passes this
 *   address with a particle size of 56 bytes, and LEVEL_16:0x06C090 fills the
 *   same 56-byte record (owner, age, rate, radii, spin, angle, heights, sizes,
 *   colors, turn). The center is the position row of the matrix at 0x59C of
 *   the owner. The projection block and the vertex layout are those of the
 *   sprite callbacks LEVEL_01:0x1031B8 and LEVEL_03:0x1FC6D8. In the first
 *   stage the texture coordinates are scaled by 1/32768, in the second they
 *   are written unscaled.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x06C768, LEVEL_17.REL + 0x06CE10,
 *   LEVEL_18.REL + 0x06BEA0 and 2 more placements of this source; 5 complete
 *   USA placements share this behavior
 */

/* LEVEL_16.REL:0x06C768 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec3 position;
    float w;
} Matrix;

typedef struct {
    float u, v, q, pad_0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

typedef struct {
    char pad_000[0x59C];
    Matrix *matrix;
} Character;

typedef struct {
    Character *owner;
    float age;
    float rate;
    float start_radius;
    float end_radius;
    float spin;
    float angle;
    float start_height;
    float end_height;
    float start_size;
    float end_size;
    unsigned int start_color;
    unsigned int end_color;
    float turn;
} Particle;

typedef struct Batch {
    struct Batch *previous;
    struct Batch *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Batch;

typedef struct {
    float m[4][4];
    Matrix camera;
    char pad_80[0x40];
    float center_x, center_y, center_z;
    float limit_x, limit_y;
    float scale_x, scale_y;
} View;

typedef struct {
    View *view;
    unsigned short width;
    unsigned short height;
} Settings;

extern "C" {
extern float sinf(float x);
extern float cosf(float x);
extern float sqrtf(float x);
extern float fmodf(float x, float y);

int func_06C768(Vertex *out, int capacity, Batch *head, Settings *settings);
}

static inline float Half(unsigned int value)
{
    return value * 0.5f;
}

static inline float Texel(unsigned int value)
{
    return value * 3.0517578125e-05f;
}

static inline void SetTexture(Vertex *vertex, unsigned int uv)
{
    vertex->u = uv & 0xFFFF;
    vertex->v = (uv >> 16) & 0xFFFF;
    vertex->q = 1.0f;
}

static inline void SetScaledTexture(Vertex *vertex, unsigned int uv)
{
    vertex->u = Texel(uv & 0xFFFF);
    vertex->v = Texel((uv >> 16) & 0xFFFF);
    vertex->q = 1.0f;
}

static inline void ClearColor(Vertex *vertex)
{
    vertex->r = 0.0f;
    vertex->g = 0.0f;
    vertex->b = 0.0f;
    vertex->a = 0.0f;
}

static inline void SetColor(Vertex *vertex, unsigned int color)
{
    vertex->r = Half(color & 0xFF);
    vertex->g = Half((color & 0xFF00) >> 8);
    vertex->b = Half((color & 0xFF0000) >> 16);
    vertex->a = Half((color & 0xFF000000) >> 24);
}

static inline void SetPosition(Vertex *vertex, float x, float y, float z)
{
    vertex->x = x;
    vertex->y = y;
    vertex->z = z;
    vertex->w = 1.0f;
}

static inline void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline void Add(Vec3 *out, const Vec3 *a)
{
    out->x += a->x;
    out->y += a->y;
    out->z += a->z;
}

static inline void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Scale(Vec3 *out, float by)
{
    out->x *= by;
    out->y *= by;
    out->z *= by;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void SetLength(Vec3 *v, float length)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.384185791015625e-07f))
        Scale(v, length / Sqrt(square));
}

static inline float WrapAngle(float angle)
{
    float r = fmodf(angle, 6.2831854820251465f);

    if (r < -3.1415927410125732f)
        r += 6.2831854820251465f;
    else if (r >= 3.1415927410125732f)
        r -= 6.2831854820251465f;
    return r;
}

static inline float Mix(float a, float b, float t)
{
    return (b - a) * t + a;
}

static inline unsigned int MixColors(unsigned int a, unsigned int b, float t)
{
    float s = 1.0f - t;
    int c0 = (int)((a & 0xFF) * s + (b & 0xFF) * t);
    int c1 = (int)(((a >> 8) & 0xFF) * s + ((b >> 8) & 0xFF) * t);
    int c2 = (int)(((a >> 16) & 0xFF) * s + ((b >> 16) & 0xFF) * t);
    int c3 = (int)(((a >> 24) & 0xFF) * s + ((b >> 24) & 0xFF) * t);

    return (c3 << 24) | (c2 << 16) | (c1 << 8) | c0;
}

static inline void SetVertex(Vertex *v, unsigned int uv, unsigned int color, int x, int y, int z)
{
    SetTexture(v, uv);
    SetColor(v, color);
    SetPosition(v, x, y, z);
}

static inline void SetClearVertex(Vertex *v, unsigned int uv, int x, int y, int z)
{
    SetTexture(v, uv);
    ClearColor(v);
    SetPosition(v, x, y, z);
}

static inline void SetScaledVertex(Vertex *v, unsigned int uv, unsigned int color, int x, int y, int z)
{
    SetScaledTexture(v, uv);
    SetColor(v, color);
    SetPosition(v, x, y, z);
}

static inline void SetClearScaledVertex(Vertex *v, unsigned int uv, int x, int y, int z)
{
    SetScaledTexture(v, uv);
    ClearColor(v);
    SetPosition(v, x, y, z);
}

static inline void SetFirstVertex(Vertex *v, unsigned int color, int x, int y, int z)
{
    v->u = 0.0f;
    v->v = 0.0f;
    v->q = 1.0f;
    SetColor(v, color);
    SetPosition(v, x, y, z);
}

static inline void SetFirstClearVertex(Vertex *v, int x, int y, int z)
{
    v->u = 0.0f;
    v->v = 0.0f;
    v->q = 1.0f;
    ClearColor(v);
    SetPosition(v, x, y, z);
}

/* Projects a turned square and skips it when it is behind the camera or completely off the screen. */
#define PROJECT_SQUARE(position, size, cosine, sine)                                                         \
    do {                                                                                                     \
        float clip_x, clip_y, clip_z, clip_w, inverse, screen_x, screen_y, screen_z;                         \
        float radius, half_width, half_height, width_c, width_s, height_c, height_s, distance_x, distance_y; \
        clip_x = position.x * m00 + position.y * m10 + position.z * m20 + m30;                               \
        clip_y = position.x * m01 + position.y * m11 + position.z * m21 + m31;                               \
        clip_z = position.x * m02 + position.y * m12 + position.z * m22 + m32;                               \
        clip_w = position.x * m03 + position.y * m13 + position.z * m23 + m33;                               \
        if (clip_w < size)                                                                                   \
            goto next;                                                                                       \
        inverse = 1.0f / clip_w;                                                                             \
        screen_x = clip_x * inverse;                                                                         \
        screen_y = clip_y * inverse;                                                                         \
        screen_z = clip_z * inverse;                                                                         \
        radius = size * inverse;                                                                             \
        half_width = scale_x * radius;                                                                       \
        half_height = scale_y * radius;                                                                      \
        width_c = cosine * half_width;                                                                       \
        width_s = sine * half_width;                                                                         \
        height_c = cosine * half_height;                                                                     \
        height_s = sine * half_height;                                                                       \
        distance_x = __builtin_fabsf(screen_x) - __builtin_fabsf(width_c) - __builtin_fabsf(width_s);        \
        distance_y = __builtin_fabsf(screen_y) - __builtin_fabsf(height_s) - __builtin_fabsf(height_c);      \
        x0 = center_x + screen_x - width_c - width_s;                                                        \
        y0 = center_y + screen_y - height_s + height_c;                                                      \
        x1 = center_x + screen_x - width_c + width_s;                                                        \
        y1 = center_y + screen_y - height_s - height_c;                                                      \
        x2 = center_x + screen_x + width_c - width_s;                                                        \
        y2 = center_y + screen_y + height_s + height_c;                                                      \
        x3 = center_x + screen_x + width_c + width_s;                                                        \
        y3 = center_y + screen_y + height_s - height_c;                                                      \
        depth = center_z + screen_z;                                                                         \
        if (limit_x < distance_x || limit_y < distance_y)                                                    \
            goto next;                                                                                       \
    } while (0)

/* Writes the strip of one square; the first and the last corner are repeated in a clear color. */
#define SET_SQUARE(vertex, SET, CLEAR, color)            \
    do {                                                 \
        Vertex *v = vertex;                              \
                                                         \
        do { /* FAKEMATCH: the do { } while (0) group inside this macro only steers the compiler; without it 33 of 1805 words differ */ \
            SetFirstClearVertex(v, x0, y0, depth);       \
        } while (0);                                     \
        do {                                             \
            SetFirstVertex(v + 1, color, x0, y0, depth); \
        } while (0);                                     \
        do { /* FAKEMATCH: the do { } while (0) group inside this macro only steers the compiler; without it 210 of 1805 words differ */ \
            SET(v + 2, bottom, color, x1, y1, depth);    \
        } while (0);                                     \
        do { /* FAKEMATCH: the do { } while (0) group inside this macro only steers the compiler; without it 30 of 1805 words differ */ \
            SET(v + 3, right, color, x2, y2, depth);     \
        } while (0);                                     \
        do { /* FAKEMATCH: the do { } while (0) group inside this macro only steers the compiler; without it the code is 8 bytes shorter */ \
            SET(v + 4, corner_uv, color, x3, y3, depth); \
        } while (0);                                     \
        do { /* FAKEMATCH: the do { } while (0) group inside this macro only steers the compiler; without it the code is 8 bytes shorter */ \
            CLEAR(v + 5, corner_uv, x3, y3, depth);      \
        } while (0);                                     \
    } while (0);                                         \
    vertex += 6

int func_06C768(Vertex *out, int capacity, Batch *head, Settings *settings)
{
    View *view = settings->view;
    Matrix *camera = &view->camera;
    Vertex *vertex = out;
    Vertex *end = out + capacity;
    unsigned int right = settings->width;
    unsigned int bottom = settings->height << 16;
    unsigned int corner_uv = right | bottom;
    float center_x = view->center_x, center_y = view->center_y, center_z = view->center_z;
    float limit_x = view->limit_x, limit_y = view->limit_y;
    float scale_x = view->scale_x, scale_y = view->scale_y;
    float m00 = view->m[0][0], m01 = view->m[0][1], m02 = view->m[0][2], m03 = view->m[0][3];
    float m10 = view->m[1][0], m11 = view->m[1][1], m12 = view->m[1][2], m13 = view->m[1][3];
    float m20 = view->m[2][0], m21 = view->m[2][1], m22 = view->m[2][2], m23 = view->m[2][3];
    float m30 = view->m[3][0], m31 = view->m[3][1], m32 = view->m[3][2], m33 = view->m[3][3];
    Batch *batch;

    for (batch = head->next; batch != head; batch = batch->next) {
        int room = end - vertex;

        if (room < batch->count * 6) {
            batch->count = room / 6;
            if (batch->count == 0)
                continue;
        }
        Particle *first = batch->particles + batch->first;
        Particle *last = first + batch->count;
        Particle *particle = first;
        Vec3 center;

        Copy(&center, &particle->owner->matrix->position);
        do {
            float age = particle->age;
            Vec3 position;

            if (age > 1.0f) {
                float extra = age - 1.0f;
                float roll = WrapAngle(particle->turn * age);
                float angle = particle->angle;

                angle = WrapAngle(angle);
                float distance = particle->end_radius;

                position.x = sinf(angle) * distance;
                position.z = cosf(angle) * distance;
                position.y = particle->end_height;
                Add(&position, &center);
                Vec3 direction;
                Subtract(&direction, &camera->position, &position);
                SetLength(&direction, extra * 3.5f);
                Add(&position, &direction);
                float size = Mix(particle->end_size, 0.35f, extra);
                unsigned int color;

                if (extra < 0.5f)
                    color = MixColors(particle->end_color, 0x28282828, extra + extra);
                else
                    color = MixColors(0x28282828, 0, (extra - 0.5f) * 2.0f);
                int x0, y0, x1, y1, x2, y2, x3, y3, depth;
                float cosine = cosf(roll);
                float sine = sinf(roll);
                PROJECT_SQUARE(position, size, cosine, sine);
                SET_SQUARE(vertex, SetVertex, SetClearVertex, color);
            } else {
                float rest = 1.0f - age;
                float roll = WrapAngle(particle->turn * age);
                float angle = particle->spin * rest + particle->angle;

                angle = WrapAngle(angle);
                float distance = Mix(particle->start_radius, particle->end_radius, age);

                position.x = sinf(angle) * distance;
                position.z = cosf(angle) * distance;
                position.y = Mix(particle->start_height, particle->end_height, age);
                Add(&position, &center);
                float size = Mix(particle->start_size, particle->end_size, age);
                unsigned int color = MixColors(particle->start_color, particle->end_color, age);
                int x0, y0, x1, y1, x2, y2, x3, y3, depth;
                float cosine = cosf(roll);
                float sine = sinf(roll);
                PROJECT_SQUARE(position, size, cosine, sine);
                SET_SQUARE(vertex, SetScaledVertex, SetClearScaledVertex, color);
            }
        next:
            particle++;
        } while (particle != last);
        batch->count = last - first;
        batch->first = first - batch->particles;
    }
    return vertex - out;
}
