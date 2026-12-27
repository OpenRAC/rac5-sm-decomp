/* RAC5 role
 * Symbol: func_126810
 * Name: DrawAcidSplash
 * Kind: descriptive
 * Subsystem: Weapons / Acid bomb
 * Confidence: medium
 * Behavior: Drawing function of an acid splash. While the splash is active
 *   it draws a flash moved a quarter of the way toward the camera, visible
 *   only in the given view. For the first view it also throws fifteen drops
 *   and two rings of ten streaks around the line from the splash to the
 *   camera, with colours that depend on whether the weapon is upgraded.
 * Evidence: The state layout is the one of the Acidbomb update
 *   LEVEL_16:126168, with the splash position at 0x30 and the level at 0x48;
 *   the second argument holds an object at 4 whose position gives the
 *   direction and an index at 8 that is used as a bit and compared with zero.
 *   That this object is a camera and the index a view is an inference from
 *   this use.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x127A68
 */

/* LEVEL_18.REL:0x127A68 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    char pad00[0x30];
    Vec4 start;
    char pad40[8];
    unsigned int level;
    char pad4C[0xC];
    unsigned int flags;
} BombState;

typedef struct {
    Matrix matrix;
    char pad40[0x18];
    BombState *state;
} Actor;

typedef struct {
    int pad00;
    Actor *camera;
    int index;
} View;

typedef struct Streak {
    void (*update)(struct Streak *streak);
    char pad04[0x58];
    Actor *owner;
} Streak;

extern Vec4 D_001CE2B8;
extern const unsigned int D_001D1ED8[2];
extern const unsigned int D_001D1EE0[2];
extern const unsigned int D_001D1EF8[2];
extern const unsigned int D_001D1F10[2][10];
extern int D_001D1F60[10];
extern int D_001D1F88[10];
extern int D_001D1FB0[10];

extern int rand(void);
extern float sqrtf(float x);
extern void func_0CA858(int group, const Vec4 *position, const Vec4 *velocity, float life, float fade, float width,
                        unsigned int color, unsigned int endColor, float gravity, float drag, int kind, float bounce,
                        int count, int first);
extern Streak *func_0D1E40(int group, const Vec4 *position, const Vec4 *velocity, float life, float gravity,
                           float width, float height, unsigned int color, float spin, float grow, float scale,
                           int blend, int kind, int count, int first, int a, int b);
extern void func_0D3268(int group, const Vec4 *position, const Vec4 *velocity, unsigned int color, float life,
                        float grow, float start, float end, float fadeIn, float fadeOut, float a, int blend, int kind, float b,
                        int count, int first, int c, unsigned int views);
extern void func_101DB0(Matrix *out, float x, float y, float z, float angle);
extern void func_103040(Vec4 *out, const Matrix *matrix, const Vec4 *in);
extern void func_125EE0(Streak *streak);

static __inline__ float RandomUnit(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static __inline__ float RandomUpTo(float limit)
{
    return RandomUnit() * limit;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + RandomUnit() * range;
}

static __inline__ float RandomSpread(float range)
{
    return RandomUnit() * range - range * 0.5f;
}

static __inline__ void Subtract(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Scale(Vec4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void SetLength(Vec4 *v, float length)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.384185791015625e-07f)) {
        float scale = length / Sqrt(square);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void Scatter(Vec4 *out, const Vec4 *center)
{
    out->x = center->x + RandomRange(-0.6f, 0.6f);
    out->y = center->y + RandomRange(-0.6f, 0.6f);
    out->z = center->z + RandomRange(-0.6f, 0.6f);
}

static __inline__ void Flash(const Vec4 *position, unsigned int color, int index)
{
    func_0D3268(1, position, &D_001CE2B8, color, 0.5f, 0.0f, 16.667f, 6.2501245f, 0.072f, (0.20000002f * STEP), 0.0f,
                3, 0x18, 0.0f, 1, 0, 0, 1 << index);
}

void func_126810(Actor *actor, View *view)
{
    BombState *state = actor->state;

    if (state->flags & 1) {
        Actor *camera = view->camera;
        const Vec4 *start = &state->start;
        Vec4 direction;
        Vec4 middle;
        int upgraded = state->level >= 2;

        Subtract(&direction, &camera->matrix.position, start);
        Scale(&direction, 0.25f);
        Add(&middle, start, &direction);
        SetLength(&direction, 1.0f);
        Flash(&middle, D_001D1ED8[upgraded], view->index);
        if (view->index == 0) {
            unsigned int i;
            unsigned int drop;
            float angle;
            float side;
            float step;

            for (i = 0; i < 15; i++) {
                {
                    Matrix spin;
                    Vec4 velocity;

                    func_101DB0(&spin, direction.x, direction.y, direction.z, RandomUpTo(6.2831855f));
                    func_103040(&velocity, &spin, &camera->matrix.right);
                    func_0CA858(0, start, &velocity, 0.288f, 1.0f, 0.2f, D_001D1EE0[upgraded], 0xA0FFA0, 0.004f,
                                (2.0f * STEP), 0, 1.0f, 3, 0);
                }
            }
            angle = 0.0f;
            side = 1.0f;
            step = 0.31415927f;
            for (drop = 0; drop < 10; drop++) {
                {
                    Vec4 position;
                    Matrix spin;
                    Vec4 velocity;
                    Streak *streak;

                    Scatter(&position, start);
                    func_101DB0(&spin, direction.x, direction.y, direction.z, angle + RandomSpread(0.17453294f));
                    angle -= step;
                    func_103040(&velocity, &spin, &camera->matrix.right);
                    Scale(&velocity, (0.10000001f * STEP));
                    velocity.y += 0.108f;
                    streak = func_0D1E40(0, &position, &velocity, 0.15f, (0.01f * STEP * STEP), 66.668f, (5.0000997f / STEP),
                                         D_001D1EF8[upgraded], side * 0.036f, 0.036f, 1.0f, 1, 8, 1, 0, 0,
                                         0);
                    side = -side;
                    if ((drop == 0 || drop == 9) && streak != 0) {
                        streak->owner = actor;
                        streak->update = func_125EE0;
                    }
                }
            }
            angle = 0.0f;
            for (drop = 0; drop < 10; drop++) {
                {
                    Vec4 position;
                    Matrix spin;
                    Vec4 velocity;
                    Streak *streak;

                    Scatter(&position, start);
                    func_101DB0(&spin, direction.x, direction.y, direction.z, angle + RandomSpread(0.17453294f));
                    func_103040(&velocity, &spin, &camera->matrix.right);
                    Scale(&velocity, 0.048f);
                    velocity.y += 0.096f;
                    streak = func_0D1E40(D_001D1FB0[drop], &position, &velocity, 0.5f, (0.01f * STEP * STEP), 66.668f, (5.0000997f / STEP),
                                         D_001D1F10[upgraded][drop], side * 0.036f, 0.036f, 1.0f,
                                         D_001D1F88[drop], D_001D1F60[drop], 0, 0, 0, 0);
                    if (streak != 0 && drop != 4 && drop != 6) {
                        streak->owner = actor;
                        streak->update = func_125EE0;
                    }
                    angle -= step;
                    side = -side;
                }
            }
        }
    }
}
