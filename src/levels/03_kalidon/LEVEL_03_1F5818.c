/* RAC5 role
 * Symbol: func_1F5818
 * Name: UpdateAndDrawWavingRibbons
 * Kind: descriptive
 * Subsystem: Effects / Ribbons
 * Confidence: high
 * Behavior: Batch callback of a ribbon that waves between two points. Each
 *   frame it scrolls the texture, advances the phase of the wave, and counts
 *   down a timer that makes the ribbon take a flash color for a short random
 *   interval. It then computes every segment on a sine wave across the
 *   direction of the ribbon, lets the color of a segment blend toward the
 *   color of the previous one, and writes eight strip vertices for the ribbon
 *   and eight for a wider glow at the end of the draw buffer. At the end it
 *   submits the glow vertices. Returns the number of ribbon vertices, or 0
 *   when the ribbon is hidden.
 * Evidence: LEVEL_03:0x1F5600 registers this address with a record size of
 *   16, and the accepted LEVEL_03:0x1F5660 fills the same record: the position
 *   and axis pointers, the direction, the length, the settings and one random
 *   bend and amplitude per segment. func_11F1C0 is the accepted color blend,
 *   and func_0986F8 submits vertices of the buffer that D_002B7488 and
 *   D_002B7490 describe.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1F5818; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x1F5818 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned int count;
    float half_width;
    unsigned int color;
    char pad_0C[8];
    float frequency;
    float phase_speed;
    float scroll_speed;
    float texture_length;
    char pad_24[8];
    float blend;
    float flash_time;
    float flash_min;
    float flash_max;
    unsigned int flash_color;
    int state;
    unsigned int glow_color;
    float glow_width;
    unsigned char fixed_ends;
} Settings;

typedef struct {
    float bend;
    float amplitude;
    unsigned int color;
    int pad_0C;
} Segment;

typedef struct Batch {
    struct Batch *previous;
    struct Batch *next;
    Segment *records;
    unsigned short first;
    unsigned short count;
} Batch;

typedef struct {
    Batch batch;
    char pad_10[4];
    const Vec3 *position;
    const Vec3 *axis;
    Vec3 direction;
    float length;
    float phase;
    float scroll;
    float timer;
    const Settings *settings;
    unsigned char hidden;
} Ribbon;

typedef struct {
    float m[16];
    char pad_40[0x20];
    Vec3 forward;
} Camera;

typedef struct {
    const Camera *camera;
} View;

typedef struct {
    float u, v, q, pad_0C;
    float red, green, blue, alpha;
    float x, y, z, w;
} Vertex;

extern int D_0020EAF4;
extern int D_00229878[];
extern int D_002B7488[];
extern int D_002B7490[];
extern int D_002B74A8[];
extern int D_002B74B0[];
extern int D_002B74B8[];

extern int rand(void);
extern float fmodf(float x, float y);
extern float sinf(float x);
extern float sqrtf(float x);
extern int func_0986F8(int start, int count, int key, int state, int e, int f, unsigned int view);
extern unsigned int func_11F1C0(unsigned int color, unsigned int target, float blend);

#define SET_COLOR(vertex, color) \
    (vertex)->red = (float)((color) & 0xFF) * 0.5f; \
    (vertex)->green = (float)(((color) & 0xFF00) >> 8) * 0.5f; \
    (vertex)->blue = (float)(((color) & 0xFF0000) >> 16) * 0.5f; \
    (vertex)->alpha = (float)(((color) & 0xFF000000) >> 24) * 0.5f

/* Fills one 48-byte vertex. */
#define WRITE_VERTEX(vertex, address, left, top, color, px, py, pz) \
    do { \
        (vertex) = (address); \
        (vertex)->u = (left); \
        (vertex)->v = (top); \
        (vertex)->q = 1.0f; \
        SET_COLOR(vertex, color); \
        (vertex)->x = (px); \
        (vertex)->y = (py); \
        (vertex)->z = (pz); \
        (vertex)->w = 1.0f; \
    } while (0)

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float WrapAngle(float angle)
{
    angle = fmodf(angle, 6.2831855f);
    if (angle < 0.0f)
        angle += 6.2831855f;
    return angle;
}

/* Brings a value back into a range and returns it. */
static __inline__ float Wrap(float *value, float low, float high)
{
    float v = *value;

    if (v < low)
        v = *value = high - (low - v);
    else if (v > high)
        v = *value = v - high + low;
    return v;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * 4.656613e-10f);
}

static __inline__ void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *v, float k)
{
    Set(out, k * v->x, k * v->y, k * v->z);
}

