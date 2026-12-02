/* USA LEVEL_01.REL:0x16BC48, measured with the pinned compiler.
 * 892 of 900 bytes, 223 differing words, first at +0x00.
 * Recover the shared segment scratch and the sqrtf call schedule.
 */
typedef struct Trail {
    char pad_00[0x1C];
} Trail;

typedef struct Style {
    float scale;
    char pad_04[8];
    unsigned int color;
    char pad_10[0x14];
} Style;

typedef struct Segment {
    float position[3];
    float direction[3];
    float radius;
    float extra;
} Segment;

typedef struct State {
    float radius;
    char pad_04[4];
    Style style;
    Trail trails[19];
    float visible_time;
    float fade_time;
    unsigned int alpha_step;
    float delay;
    int mode;
} State;

typedef struct Obj {
    char pad_00[0x30];
    float position[3];
    char pad_3C[9];
    unsigned char started;
    char pad_46[0x12];
    State *state;
    char pad_5C[0x14];
    float timer;
} Obj;

extern int D_002077C4;
extern float D_00395D68[20][2];
extern void func_0ED158(void *trail, int material, float *style);
extern void func_0ED3D8(Trail *trail, Segment *segment, int mode, float height);
extern void func_16BFD0(Obj *, int mode, float strength);
extern void func_16C298(Obj *, int mode, float outer, float inner);
extern void func_07C670(Obj *, int notify);
extern float sqrtf(float);

void func_16BC48(Obj *obj)
{
    State *state = obj->state;
    float previous[3];
    Segment seg;
    float inv_length = 0.0f;
    unsigned int i;

    state->delay -= 1.0f;
    if (state->delay > 0.0f)
        return;

    if (obj->started == 0) {
        for (i = 0; i < 19; ++i)
            func_0ED158(&state->trails[i], D_002077C4, &state->style.scale);
        obj->timer = 0.0f;
        ++obj->started;
        if (state->mode == 0)
            func_16BFD0(obj, 0, 4.75f);
        else if (state->mode == 1)
            func_16BFD0(obj, 1, 3.5f);
        return;
    }

    state->visible_time -= 1.0f / 30.0f;
    state->radius += 0.35f;
    if (state->visible_time <= 0.0f) {
        unsigned int color = state->style.color;
        unsigned int alpha = (color >> 24) - state->alpha_step;

        state->fade_time -= 1.0f / 30.0f;
        state->style.color = (color & 0xFFFFFF) | (alpha << 24);
        if (state->fade_time <= 0.0f) {
            func_07C670(obj, 1);
            return;
        }
    }

    if (state->mode == 2 || state->mode == 3)
        func_16C298(obj, state->mode, state->radius, state->radius - 1.0f);

    previous[0] = obj->position[0] + D_00395D68[0][0] * state->radius;
    previous[1] = obj->position[1];
    previous[2] = obj->position[2] + D_00395D68[0][1] * state->radius;
    seg.position[1] = previous[1];
    seg.radius = state->radius;
    seg.extra = 0.0f;

    for (i = 1; i < 20; ++i) {
        float end[3];
        float x, y, z;

        end[0] = obj->position[0] + D_00395D68[i][0] * state->radius;
        end[1] = seg.position[1];
        end[2] = obj->position[2] + D_00395D68[i][1] * state->radius;
        x = previous[0] - end[0];
        y = previous[1] - end[1];
        z = previous[2] - end[2];

        seg.position[0] = end[0] + x * 0.5f;
        seg.position[1] = end[1] + y * 0.5f;
        seg.position[2] = end[2] + z * 0.5f;

        if (i == 1)
            inv_length = 1.0f / sqrtf(x * x + z * z);

        seg.direction[0] = x * inv_length;
        seg.direction[1] = y * inv_length;
        seg.direction[2] = z * inv_length;
        func_0ED3D8(&state->trails[i - 1], &seg, 0,
                    __builtin_fabsf(obj->position[1] - seg.position[1]) * 0.1f);

        previous[0] = end[0];
        previous[1] = end[1];
        previous[2] = end[2];
    }
}
