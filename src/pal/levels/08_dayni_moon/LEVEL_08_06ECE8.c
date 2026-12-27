/* RAC5 role
 * Symbol: func_06ECE8
 * Name: UpdateFollowCamera
 * Kind: descriptive
 * Subsystem: Camera / Follow camera
 * Confidence: medium
 * Behavior: Builds the camera frame from an offset, a height and the parent
 *   matrix, and writes the view axes and position into the output matrix. It
 *   then casts a ray from the pivot to the wanted camera point with
 *   func_01E1F8 and limits the free length to 0 or more. The missing length
 *   feeds a damped spring kept in the state at 0xF8C and 0xF90, and the output
 *   position is moved along the forward axis by the resulting value.
 * Evidence: func_136A60 multiplies two matrices, func_1388C0 completes a
 *   basis from its forward vector, and func_137108 transforms the given point
 *   by the output matrix. D_002884C0 is the damping factor of the spring. The
 *   meaning of the mask 0x60 is not known.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x06EE68
 */

/* LEVEL_08.REL:0x06EE68 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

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
    char pad000[0xDD8];
    Matrix parent;
    Matrix world;
    char padE58[0xF64 - 0xE58];
    Vec4 offset;
    char padF74[0xF7C - 0xF74];
    float shiftY;
    float shiftZ;
    float shiftX;
    float length;
    float pull;
    float pullRate;
    float radius;
    float height;
} Camera;

extern float D_002884C0;
extern float sqrtf(float x);
extern void func_1388C0(Vec4 *right, Vec4 *up, Vec4 *forward);
extern void func_136A60(Matrix *out, Matrix *a, Matrix *b);
extern void func_137108(Vec4 *out, Matrix *matrix, Vec4 *point);
extern float func_01E1F8(float length, float radius, Vec4 *from, Vec4 *direction, int mask, int skip);

static inline void Copy(Vec4 *out, const Vec4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline void Negate(Vec4 *out, const Vec4 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static inline void Set(Vec4 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline void Sub(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void MulAdd(Vec4 *out, const Vec4 *a, const Vec4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static inline void MulSub(Vec4 *out, const Vec4 *a, const Vec4 *b, float scale)
{
    out->x = a->x - b->x * scale;
    out->y = a->y - b->y * scale;
    out->z = a->z - b->z * scale;
}

static inline void Scale(Vec4 *out, float scale, const Vec4 *v)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static inline float Dot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void MakeBasis(Vec4 *right, Vec4 *up, Vec4 *forward)
{
    func_1388C0(right, up, forward);
}

static inline void Multiply(Matrix *out, Matrix *a, Matrix *b)
{
    func_136A60(out, a, b);
}

void func_06ECE8(Camera *camera, Matrix *out, Vec4 *point)
{
    Vec4 base;
    Vec4 top;
    Vec4 arm;
    Matrix local;
    Vec4 origin;
    Vec4 end;
    Vec4 delta;
    Vec4 direction;
    float length;
    float inverse;
    float hit;
    float current;
    float error;
    float rate;
    float step;
    float pull;

    top.x = 0.0f;
    top.y = 0.0f;
    top.z = camera->height;
    Set(&base, camera->offset.x - camera->shiftX, camera->offset.y + camera->shiftY, camera->offset.z - camera->shiftZ);
    Sub(&arm, &top, &base);
    inverse = 1.0f / Sqrt(Dot(&arm, &arm));
    Scale(&local.forward, inverse, &arm);
    MakeBasis(&local.right, &local.up, &local.forward);
    Copy(&local.position, &camera->offset);
    Multiply(&camera->world, &local, &camera->parent);
    Copy(&out->right, &camera->world.up);
    Negate(&out->up, &camera->world.forward);
    Negate(&out->forward, &camera->world.right);
    Copy(&out->position, &camera->world.position);
    func_137108(&out->position, out, point);
    Copy(&origin, &camera->world.position);
    MulAdd(&end, &out->position, &camera->world.forward, camera->length);
    Sub(&delta, &end, &origin);
    length = sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
    Scale(&direction, 1.0f / length, &delta);
    hit = func_01E1F8(length, camera->radius, &origin, &direction, 0x60, 0);
    if (hit < 0.0f)
        hit = 0.0f;
    current = Dot(&delta, &camera->world.forward) - Dot(&direction, &camera->world.forward) * hit;
    error = camera->pull - current;
    rate = (camera->pullRate + error * (0.5f * STEP)) * D_002884C0;
    step = rate + error * D_002884C0;
    pull = step + current;
    camera->pull = pull;
    camera->pullRate = rate - step * (0.5f * STEP);
    MulSub(&out->position, &out->position, &camera->world.forward, pull);
}
