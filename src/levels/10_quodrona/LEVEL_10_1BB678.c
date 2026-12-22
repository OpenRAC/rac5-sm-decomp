/* RAC5 role
 * Symbol: func_1BB678
 * Name: UpdateShockWave
 * Kind: descriptive
 * Subsystem: Effects / Shock wave
 * Confidence: high
 * Behavior: Counts down the shock wave's remaining time and removes the
 *   object with func_07CCA0 when it reaches zero. Otherwise it clamps the
 *   remaining share of the duration to 0..1, blends the packed start and end
 *   colors channel by channel, and interpolates radius and height from end to
 *   start values with the same share. The two sizes give a scale matrix, which
 *   func_123238 combines with the stored placement into the object's matrix.
 * Evidence: The class table names this callback ShockWave::update, and
 *   func_124488 writes three scaled axis rows. Which parameter pair is the
 *   radius and which is the height is a guess from the order x, y, z of the
 *   scale.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1BB678; one complete USA placement
 */

/* LEVEL_10.REL:0x1BB678 */
typedef struct { float x, y, z, w; } Vec4;
typedef struct { Vec4 x, y, z, pos; } Matrix;

typedef struct {
    unsigned int endColor;
    unsigned int startColor;
    float endRadius;
    float startRadius;
    float endHeight;
    float startHeight;
    float duration;
} Params;

typedef struct {
    Matrix placement;
    const Params *params;
} State;

typedef struct {
    Matrix model;
    char pad40[0x18];
    State *state;
    char pad5C[0xC];
    unsigned int color;
    char pad6C[4];
    float remaining;
} ShockWave;

extern void func_07CCA0(ShockWave *object, int notify);
extern void func_124488(float *x, float *y, float *z, float sx, float sy, float sz);
extern void func_123238(Matrix *dst, Matrix *local, Matrix *parent);

static __inline__ const float *Clamp(const float *v, const float *lo, const float *hi)
{
    return *v < *lo ? lo : *hi < *v ? hi : v;
}

static __inline__ unsigned int Pack(int r, int g, int b, int a)
{
    unsigned int c;

    c = a << 24;
    c |= b << 16;
    c |= g << 8;
    c |= r;
    return c;
}

static __inline__ unsigned int Blend(unsigned int start, unsigned int end, float t)
{
    float s = 1.0f - t;
    unsigned int r = (int)((float)(start & 0xFF) * s + (float)(end & 0xFF) * t);
    unsigned int g = (int)((float)((start >> 8) & 0xFF) * s + (float)((end >> 8) & 0xFF) * t);
    unsigned int b = (int)((float)((start >> 16) & 0xFF) * s + (float)((end >> 16) & 0xFF) * t);
    unsigned int a = (int)((float)((start >> 24) & 0xFF) * s + (float)((end >> 24) & 0xFF) * t);

    return Pack(r, g, b, a);
}

static __inline__ float Lerp(float a, float b, float t)
{
    return a + (b - a) * t;
}

static __inline__ void SetVec4(Vec4 *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

static __inline__ void SetScale(Matrix *m, float x, float y, float z)
{
    func_124488(&m->x.x, &m->y.x, &m->z.x, x, y, z);
    m->z.w = 0.0f;
    m->y.w = 0.0f;
    m->x.w = 0.0f;
    SetVec4(&m->pos, 0.0f, 0.0f, 0.0f, 1.0f);
}

void func_1BB678(ShockWave *object)
{
    State *state;
    float weight;
    float radius;
    float height;
    Matrix scale;

    object->remaining -= 1.0f;
    if (object->remaining <= 0.0f) {
        func_07CCA0(object, 1);
        return;
    }
    state = object->state;
    {
        float left = object->remaining / state->params->duration, lo = 0.0f, hi = 1.0f;

        weight = *Clamp(&left, &lo, &hi);
    }
    object->color = Blend(state->params->startColor, state->params->endColor, weight);
    height = Lerp(state->params->startHeight, state->params->endHeight, weight);
    radius = Lerp(state->params->startRadius, state->params->endRadius, weight);
    SetScale(&scale, height, radius / 0.1f, height);
    func_123238(&object->model, &scale, &state->placement);
}
