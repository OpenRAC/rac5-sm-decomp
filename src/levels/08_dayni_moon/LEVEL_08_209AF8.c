/* RAC5 role
 * Symbol: func_209AF8
 * Name: DrawExhaustFlares
 * Kind: inferred
 * Subsystem: Effects / Flares
 * Confidence: medium
 * Behavior: Turns a heat value into three sizes, reads the position of joint
 *   15 and draws two flares slightly behind it, each with a random turn. It
 *   then builds a matrix from the object axes, creates the attached effect
 *   parts on the first call and steps every part with that matrix.
 * Evidence: The texture words come from D_002E7138, func_0A49C8 draws an
 *   oriented quad from a sine and a cosine, func_0F3A78 allocates the parts
 *   listed in the settings D_00278B98 and func_0F3BB8 steps one part. The name
 *   of the owning object is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x209AF8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x209AF8 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    char pad00[0x40];
    Matrix *matrix;
} Part;

typedef struct {
    float heat;
    char pad04[0x68];
    Part *parts[25];
    char padD0[2];
    unsigned char started;
} State;

typedef struct {
    char pad00[0x2C];
    unsigned int count;
} Settings;

extern float D_00278B40;
extern int D_002E7138;
extern unsigned int D_0023F334;
extern const Settings D_00278B98;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void func_085008(void *object, float *out, int joint);
extern void func_0A49C8(float *position, float *direction, int shape, float height, float width, int color, float s, float c);
extern int func_0F3A78(Part **parts, const Settings *settings, Matrix *matrix, int a3, int a4, int a5);
extern void func_0F3BB8(Part *part);

static inline const float *Max(const float *a, const float *b)
{
    return *a > *b ? a : b;
}

static inline float Lerp(float from, float to, float t)
{
    return (to - from) * t + from;
}

static inline float RandomUnit(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static inline float RandomAngle(void)
{
    return RandomUnit() * 6.2831854820251465f + -3.1415927410125732f;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void DrawFlare(float *position, float *direction, int shape, float height, float width, int color, float angle)
{
    float c = cosf(angle);
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    func_0A49C8(position, direction, shape, height, width, color, s, c);
}

static inline void AddScaled(Vec4 *out, const Vec4 *a, const Vec4 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static inline void Scale(Vec4 *out, const Vec4 *in, float k)
{
    out->x = k * in->x;
    out->y = k * in->y;
    out->z = k * in->z;
}

static inline void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void func_209AF8(State *state, Matrix *object)
{
    Matrix matrix;
    Vec4 position;
    float unit = 1.0f / D_00278B40;
    int first = (D_002E7138 << 16) | 0x78001045;
    int second = (D_002E7138 << 16) | 0x80001045;
    float zero = 0.0f;
    float ratio = state->heat * unit;
    float heat = *Max(&zero, &ratio);
    float small = Lerp(0.05f, 0.1f, heat);
    float large = Lerp(0.1f, 0.2f, heat);
    float length = Lerp(-1.0f, -3.0f, heat);
    unsigned int i;

    func_085008(object, &matrix.position.x, 15);
    AddScaled(&position, &matrix.position, &object->forward, -0.01f);
    D_0023F334 = 0xFFFFFFFF;
    DrawFlare(&position.x, &object->forward.x, first, large, large, 0xBF1040FF, RandomAngle());
    DrawFlare(&position.x, &object->forward.x, second, small, small, 0xFF207FFF, RandomAngle());
    Scale(&matrix.up, &object->forward, length);
    Copy(&matrix.forward, &object->up);
    Copy(&matrix.right, &object->right);
    matrix.right.w = 0.0f;
    matrix.up.w = 0.0f;
    matrix.forward.w = 0.0f;
    matrix.position.w = 1.0f;
    if (state->started == 0) {
        func_0F3A78(state->parts, &D_00278B98, &matrix, 1, 1, 0);
        state->started = 1;
    }
    for (i = 0; i < D_00278B98.count; i++) {
        Part *part = state->parts[i];

        if (part != 0) {
            part->matrix = &matrix;
            func_0F3BB8(part);
        }
    }
}