static __inline__ void Negate(Vec3 *out, const Vec3 *v)
{
    Set(out, -v->x, -v->y, -v->z);
}

static __inline__ void SetLength(Vec3 *v, float length)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;
    float k;

    if (squared < 2.3841858e-07f)
        return;
    k = length / Sqrt(squared);
    Set(v, v->x * k, v->y * k, v->z * k);
}

static __inline__ void ResetState(unsigned int view)
{
    D_002B74A8[view] = 0;
    D_002B74B0[view] = 0;
    D_002B74B8[view] = -1;
}

static __inline__ void DrawLast(int count, int used, int key)
{
    unsigned int i;

    for (i = 0; i < 1; i++) {
        int active = D_0020EAF4 & (1 << i);

        if (active) {
            int end = D_002B7488[i] + D_002B7490[i];
            int size;

            ResetState(i);
            size = used * D_00229878[(key >> 2) & 15];
            D_002B7490[i] -= size;
            func_0986F8(end - size, count, key, 0, 0, 0, i);
        }
    }
}

static __inline__ void Flush(int count, const Settings *settings)
{
    int used = count;

    if (count)
        DrawLast(count, used, settings->state);
}

int func_1F5818(Vertex *vertices, int capacity, Ribbon *ribbon, const View *view)
{
    Vertex *out = vertices;
    Vertex *limit = vertices + capacity;
    const Settings *settings = ribbon->settings;
    float left;
    float right;
    unsigned int glow_color;
    float glow_width;
    unsigned int color;
    float step;
    const Vec3 *position;
    const Vec3 *axis;
    Vec3 side;
    Vec3 back;
    Vec3 half;
    Vec3 glow_half;
    Vec3 back_half;
    Vec3 glow_back_half;
    Vec3 whole;
    const Vec3 *span;
    Batch *batch;
    int count;

    ribbon->scroll += settings->scroll_speed;
    Wrap(&ribbon->scroll, 0.0f, 1.0f);
    left = ribbon->scroll;
    right = left + settings->texture_length;
    glow_width = settings->glow_width;
    glow_color = settings->glow_color;
    ribbon->phase += settings->phase_speed;
    ribbon->phase = WrapAngle(ribbon->phase);
    color = settings->color;
    ribbon->timer -= 0.033333335f;
    if (ribbon->timer < 0.0f) {
        color = settings->flash_color;
        if (ribbon->timer < -settings->flash_time)
            ribbon->timer = RandomRange(settings->flash_min, settings->flash_max);
    }
    if (ribbon->hidden)
        return 0;

    step = 1.0f / (float)settings->count;
    Cross(&side, &ribbon->direction, &view->camera->forward);
    SetLength(&side, settings->half_width);
    Scale(&half, &side, 0.5f);
    span = &whole;
    Negate(&back, &side);
    Scale(&glow_half, &half, glow_width);
    Scale(&back_half, &back, 0.5f);
    Scale(&glow_back_half, &back_half, glow_width);
    Scale(&whole, &ribbon->direction, ribbon->length);
    position = ribbon->position;
    axis = ribbon->axis;

    for (batch = ribbon->batch.next; batch != &ribbon->batch; batch = batch->next) {
        unsigned int room = limit - out;
        Vertex *glow;
        Segment *first;
        Segment *end;
        Segment *segment;
        unsigned int index;
        unsigned int last_color;
        Vertex top, bottom, glow_top, glow_bottom;

        if (room < batch->count * 8) {
            batch->count = room / 8;
            if (batch->count == 0)
                continue;
        }
        glow = (Vertex *)(D_002B7488[0] + D_002B7490[0]);
        glow -= settings->count * 8;
        first = batch->records + batch->first;
        end = first + batch->count;
        segment = first;
        index = 1;
        do {
            Vertex *vertex1, *vertex2, *vertex3, *vertex4, *vertex5, *vertex6;
            Vertex *vertex7, *vertex8, *vertex9, *vertex10, *vertex11, *vertex12;
            float end_x, end_y, end_z;
            float glow_end_x, glow_end_y, glow_end_z;
            unsigned int segment_color;
            unsigned int old_color;

            if (index == 1) {
                float x, y, z;
                float glow_x, glow_y, glow_z;

                segment->color = color;
                segment_color = color;
                if (settings->fixed_ends) {
                    x = position->x + half.x;
                    y = position->y + half.y;
                    z = position->z + half.z;
                    glow_x = position->x + glow_half.x;
                    glow_y = position->y + glow_half.y;
                    glow_z = position->z + glow_half.z;
                } else {
                    float wave = sinf(WrapAngle(settings->frequency + ribbon->phase)) * segment->amplitude;

                    x = position->x + axis->x * segment->bend + axis->x * wave;
                    y = position->y + axis->y * segment->bend + axis->y * wave;
                    z = position->z + axis->z * segment->bend + axis->z * wave;
                    glow_x = x + glow_half.x;
                    glow_y = y + glow_half.y;
                    glow_z = z + glow_half.z;
                    x += half.x;
                    y += half.y;
                    z += half.z;
                }
                WRITE_VERTEX(vertex1, out, left, 0.0f, color, x, y, z);
                WRITE_VERTEX(vertex2, out + 1, left, 0.0f, color, x, y, z);
                WRITE_VERTEX(vertex3, out + 2, left, 1.0f, color, x + back.x, y + back.y, z + back.z);
                WRITE_VERTEX(vertex4, out + 4, left, 0.0f, color, x, y, z);
                WRITE_VERTEX(vertex5, glow, left, 0.0f, glow_color, glow_x, glow_y, glow_z);
                WRITE_VERTEX(vertex6, glow + 1, left, 0.0f, glow_color, glow_x, glow_y, glow_z);
                WRITE_VERTEX(vertex7, glow + 2, left, 1.0f, glow_color, glow_x + back.x * glow_width, glow_y + back.y * glow_width, glow_z + back.z * glow_width);
                WRITE_VERTEX(vertex8, glow + 4, left, 0.0f, glow_color, glow_x, glow_y, glow_z);
            } else {
                segment_color = last_color;
                top.u = left;
                bottom.u = left;
                out[0] = top;
                out[1] = top;
                out[2] = bottom;
                out[4] = top;
                glow_top.u = left;
                glow_bottom.u = left;
                glow[0] = glow_top;
                glow[1] = glow_top;
                glow[2] = glow_bottom;
                glow[4] = glow_top;
            }
            old_color = segment->color;
            segment->color = func_11F1C0(old_color, segment_color, settings->blend);
            if (old_color != segment->color)
                segment_color = segment->color;
            if (settings->fixed_ends && index == settings->count) {
                float base_x, base_y, base_z;

                base_x = position->x + span->x;
                base_y = position->y + span->y;
                base_z = position->z + span->z;
                end_x = base_x + back_half.x;
                end_y = base_y + back_half.y;
                end_z = base_z + back_half.z;
                glow_end_x = base_x + glow_back_half.x;
                glow_end_y = base_y + glow_back_half.y;
                glow_end_z = base_z + glow_back_half.z;
            } else {
                float share = (float)index * step;
                float wave = sinf(WrapAngle(share * settings->frequency + ribbon->phase)) * segment->amplitude;

                end_x = position->x + span->x * share + axis->x * wave;
                end_y = position->y + span->y * share + axis->y * wave;
                end_z = position->z + span->z * share + axis->z * wave;
                glow_end_x = end_x + glow_back_half.x * segment->bend + glow_back_half.x;
                glow_end_y = end_y + glow_back_half.y * segment->bend + glow_back_half.y;
                glow_end_z = end_z + glow_back_half.z * segment->bend + glow_back_half.z;
                end_x += back_half.x * segment->bend + back_half.x;
                end_y += back_half.y * segment->bend + back_half.y;
                end_z += back_half.z * segment->bend + back_half.z;
            }
            WRITE_VERTEX(vertex9, &bottom, right, 1.0f, segment_color, end_x, end_y, end_z);
            WRITE_VERTEX(vertex10, &top, right, 0.0f, segment_color, end_x + side.x, end_y + side.y, end_z + side.z);
            last_color = segment_color;
            WRITE_VERTEX(vertex11, &glow_bottom, right, 1.0f, glow_color, glow_end_x, glow_end_y, glow_end_z);
            WRITE_VERTEX(vertex12, &glow_top, right, 0.0f, glow_color, glow_end_x + side.x * glow_width, glow_end_y + side.y * glow_width, glow_end_z + side.z * glow_width);
            out[3] = bottom;
            out[5] = top;
            out[6] = bottom;
            out[7] = bottom;
            glow[3] = glow_bottom;
            glow[5] = glow_top;
            glow[6] = glow_bottom;
            glow[7] = glow_bottom;
            out += 8;
            glow += 8;
            segment++;
            index++;
        } while (segment != end);
        batch->count = end - first;
        batch->first = first - batch->records;
    }
    count = out - vertices;
    Flush(count, settings);
    return count;
}
