/* RAC5 role
 * Symbol: func_17F0C8
 * Name: PlaceRiderAtPathEnd
 * Kind: descriptive
 * Subsystem: Dreamtime / Path following
 * Confidence: high
 * Behavior: Places a rider at the last point of its path when the reverse
 *   flag of the configuration is set and at the first point otherwise, stores
 *   that point index, and writes 1 or 0 as the starting progress. The
 *   direction from this point to its neighbor is written to the caller and
 *   normalized, and the frame of the rider is rebuilt from it with the vector
 *   D_0022CB88 as reference. Finally it copies the triple D_0022CB78 into the
 *   state and clears two state values.
 * Evidence: The path holds a point array with a stride of 16 bytes and a
 *   16-bit count, and both cross products use the normalized direction. The
 *   use of the copied triple and of the two cleared state values is not
 *   visible here.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x17F0C8; one complete USA placement
 */

/* LEVEL_07.REL:0x17F0C8 */
typedef struct Path {
    char pad00[4];
    float (*points)[4];
    char pad08[0xC];
    unsigned short count;
} Path;

typedef struct Config {
    Path *path;
    char pad04[0x18];
    unsigned char reverse;
} Config;

typedef struct State {
    char pad00[0x10];
    float color[3];
    float f1C;
    char pad20[0xC];
    float f2C;
    float pos[3];
    char pad3C[0x28];
    unsigned char index;
} State;

typedef struct Rider {
    float right[4];
    float up[4];
    float forward[4];
    char pad30[0x24];
    Config *config;
    State *state;
} Rider;

extern const float D_0022CB78[3];
extern const float D_0022CB88[3];

extern float sqrtf(float x);

static __inline__ void Copy3(float *out, const float *a)
{
    out[0] = a[0];
    out[1] = a[1];
    out[2] = a[2];
}

static __inline__ void Sub3(float *out, const float *a, const float *b)
{
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

static __inline__ void Cross3(float *out, const float *a, const float *b)
{
    out[0] = a[1] * b[2] - a[2] * b[1];
    out[1] = a[2] * b[0] - a[0] * b[2];
    out[2] = a[0] * b[1] - a[1] * b[0];
}

static __inline__ void Normalize3(float *v)
{
    float len = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    float inv;

    if (len < 2.3841858e-07f)
        return;
    inv = 1.0f / sqrtf(len);
    v[0] = v[0] * inv;
    v[1] = v[1] * inv;
    v[2] = v[2] * inv;
}

void func_17F0C8(Rider *o, float *direction, float *progress)
{
    Config *config = o->config;
    State *state = o->state;
    Path *path = config->path;

    if (config->reverse) {
        state->index = path->count - 1;
        Copy3(state->pos, path->points[path->count - 1]);
        Sub3(direction, path->points[path->count - 2], state->pos);
        *progress = 1.0f;
    } else {
        state->index = 0;
        Copy3(state->pos, path->points[0]);
        Sub3(direction, path->points[1], state->pos);
        *progress = 0.0f;
    }
    Normalize3(direction);
    Copy3(o->forward, direction);
    Cross3(o->right, D_0022CB88, o->forward);
    o->right[3] = 0.0f;
    Normalize3(o->right);
    Cross3(o->up, o->forward, o->right);
    o->up[3] = 0.0f;
    Copy3(state->color, D_0022CB78);
    state->f1C = 0.0f;
    state->f2C = 0.0f;
}
