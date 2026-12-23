/* RAC5 role
 * Symbol: func_15F980
 * Name: BuildBeamStrip
 * Kind: inferred
 * Subsystem: Effects / Beam
 * Confidence: high
 * Behavior: Builds the vertices of a beam between two points and returns
 *   their number, or 0 when the particle ring is empty or fewer than four
 *   vertices fit. For every particle of the ring it interpolates a point on
 *   the line, turns the ribbon toward the camera, takes the width from a
 *   start, middle and end width, and moves the point by a wave and by random
 *   jitter. The texture scrolls with the length of the beam, and one
 *   transparent vertex closes the strip at each end.
 * Evidence: func_0D71C0 returns the first live particle of the ring, the
 *   owner supplies the time, the glow, the width and the range, and D_001CE2C8
 *   is the up vector. Four pointers in the data of the level refer to the
 *   function next to beam style values; the names of the styles are not
 *   established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x15F980; one complete USA placement
 */

/* LEVEL_18.REL:0x15F980 */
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
    float s;
    float t;
    float q;
    float pad_0C;
    float color[4];
    Vec4 position;
} Vertex;

typedef struct {
    char pad_00[4];
    float fraction;
    char pad_08[0x0C];
} Particle;

typedef struct Node {
    struct Node *prev;
    struct Node *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Node;

typedef struct {
    float start_width;
    float width;
    float taper;
    float end_width;
    unsigned int color;
    float repeat;
    float scroll;
    float edge;
    float lift;
    float edge_jitter;
    Vec3 jitter;
    Vec3 wave;
    Vec3 wave_speed;
    Vec3 wave_step;
} Style;

typedef struct {
    char pad_00[0x130];
    float time;
    float distance;
    char pad_138[4];
    float width;
    float glow;
    float range;
} Shot;

typedef struct {
    char pad_00[0x58];
    Shot *shot;
} Object;

typedef struct {
    const Vec3 *start;
    const Vec3 *end;
    float scroll;
    Style *style;
    Object *owner;
} Beam;

typedef struct {
    Node ring;
    char pad_10[4];
    Beam beam;
} Group;

typedef struct {
    char pad_00[0x70];
    Vec3 position;
} Camera;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
} Basis;

extern const Vec3 D_001CE2C8;

