/* RAC5 role
 * Symbol: func_076230
 * Name: DrawWobblingGlow
 * Kind: descriptive
 * Subsystem: Effects / Screen glow
 * Confidence: high
 * Behavior: Draws a glow at an effect record's object. It takes the point
 *   one unit from the object toward the viewer, projects it to the screen and
 *   stops when the point is behind the camera or off the screen. Then it
 *   reserves fourteen vertices, writes twelve rim vertices around that point
 *   whose texture position wobbles with a sine of the time, repeats the first
 *   rim vertex to close the ring and writes the centre vertex. The centre uses
 *   the first color and the rim the second.
 * Evidence: The accepted caller LEVEL_05_076E98 passes the shape, the timing
 *   and the two colors of the same record. D_002260C0 and D_002260F0 are the
 *   twelve-step sine and cosine tables that LEVEL_05:0x075D48 fills, and
 *   func_095FD0 queues the vertices of the draw buffer at D_002884C8.
 *   func_0011D8 returns the viewer object or zero, then D_00206CC0 is used.
 *   The gameplay name of the effect is not established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x076230; one complete USA placement
 */

/* LEVEL_05.REL:0x076230 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float u;
    float v;
    float q;
    float unused_0C;
    float r;
    float g;
    float b;
    float a;
    float x;
    float y;
    float z;
    float w;
} Vertex;

typedef struct CameraRecord {
    float m[16];
    unsigned char pad_40[0x80];
    Vec3 center;
} CameraRecord;

typedef struct Actor {
    unsigned char pad_00[0x30];
    Vec3 position;
} Actor;

typedef struct EffectShape {
    float height;
    float width;
    unsigned char pad_08[0xC];
    float wave_rate;
    float wave_size;
} EffectShape;

typedef struct EffectTiming {
    unsigned char pad_00[8];
    float phase;
} EffectTiming;

typedef struct {
    Actor *actor;
    int unk_04;
    float lift;
    const EffectShape *shape;
    const EffectTiming *timing;
    unsigned int firstColor;
    unsigned int secondColor;
} EffectRecord;

extern const int D_001FF878[];
extern const int D_001FF8A0[];
extern Actor D_00206CC0;
extern Vec3 D_00206D88;
extern float D_002260C0[];
extern float D_002260F0[];
extern int D_002884C8[];
extern int D_002884D0[];
extern int D_002884E8[];
extern int D_002884F0[];
extern int D_002884F8[];

extern float sqrtf(float x);
extern float sinf(float x);
extern char *func_0011D8(void);
extern int func_095FD0(int vertices, int count, int state, int kind, int e, void *mesh, unsigned int view);
extern unsigned int func_1DA670(float x);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 2.3841858e-07f)
        return;
    scale = 1.0f / Sqrt(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline Actor *GetViewer(void)
{
    return func_0011D8() ? (Actor *)func_0011D8() : &D_00206CC0;
}

static inline Vertex *Allocate(int count, int format)
{
    int mask = D_001FF8A0[(format >> 2) & 15] - 1;
    int start = D_002884C8[0];
    int address = (start + mask) & ~mask;
    int space = D_002884D0[0] - (address - start);
    int size = count * D_001FF878[(format >> 2) & 15];

    if (space < size)
        return 0;
    D_002884F8[0] = -1;
    D_002884D0[0] = space - size;
    D_002884C8[0] = address + size;
    D_002884E8[0] = 0;
    D_002884F0[0] = 0;
    if (!func_095FD0(address, count, format, 14, 0, 0, 0))
        return 0;
    return (Vertex *)address;
}

static inline float Row(float x, float y, float z, float w, float a, float b, float c, float d)
{
    return x * a + y * b + z * c + w * d;
}

/* Transforms a point to the screen; leaves the function when the point is behind the camera. */
#define PROJECT(px, py, pz, ox, oy, oz) \
    do { \
        float tx = Row((px), (py), (pz), 1.0f, m00, m10, m20, m30); \
        float ty = Row((px), (py), (pz), 1.0f, m01, m11, m21, m31); \
        float tz = Row((px), (py), (pz), 1.0f, m02, m12, m22, m32); \
        float w = Row((px), (py), (pz), 1.0f, m03, m13, m23, m33); \
        float inverse; \
        if (w < 0.1f) \
            return; \
        inverse = 1.0f / w; \
        (ox) = (int)(center_x + tx * inverse); \
        (oy) = (int)(center_y + ty * inverse); \
        (oz) = (int)(center_z + tz * inverse); \
    } while (0)

