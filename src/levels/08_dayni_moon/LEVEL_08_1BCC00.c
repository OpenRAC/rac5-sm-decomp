/* RAC5 role
 * Symbol: func_1BCC00
 * Name: UpdateMicrobotTossGoal
 * Kind: descriptive
 * Subsystem: Level objects / Microbot toss
 * Confidence: high
 * Behavior: Per-frame update of a microbot toss goal. It does nothing while
 *   the goal lies on the wrong side of the camera direction. Otherwise it
 *   starts the looping sound once, advances three texture scroll values, and
 *   draws the goal in three scrolling layers. The first layer has one colour
 *   and texture when the goal faces the camera position and another when it is
 *   seen from behind.
 * Evidence: The class callback table names this function
 *   MicrobotTossGoal::update; func_003480 returns the camera matrix,
 *   func_1BD6B8 builds a frame from the object matrix, func_088940 starts
 *   sounds, and func_0A0A10 submits 24 vertices with a draw record. The code
 *   tests the second scroll value for a wrap below zero after changing the
 *   third one.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1BCC00; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1BCC00 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float x, y;
} Vec2;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 position;
} Frame;

typedef struct Voice Voice;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct {
    char pad00[0x10];
    float fast;
    float slow;
    float back;
    Voice *voice;
} State;

typedef struct {
    Matrix matrix;
    char pad40[0x18];
    State *state;
} Object;

typedef struct {
    int mode;
    Frame *frame;
    Vec2 scroll;
    Vec2 scale;
    unsigned int color;
} Draw;

typedef struct {
    char pad00[0x20];
} Vertex;

extern unsigned int D_0023F334;
extern Sound *D_00251E2C;
extern const Vec2 D_00270F08;
extern const Vec2 D_00270F10;
extern const Vec2 D_00270F18;
extern int D_002EB8A8[], D_002EB8B0[], D_002EB8B8[];
extern Vertex D_003E80D0[];
extern int D_003E8550;
extern int D_003E8554;
extern int D_003E8558;
extern int D_003E855C;

extern void *memset(void *out, int value, unsigned int size);
extern const Matrix *func_003480(void);
extern void func_088940(Object *object, Sound *sound, Voice **voice, int a, int b, int c, int d, int e, float volume,
                        float pitch, float near, float far);
extern void func_0A0A10(void *vertices, int count, int texture, int a, int b, Draw *draw, unsigned int view);
extern void func_1BD6B8(Frame *out, const Matrix *in);

static __inline__ void Subtract(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Clear(Vec2 *v)
{
    memset(v, 0, sizeof(*v));
}

static __inline__ void MakeAcross(Vec2 *out, const float *x)
{
    Vec2 v;

    Clear(&v);
    v.x = *x;
    *out = v;
}

static __inline__ void Play(Object *object, Sound *sound, Voice **voice)
{
    if (sound != 0)
        func_088940(object, sound, voice, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

static __inline__ void Submit(void *vertices, int count, int texture, Draw *draw)
{
    unsigned int view;

    for (view = 0; view < 1; view++) {
        if (D_0023F334 & (1 << view)) {
            D_002EB8A8[view] = 0;
            D_002EB8B0[view] = 0;
            D_002EB8B8[view] = -1;
            func_0A0A10(vertices, count, texture, 0, 0, draw, view);
        }
    }
}

static __inline__ void DrawLayer(void *vertices, int count, Frame *frame, const Vec2 *scroll, const Vec2 *scale,
                                 unsigned int color, int texture)
{
    Draw draw;

    draw.mode = 15;
    draw.frame = frame;
    draw.scroll = *scroll;
    draw.scale = *scale;
    draw.color = color;
    Submit(vertices, count, texture, &draw);
}

void func_1BCC00(Object *object)
{
    State *state = object->state;
    const Matrix *camera = func_003480();
    Vec4 delta;

    Subtract(&delta, &camera->position, &object->matrix.position);
    if (0.0f <= Dot(&delta, &camera->forward))
        return;
    if (state->voice == 0)
        Play(object, D_00251E2C, &state->voice);
    state->fast += 0.050000004f;
    if (state->fast > 1.0f)
        state->fast -= 1.0f;
    state->slow += 0.033333335f;
    if (state->slow > 1.0f)
        state->slow -= 1.0f;
    state->back += -0.016666668f;
    if (state->slow < 0.0f)
        state->slow += 1.0f;
    {
        Vec2 first;
        Vec2 firstOffset;

        MakeAcross(&firstOffset, &state->fast);
        first = firstOffset;
        {
            Vec2 second;
            Vec2 secondOffset;

            MakeAcross(&secondOffset, &state->slow);
            second = secondOffset;
            {
                Vec2 third;
                Vec2 thirdOffset;

                MakeAcross(&thirdOffset, &state->back);
                third = thirdOffset;
                {
                    Frame frame;

                    func_1BD6B8(&frame, &object->matrix);
                    if (Dot(&delta, &object->matrix.forward) > 0.0f) {
                        DrawLayer(D_003E80D0, 24, &frame, &first, &D_00270F08, 0xA000FF00, D_003E8558);
                        DrawLayer(D_003E80D0, 24, &frame, &second, &D_00270F10, 0x70FFFFFF, D_003E855C);
                        DrawLayer(D_003E80D0, 24, &frame, &third, &D_00270F18, 0x70FFFFFF, D_003E855C);
                    } else {
                        DrawLayer(D_003E80D0, 24, &frame, &first, &D_00270F08, 0xFF0000FF, D_003E8550);
                        DrawLayer(D_003E80D0, 24, &frame, &second, &D_00270F10, 0x70FFFFFF, D_003E8554);
                        DrawLayer(D_003E80D0, 24, &frame, &third, &D_00270F18, 0x70FFFFFF, D_003E8554);
                    }
                }
            }
        }
    }
}