extern int rand(void);
extern float sinf(float x);
extern float sqrtf(float x);
extern float fmodf(float x, float y);
extern int func_0D71C0(void **output, Node *head, int stride, int float_offset);
extern unsigned int func_1981B8(float value);

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(Vec3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void Multiply(Vec3 *out, float s, const Vec3 *a)
{
    out->x = s * a->x;
    out->y = s * a->y;
    out->z = s * a->z;
}

static __inline__ float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Normalize(Vec3 *v)
{
    float squared = LengthSquared(v);

    if (squared < 2.3841858e-07f)
        return;
    Scale(v, 1.0f / sqrtf(squared));
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float DistanceSquared(const Vec3 *a, const Vec3 *b)
{
    float x = b->x - a->x;
    float y = b->y - a->y;
    float z = b->z - a->z;

    return x * x + y * y + z * z;
}

static __inline__ void AnglesToRadians(Vec3 *out, const Vec3 *in)
{
    out->x = in->x * 3.1415927f / 180.0f;
    out->y = in->y * 3.1415927f / 180.0f;
    out->z = in->z * 3.1415927f / 180.0f;
}

static __inline__ void SpeedToRadians(Vec3 *out, const Vec3 *in)
{
    out->x = in->x * 3.1415927f / 180.0f * 0.033333335f;
    out->y = in->y * 3.1415927f / 180.0f * 0.033333335f;
    out->z = in->z * 3.1415927f / 180.0f * 0.033333335f;
}

static __inline__ float WrapAngle(float angle)
{
    angle = fmodf(angle, 6.2831855f);
    if (angle < -3.1415927f)
        angle += 6.2831855f;
    else if (angle >= 3.1415927f)
        angle -= 6.2831855f;
    return angle;
}

static __inline__ void WrapAngles(Vec3 *angles)
{
    angles->x = WrapAngle(angles->x);
    angles->y = WrapAngle(angles->y);
    angles->z = WrapAngle(angles->z);
}

static __inline__ float RandomTo(float range)
{
    return range * ((float)rand() * 4.656613e-10f);
}

static __inline__ float Random(float low, float high)
{
    return low + RandomTo(high - low);
}

static __inline__ float Lerp(float a, float b, float t)
{
    return a + (b - a) * t;
}

static __inline__ void LerpPoint(Vec3 *out, const Vec3 *a, const Vec3 *b, float t)
{
    out->x = (b->x - a->x) * t + a->x;
    out->y = (b->y - a->y) * t + a->y;
    out->z = (b->z - a->z) * t + a->z;
}

static __inline__ void SetColor(Vertex *vertex, unsigned int color)
{
    vertex->color[0] = (color & 0xFF) * 0.5f;
    vertex->color[1] = ((color & 0xFF00) >> 8) * 0.5f;
    vertex->color[2] = ((color & 0xFF0000) >> 16) * 0.5f;
    vertex->color[3] = ((color & 0xFF000000) >> 24) * 0.5f;
}

#define PUT_VERTEX(vertex, u, v, colour, px, py, pz) \
    do { \
        Vertex *put = (vertex); \
\
        put->s = (u); \
        put->t = (v); \
        put->q = 1.0f; \
        SetColor(put, (colour)); \
        put->position.x = (px); \
        put->position.y = (py); \
        put->position.z = (pz); \
        put->position.w = 1.0f; \
    } while (0)

#define PUT_END_VERTEX(vertex, px, py, pz) \
    do { \
        Vertex *put = (vertex); \
\
        put->s = 0.0f; \
        put->t = 0.0f; \
        put->q = 1.0f; \
        put->color[0] = 0.0f; \
        put->color[1] = 0.0f; \
        put->color[2] = 0.0f; \
        put->color[3] = 0.0f; \
        put->position.x = (px); \
        put->position.y = (py); \
        put->position.z = (pz); \
        put->position.w = 1.0f; \
    } while (0)

int func_15F980(Vertex *vertices, int capacity, Group *group, Camera **camera)
{
    void *found[2];
    Basis basis;
    Vec3 wave_step;
    Vec3 wave_speed;
    Vec3 phase;
    Vec3 wave;
    Vec3 position;
    Vec3 swing;
    Node *node;
    Particle *particle;
    Beam *beam;
    Shot *shot;
    Style *style;
    Vertex *out;
    Vertex *limit;
    unsigned int color;
    float s;
    float edge;
    float squared;
    float length;
    float time;
    float last_x;
    float last_y;
    float last_z;

    if (!func_0D71C0(found, &group->ring, sizeof(Particle), 0))
        return 0;
    node = found[0];
    particle = found[1];
    beam = &group->beam;
    shot = beam->owner->shot;
    limit = &vertices[capacity - 1];
    if (capacity < 4)
        return 0;
    color = beam->style->color & 0xFFFFFF;
    color |= func_1981B8((beam->style->color >> 24) * shot->glow) << 24;
    Subtract(&basis.forward, beam->end, beam->start);
    Normalize(&basis.forward);
    Copy(&basis.up, &D_001CE2C8);
    Cross(&basis.right, &basis.up, &basis.forward);
    PUT_END_VERTEX(vertices, beam->start->x, beam->start->y, beam->start->z);
    out = vertices + 1;
    style = beam->style;
    last_y = 0.0f;
    last_x = 0.0f;
    last_z = 0.0f;
    time = shot->time;
    beam->scroll -= style->scroll;
    if (beam->scroll < 1.0f)
        beam->scroll += 1.0f;
    s = beam->scroll;
    edge = beam->style->edge;
    AnglesToRadians(&wave_step, &style->wave_step);
    SpeedToRadians(&wave_speed, &style->wave_speed);
    Multiply(&phase, time, &wave_speed);
    WrapAngles(&phase);
    Copy(&wave, &style->wave);
    squared = DistanceSquared(beam->start, beam->end);
    length = sqrtf(squared);
    {
        float scale = length * 4.0f / shot->range;

        for (;;) {
            int count = (limit - out) / 2;
            Particle *end;

            count = count < node->count ? count : node->count;
            end = &particle[count];
            while (particle != end) {
                float dx;
                float dy;
                float dz;
                float side_x;
                float side_y;
                float side_z;
                float along;
                float width;
                float lift;
                float x;
                float y;
                float z;
                float offset_x;
                float offset_y;
                float offset_z;
                float center_x;
                float center_y;
                float center_z;
                float edge_x;
                float edge_y;
                float edge_z;
                float front_x;
                float front_y;
                float front_z;
                float t;

                LerpPoint(&position, beam->start, beam->end, particle->fraction);
                x = position.x;
                y = position.y;
                z = position.z;
                dx = x - (*camera)->position.x;
                dy = y - (*camera)->position.y;
                dz = z - (*camera)->position.z;
                side_z = dx * basis.forward.y - dy * basis.forward.x;
                side_x = dy * basis.forward.z - dz * basis.forward.y;
                side_y = dz * basis.forward.x - dx * basis.forward.z;
                squared = side_x * side_x + side_y * side_y + side_z * side_z;
                along = length * particle->fraction;
                width = style->start_width;
                if (length < style->taper) {
                    float half = length * 0.5f;

                    if (along < half)
                        width = Lerp(width, style->width, along / half);
                    else
                        width = Lerp(style->width, style->end_width, (along - half) / half);
                } else if (along < style->taper) {
                    width = Lerp(width, style->width, along / style->taper);
                } else {
                    width = Lerp(style->width, style->end_width, (along - style->taper) / (length - style->taper));
                }
                width *= shot->width;
                if (squared > 1.0000001e-06f)
                    width /= sqrtf(squared);
                lift = style->lift;
                basis.right.x = side_x;
                basis.right.y = side_y;
                basis.right.z = side_z;
                Normalize(&basis.right);
                Cross(&basis.up, &basis.right, &basis.forward);
                center_x = x + lift * basis.up.x;
                center_y = y + lift * basis.up.y;
                center_z = z + lift * basis.up.z;
                swing.x = sinf(phase.x);
                swing.y = sinf(phase.y);
                swing.z = sinf(phase.z);
                swing.x *= wave.x;
                swing.y *= wave.y;
                swing.z *= wave.z;
                offset_x = Random(-style->jitter.x, style->jitter.x) + swing.x;
                offset_y = Random(-style->jitter.y, style->jitter.y) + swing.y;
                offset_z = Random(-style->jitter.z, style->jitter.z) + swing.z;
                center_x += basis.right.x * offset_x + basis.forward.x * offset_z + basis.up.x * offset_y;
                center_y += basis.right.y * offset_x + basis.forward.y * offset_z + basis.up.y * offset_y;
                center_z += basis.right.z * offset_x + basis.forward.z * offset_z + basis.up.z * offset_y;
                edge_x = side_x * width;
                edge_y = side_y * width;
                edge_z = side_z * width;
                front_x = center_x + edge_x;
                front_y = center_y + edge_y;
                front_z = center_z + edge_z;
                last_x = center_x - edge_x;
                last_y = center_y - edge_y;
                last_z = center_z - edge_z;
                t = Random(s - style->edge_jitter, s + style->edge_jitter);
                PUT_VERTEX(&out[0], 0.0f, s, color, front_x, front_y, front_z);
                PUT_VERTEX(&out[1], edge, t, color, last_x, last_y, last_z);
                out += 2;
                s += beam->style->repeat * scale;
                phase.x += wave_step.x;
                phase.y += wave_step.y;
                phase.z += wave_step.z;
                WrapAngles(&phase);
                particle++;
            }
            node = node->next;
            if (node == &group->ring)
                break;
            particle = node->particles + node->first;
        }
    }
    PUT_END_VERTEX(out, last_x, last_y, last_z);
    out++;
    return out - vertices;
}
