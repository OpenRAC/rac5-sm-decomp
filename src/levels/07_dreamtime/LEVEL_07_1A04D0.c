/* RAC5 role
 * Symbol: func_1A04D0
 * Name: UpdateCameraRideStep
 * Kind: inferred
 * Subsystem: Moby / Camera ride
 * Confidence: medium
 * Behavior: Moves a flying object one step along its path and turns it
 *   toward the next path point. The camera then takes the forward direction of
 *   the object and a fixed offset from it. A blend value runs back and forth
 *   between 0 and 1, and two beams with random directions of radius 0.1 and
 *   0.5 are drawn behind the object in a color between two shades of orange.
 *   Returns the result of the path step.
 * Evidence: func_015568 steps the position toward the target and returns the
 *   state of the path, func_03A630 builds the camera basis from a forward
 *   vector and D_0024AA40 is the camera it uses by default. func_124248 blends
 *   two colors and func_1E29B0 fills the records of a line between two points.
 *   What func_0036E8 and func_0038B8 start with the values 1000 and 3 is not
 *   established, nor is the class of the object.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1A04D0; one complete USA placement
 */

/* LEVEL_07.REL:0x1A04D0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec3 position;
} Matrix;

typedef struct {
    char pad00[0x10];
    int path;
} Definition;

typedef struct {
    char pad00[0x18];
    Vec3 target;
    char pad24[0x3C - 0x24];
    Vec3 spring;
    float blend;
    char pad4C[0x88 - 0x4C];
    unsigned char looping;
    unsigned char progress[1];
} State;

typedef struct {
    Matrix matrix;
    char pad3C[0x54 - 0x3C];
    Definition *definition;
    State *state;
} Object;

extern Vec3 D_00239E68;
extern Matrix D_0024AA40;
extern struct {
    float value;
} D_0021D0B0;
extern int D_0021D0AC;
extern char D_00239E78[];
extern char D_0022CB88[];
extern char D_003AC7B8[];
extern char D_003AC7D8[];

extern int rand(void);
extern float sqrtf(float x);
extern float sinf(float x);
extern float cosf(float x);
extern void func_0036E8(int first, int second, float x, float y);
extern void func_0038B8(Vec4 *direction, int first, float x, int second);
extern int func_015568(Vec3 *position, Vec3 *target, int path, void *progress, int looping, int flag, float speed, float limit);
extern void func_0141C8(Object *object, Vec3 *spring, Vec4 *direction, void *settings, void *limits);
extern void func_03A630(const Vec4 *direction, void *mixer);
extern int func_124248(int first, int second, float t);
extern void func_1E29B0(int texture, void *settings, Vec4 *from, Vec4 *to, int color, int count);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float RandomAngle(void)
{
    return (float)rand() * 4.656612873077393e-10f * 2.0f * 3.1415927410125732f;
}

static inline float RandomRange(float low, float high)
{
    return (float)rand() * 4.656612873077393e-10f * (high - low) + low;
}

static inline void Sub(void *out, const Vec3 *a, const Vec3 *b)
{
    ((Vec3 *)out)->x = a->x - b->x;
    ((Vec3 *)out)->y = a->y - b->y;
    ((Vec3 *)out)->z = a->z - b->z;
}

static inline void Scale(Vec4 *out, float s)
{
    out->x *= s;
    out->y *= s;
    out->z *= s;
}

static inline void AddScaled(void *out, const void *a, const Vec4 *b, float s)
{
    ((Vec3 *)out)->x = ((Vec3 *)a)->x + b->x * s;
    ((Vec3 *)out)->y = ((Vec3 *)a)->y + b->y * s;
    ((Vec3 *)out)->z = ((Vec3 *)a)->z + b->z * s;
}

static inline void Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (square < 2.384185791015625e-07f)
        return;
    length = Sqrt(square);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline void PlaceCamera(Matrix *out, const Matrix *matrix)
{
    func_03A630(&matrix->forward, 0);
    AddScaled(&out->position, &matrix->position, &matrix->right, D_00239E68.x);
    AddScaled(&out->position, &out->position, &matrix->up, D_00239E68.y);
    AddScaled(&out->position, &out->position, &matrix->forward, D_00239E68.z);
}

int func_1A04D0(Object *object)
{
    State *state = object->state;
    Definition *definition = object->definition;
    Vec4 direction;
    Vec4 from;
    Vec4 to;
    Vec4 offset;
    float angle;
    int color;
    int result;

    func_0036E8(1000, 3, 10.0f, 1.0f);
    func_0038B8(&object->matrix.forward, 1000, 1.0f, 3);
    result = func_015568(&object->matrix.position, &state->target, definition->path, state->progress, state->looping != 0, 0, 1.0f,
                         1.2000000476837158f);
    direction.w = 1.0f;
    Sub(&direction, &state->target, &object->matrix.position);
    Normalize(&direction);
    func_0141C8(object, &state->spring, &direction, D_00239E78, D_0022CB88);
    PlaceCamera(&D_0024AA40, &object->matrix);
    state->blend += D_0021D0B0.value;
    if (state->blend >= 1.0f) {
        state->blend = 1.0f;
        D_0021D0B0.value = -D_0021D0B0.value;
    } else if (state->blend <= 0.0f) {
        state->blend = 0.0f;
        D_0021D0B0.value = -D_0021D0B0.value;
    }
    AddScaled(&from, &object->matrix.position, &object->matrix.forward, -3.0999999046325684f);

    angle = RandomAngle();
    offset.x = cosf(angle);
    offset.z = sinf(angle);
    Scale(&offset, 0.10000000149011612f);
    AddScaled(&to, &from, &object->matrix.up, offset.z);
    AddScaled(&to, &to, &object->matrix.right, offset.x);
    color = func_124248(0xFF0078FF, 0xFF00F0FF, state->blend);
    func_1E29B0(D_0021D0AC, D_003AC7B8, &from, &to, color, 1);

    angle = RandomAngle();
    offset.x = cosf(angle);
    offset.z = sinf(angle);
    Scale(&offset, 0.5f);
    AddScaled(&to, &from, &object->matrix.up, offset.z);
    AddScaled(&to, &to, &object->matrix.right, offset.x);
    color = func_124248(0xFF0078FF, 0xFF00F0FF, RandomRange(0.0f, 1.0f));
    func_1E29B0(D_0021D0AC, D_003AC7D8, &from, &to, color, 1);
    return result;
}
