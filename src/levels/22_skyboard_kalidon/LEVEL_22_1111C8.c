/* RAC5 role
 * Symbol: func_1111C8
 * Name: DrawExpandingRings
 * Kind: descriptive
 * Subsystem: Skyboard race / Effects
 * Confidence: medium
 * Behavior: Draws two rings around an object when its settings and state
 *   exist and its alpha factor is positive. When the progress value is above
 *   85 it first scales the alpha factor by the remaining part up to 100. For
 *   each ring it advances a phase of 5 units by 1/30, wraps it, takes a size
 *   that grows from 1.5 to the size of the settings during the first 40
 *   percent, and a color that goes from 0x80202000 to 0x20202020 in that part
 *   and from there to 0x00FF0000 in the rest. The object matrix scaled by that
 *   size is given its position and drawn through func_089630 for each enabled
 *   slot.
 * Evidence: func_0FFBB0 is the copy of a matrix with scaled axes and the
 *   mesh pointers come from the record D_002E7278. The alpha factor is
 *   multiplied again on every call above 85. What kind of object owns the
 *   rings is not known.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x1111C8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x1111C8 */
typedef struct Vec2 {
    float x;
    float y;
} Vec2;

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Frame {
    Vec3 right;
    Vec3 up;
    Vec3 front;
    Vec3 position;
} Frame;

typedef struct State {
    char pad000[0x1D0];
    float phase[2];
    char pad1D8[0x10];
    float progress;
    char pad1EC[0x1C];
    float alpha;
} State;

typedef struct Settings {
    float size;
} Settings;

typedef struct Actor {
    char pad00[0x30];
    Vec3 position;
    char pad3C[0x18];
    Settings *settings;
    State *state;
} Actor;

typedef struct DrawInfo {
    int flags;
    Frame *frame;
    Vec2 offset;
    Vec2 scroll;
    unsigned int color;
} DrawInfo;

typedef struct Assets {
    char pad000[0x144];
    void *texture;
    char pad148[4];
    void *vertices;
    void *indices;
} Assets;

extern Assets D_002E7278;
extern unsigned int D_001557F4;
extern int D_001F21E8[2];
extern int D_001F21F0[2];
extern int D_001F21F8[2];

extern float fmodf(float x, float y);
extern float fabsf(float x);
extern void *memset(void *p, int c, unsigned int n);
extern void func_0FFBB0(Frame *out, Actor *actor, int unused, float x, float y, float z);
extern int func_089630(void *vertices, void *indices, void *texture, int a, int b, DrawInfo *info, unsigned int slot);

static inline void Clear(Vec2 *v)
{
    memset(v, 0, sizeof(*v));
}

static inline float Clamp(float x, float low, float high)
{
    float top = 2.0f * high;
    float twice = x + low + fabsf(low - x);

    return (twice + top - fabsf(top - twice)) * 0.25f;
}

static inline unsigned int PackColor(int alpha, int red, int green, int blue)
{
    return (alpha << 24) | (red << 16) | (green << 8) | blue;
}

static inline unsigned int LerpColor(unsigned int a, unsigned int b, float t)
{
    float s = 1.0f - t;
    int blue = (int)((a & 0xFF) * s + (b & 0xFF) * t);
    int green = (int)(((a >> 8) & 0xFF) * s + ((b >> 8) & 0xFF) * t);
    int red = (int)(((a >> 16) & 0xFF) * s + ((b >> 16) & 0xFF) * t);
    int alpha = (int)(((a >> 24) & 0xFF) * s + ((b >> 24) & 0xFF) * t);

    return PackColor(alpha, red, green, blue);
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Draw(void *vertices, void *indices, void *texture, DrawInfo *info)
{
    unsigned int i;

    for (i = 0; i < 1; i++) {
        if (D_001557F4 & (1 << i)) {
            D_001F21E8[i] = 0;
            D_001F21F0[i] = 0;
            D_001F21F8[i] = -1;
            func_089630(vertices, indices, texture, 0, 0, info, i);
        }
    }
}

void func_1111C8(Actor *actor)
{
    Settings *settings = actor->settings;
    State *state = actor->state;
    Frame frame;
    Vec2 offset;
    Vec2 scroll;
    int i;

    Clear(&offset);
    Clear(&scroll);
    if (settings == 0 || state == 0)
        return;
    if (state->alpha <= 0.0f)
        return;
    if (state->progress > 85.0f)
        state->alpha *= (100.0f - state->progress) / 15.0f;
    for (i = 0; i < 2; i++) {
        DrawInfo info;
        float t;
        float u;
        float size;
        unsigned int color;

        state->phase[i] += 0.03333333507180214f;
        state->phase[i] = fmodf(state->phase[i], 5.0f);
        t = state->phase[i] / 5.0f;
        u = t / 0.4f;
        size = Clamp(u, 0.0f, 1.0f);
        size = (settings->size - 1.5f) * size + 1.5f;
        if (t >= 0.4f) {
            float v = (t - 0.4f) / 0.6f;

            color = LerpColor(0x20202020, 0x00FF0000, v);
        } else {
            color = LerpColor(0x80202000, 0x20202020, u);
        }
        color = (color & 0xFFFFFF) | ((int)(((color >> 24) & 0xFF) * state->alpha) << 24);
        func_0FFBB0(&frame, actor, 0, size, size, size);
        Copy(&frame.position, &actor->position);
        info.flags = 15;
        info.frame = &frame;
        info.offset = offset;
        info.scroll = scroll;
        info.color = color;
        {
            DrawInfo *draw = &info;

            Draw(D_002E7278.vertices, D_002E7278.indices, D_002E7278.texture, draw);
        }
    }
}
