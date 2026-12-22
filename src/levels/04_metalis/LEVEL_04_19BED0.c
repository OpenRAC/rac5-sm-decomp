/* RAC5 role
 * Symbol: func_19BED0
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
 *   MicrobotTossGoal::update; func_003258 returns the camera matrix,
 *   func_19C988 builds a frame from the object matrix, func_083E30 starts
 *   sounds, and func_09BA78 submits 24 vertices with a draw record. The code
 *   tests the second scroll value for a wrap below zero after changing the
 *   third one.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x19BED0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x19BED0 */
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

extern unsigned int D_0020F934;
extern Sound *D_00221E44;
extern const Vec2 D_0023D7B8;
extern const Vec2 D_0023D7C0;
extern const Vec2 D_0023D7C8;
extern int D_002B6E28[], D_002B6E30[], D_002B6E38[];
extern Vertex D_003B1500[];
extern int D_003B1980;
extern int D_003B1984;
extern int D_003B1988;
extern int D_003B198C;

extern void *memset(void *out, int value, unsigned int size);
extern const Matrix *func_003258(void);
extern void func_083E30(Object *object, Sound *sound, Voice **voice, int a, int b, int c, int d, int e, float volume,
                        float pitch, float near, float far);
extern void func_09BA78(void *vertices, int count, int texture, int a, int b, Draw *draw, unsigned int view);
extern void func_19C988(Frame *out, const Matrix *in);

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
        func_083E30(object, sound, voice, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

static __inline__ void Submit(void *vertices, int count, int texture, Draw *draw)
{
    unsigned int view;

    for (view = 0; view < 1; view++) {
        if (D_0020F934 & (1 << view)) {
            D_002B6E28[view] = 0;
            D_002B6E30[view] = 0;
            D_002B6E38[view] = -1;
            func_09BA78(vertices, count, texture, 0, 0, draw, view);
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

void func_19BED0(Object *object)
{
    State *state = object->state;
    const Matrix *camera = func_003258();
    Vec4 delta;

    Subtract(&delta, &camera->position, &object->matrix.position);
    if (0.0f <= Dot(&delta, &camera->forward))
        return;
    if (state->voice == 0)
        Play(object, D_00221E44, &state->voice);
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

                    func_19C988(&frame, &object->matrix);
                    if (Dot(&delta, &object->matrix.forward) > 0.0f) {
                        DrawLayer(D_003B1500, 24, &frame, &first, &D_0023D7B8, 0xA000FF00, D_003B1988);
                        DrawLayer(D_003B1500, 24, &frame, &second, &D_0023D7C0, 0x70FFFFFF, D_003B198C);
                        DrawLayer(D_003B1500, 24, &frame, &third, &D_0023D7C8, 0x70FFFFFF, D_003B198C);
                    } else {
                        DrawLayer(D_003B1500, 24, &frame, &first, &D_0023D7B8, 0xFF0000FF, D_003B1980);
                        DrawLayer(D_003B1500, 24, &frame, &second, &D_0023D7C0, 0x70FFFFFF, D_003B1984);
                        DrawLayer(D_003B1500, 24, &frame, &third, &D_0023D7C8, 0x70FFFFFF, D_003B1984);
                    }
                }
            }
        }
    }
}
