/* RAC5 role
 * Symbol: func_17AA98
 * Name: UpdateLevel1Waterfall
 * Kind: descriptive
 * Subsystem: Moby classes / Level01Waterfall
 * Confidence: high
 * Behavior: Update callback of the level 1 waterfall. When the tested point
 *   lies in neither of its two volumes it stops the waterfall sound and
 *   returns. Otherwise it starts the sound once, scrolls two texture phases
 *   that wrap at zero, and on every second frame draws a glint half a unit
 *   along its third axis, a second glint on each full step of a counter, and
 *   on a separate counter a spray particle at a random place up to 3.5 units along
 *   its first axis. It then queues its draw callback.
 * Evidence: The function is the update slot of the Level01Waterfall class.
 *   func_0198C0 supplies the point, func_082088 tests a volume, func_07E070
 *   and func_07E1D8 start and stop the sound, and func_097D60 queues
 *   func_17A4C0. The meaning of the byte counted down at the start is not
 *   known.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x17BEC8
 */

/* LEVEL_05.REL:0x17BEC8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

struct TriggerVolume;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float f[16];
} Matrix;

typedef struct {
    char pad_00[0x14];
    float f_14;
    float f_18;
    float f_1C;
    float f_20;
} Sound;

typedef struct {
    void *value;
} Emitter;

typedef struct {
    const struct TriggerVolume *volumes[2];
} Params;

typedef struct {
    float glint;
    float scroll;
    float spray;
    char *voice;
    unsigned char playing;
} State;

typedef struct {
    float f[16];
    char pad_40[0x14];
    Params *params;
    State *state;
    char pad_5C[0x14];
    float phase;
    char pad_74[5];
    unsigned char timer;
} Object;

extern Sound *D_001F7524;
extern int D_001F7528;
extern Emitter D_001F7518;
extern Emitter D_001F751C;
extern Emitter D_001F7520;
extern char D_003828A0[];
extern char D_003828F0[];
extern char D_00382940[];

extern int rand(void);
extern void func_0198C0(float *point);
extern int func_082088(const struct TriggerVolume *volume, const float *point);
extern void func_07E1D8(char *voice);
extern void func_07E070(Object *object, Sound *sound, char **handle, int loop, int c4, int b1, unsigned char prio, int b0, float f0, float f1, float f2, float f3);
extern void func_108500(void *emitter, Matrix *matrix, float size, float a, float b, char *definition, int blend);
extern void func_109C68(void *emitter, Vec3 *position, Vec3 *direction, char *definition);
extern void func_097D60(int slot, void (*function)(int layer, void *context), void *context, int layer);
extern void func_17A4C0(int layer, void *context);

static __inline__ float RandRange(float low, float high)
{
    float span = high - low;

    return (float)rand() * 4.656612873077393e-10f * span + low;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void CopyMatrix(float *out, const float *in)
{
    out[8] = in[8];
    out[9] = in[9];
    out[10] = in[10];
    out[11] = in[11];
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = in[3];
    out[4] = in[4];
    out[5] = in[5];
    out[6] = in[6];
    out[7] = in[7];
    out[12] = in[12];
    out[13] = in[13];
    out[14] = in[14];
    out[15] = in[15];
}

static __inline__ void Play(Object *object, Sound *sound, char **handle)
{
    if (sound != 0) {
        func_07E070(object, sound, handle, 0, 0, 0, 0, 1, sound->f_14, sound->f_18, sound->f_1C, sound->f_20);
    }
}

void func_17AA98(Object *object)
{
    State *state = object->state;
    Params *params = object->params;
    float point[4];
    int away;

    object->timer--;
    func_0198C0(point);
    away = !func_082088(params->volumes[0], point) && !func_082088(params->volumes[1], point);
    if (away) {
        if (state->playing) {
            func_07E1D8(state->voice);
            state->playing = 0;
        }
        return;
    }
    if (!state->playing) {
        Play(object, D_001F7524, &state->voice);
        state->playing = 1;
    }
    object->phase -= (1.0f / 50);
    if (object->phase < 0.0f) {
        object->phase += 1.0f;
    }
    state->scroll -= 0.0299999993f;
    if (state->scroll < 0.0f) {
        state->scroll += 1.0f;
    }
    D_001F7528 = (D_001F7528 + 1) % 2;
    if (D_001F7528 == 0) {
        Matrix matrix;

        CopyMatrix(matrix.f, object->f);
        matrix.f[12] += matrix.f[8] * 0.5f;
        matrix.f[13] += matrix.f[9] * 0.5f;
        matrix.f[14] += matrix.f[10] * 0.5f;
        func_108500(D_001F7518.value, &matrix, 3.5f, 0.2617993950843811f, 0.7853981852531433f, D_003828A0, 0);
        state->glint += 30.0f * (1.0f / 25);
        if (state->glint >= 1.0f) {
            state->glint -= 1.0f;
            func_108500(D_001F751C.value, &matrix, 3.5f, 0.0f, 0.0f, D_003828F0, 1);
        }
        state->spray += (0.3333333432674408f * STEP);
        if (state->spray >= 1.0f) {
            Vec3 position;

            state->spray -= 1.0f;
            AddScaled(&position, (Vec3 *)&object->f[12], (Vec3 *)&object->f[0], RandRange(-3.5f, 3.5f));
            position.y += 0.15000000596046448f;
            func_109C68(D_001F7520.value, &position, (Vec3 *)&object->f[8], D_00382940);
        }
    }
    func_097D60(10, func_17A4C0, object, 0);
}