/* Writes one vertex of the glow. */
#define PUT_VERTEX(slot, tuv, tint, px, py, pz) \
    do { \
        Vertex *vertex = (slot); \
        vertex->u = ((tuv) & 0xFFFF); \
        vertex->v = (((tuv) >> 16) & 0xFFFF); \
        vertex->q = 1.0f; \
        vertex->r = ((tint) & 0xFF) * 0.5f; \
        vertex->g = (((tint) & 0xFF00) >> 8) * 0.5f; \
        vertex->b = (((tint) & 0xFF0000) >> 16) * 0.5f; \
        vertex->a = (((tint) & 0xFF000000) >> 24) * 0.5f; \
        vertex->x = (px); \
        vertex->y = (py); \
        vertex->z = (pz); \
        vertex->w = 1.0f; \
    } while (0)

void func_076230(CameraRecord *camera, EffectRecord *effect, const EffectShape *shape, const EffectTiming *timing, unsigned int firstColor, unsigned int secondColor)
{
    Vec3 forward;
    Vec3 base;
    Vec3 right;
    Vec3 up;
    float waves[6];
    float width;
    float height;
    float screen_x;
    float screen_y;
    float screen_z;
    float x;
    float y;
    float z;
    float m00, m01, m02, m03;
    float m10, m11, m12, m13;
    float m20, m21, m22, m23;
    float m30, m31, m32, m33;
    float center_x, center_y, center_z;
    Vertex *vertices;
    float wave;
    unsigned int uv;
    unsigned int i;

    Sub(&forward, &GetViewer()->position, &effect->actor->position);
    Normalize(&forward);
    Add(&base, &effect->actor->position, &forward);
    Cross(&right, &D_00206D88, &forward);
    Normalize(&right);
    width = shape->width;
    height = shape->height;
    center_x = camera->center.x;
    center_y = camera->center.y;
    center_z = camera->center.z;
    m00 = camera->m[0];
    m01 = camera->m[1];
    m02 = camera->m[2];
    m03 = camera->m[3];
    m10 = camera->m[4];
    m11 = camera->m[5];
    m12 = camera->m[6];
    m13 = camera->m[7];
    m20 = camera->m[8];
    m21 = camera->m[9];
    m22 = camera->m[10];
    m23 = camera->m[11];
    m30 = camera->m[12];
    m31 = camera->m[13];
    m32 = camera->m[14];
    m33 = camera->m[15];
    Cross(&up, &forward, &right);
    x = base.x;
    y = base.y;
    z = base.z;
    PROJECT(x, y, z, screen_x, screen_y, screen_z);
    if (screen_x > 512.0f || screen_x < 0.0f || screen_y > 416.0f || screen_y < 0.0f)
        return;
    vertices = Allocate(14, 0x67FD10C6);
    vertices++;
    for (i = 0; i < 12; i++) {
        float px;
        float py;
        float pz;
        float side;
        float rise;
        int v;

        if (i < 6) {
            waves[i] = sinf(D_002260F0[i] * shape->wave_rate + timing->phase) * shape->wave_size;
            wave = waves[i];
        } else {
            wave = waves[i - 6];
        }
        side = D_002260C0[i] * width;
        rise = D_002260F0[i] * height;
        x = base.x + right.x * side + up.x * rise;
        y = base.y + right.y * side + up.y * rise + effect->lift;
        z = base.z + right.z * side + up.z * rise;
        PROJECT(x, y, z, px, py, pz);
        if (px > 512.0f)
            uv = 512;
        else if (px < 0.0f)
            uv = 0;
        else
            uv = (int)(px * 0.25f + wave);
        if (py > 416.0f)
            v = 416;
        else if (py < 0.0f)
            v = 0;
        else
            v = (int)(py * 0.30769232f);
        uv |= v << 16;
        PUT_VERTEX(&vertices[i], uv, secondColor, px, py, pz);
    }
    vertices[12] = vertices[0];
    uv = func_1DA670(screen_x * 0.25f + wave);
    uv |= func_1DA670(screen_y * 0.30769232f) << 16;
    PUT_VERTEX(&vertices[-1], uv, firstColor, screen_x, screen_y, screen_z);
}
