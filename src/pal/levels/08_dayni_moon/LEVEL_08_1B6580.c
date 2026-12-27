/* RAC5 role
 * Symbol: func_1B6580
 * Name: SpawnFloatingObject
 * Kind: descriptive
 * Subsystem: Moby / Spawning
 * Confidence: medium
 * Behavior: Creates an object of the class with key 0x1AA45D34 and returns
 *   it. It gives the matrix of the object a random orientation from two random
 *   unit vectors, puts its height 60 units above the global level value
 *   D_0026F55C, and starts the body with a random rotation axis and an angle
 *   between 0.21 and 0.42. The fourth values of the first three rows are set
 *   to 0, that of the position and the scale at 0x70 to 1.
 * Evidence: func_0844E0 creates an object from a class entry and a key,
 *   func_138660 completes a basis from a front and a guide vector, and
 *   func_135320 receives the body pointer at 0x58, the axis and the angle. The
 *   caller LEVEL_08_1B6900 sets the position of the new object. That
 *   D_0026F55C is the water height is a guess, and the object kind is not
 *   established.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1B7A38
 */

/* LEVEL_08.REL:0x1B7A38 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Matrix {
    Vec4 right;
    Vec4 up;
    Vec4 front;
    Vec4 position;
} Matrix;

typedef struct Object {
    Matrix matrix;
    char pad40[0x18];
    void *body;
    char pad5C[0x14];
    float scale;
} Object;

extern float D_0026F55C;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern Object *func_0844E0(void *entry, unsigned int key, int arg, int flags);
extern void func_135320(void *body, Vec3 *axis, float angle);
extern void func_138660(Vec4 *right, Vec4 *up, const Vec4 *front, const Vec4 *guide);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float RandomRange(float low, float range)
{
    return (float)rand() * 4.656612873077393e-10f * range + low;
}

static inline void RandomDirection(Vec3 *out)
{
    float angle;
    float cosine;
    float sine;
    float radial;

    out->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.925836239953128e-09f - 3.1415927410125732f;
    cosine = cosf(angle);
    sine = Sqrt(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    radial = Sqrt(1.0f - out->z * out->z);
    out->x = cosine * radial;
    out->y = sine * radial;
}

static inline void SetFront(Matrix *m, const Vec4 *front)
{
    Vec4 *out;

    func_138660(&m->right, &m->up, front, &m->up);
    out = &m->front;
    out->x = front->x;
    out->y = front->y;
    out->z = front->z;
}

void *func_1B6580(void *parent)
{
    Object *object;
    void *body;
    Vec3 axis;

    object = func_0844E0(parent, 0x1AA45D34, 0, 0xFF);
    RandomDirection((Vec3 *)&object->matrix.front);
    RandomDirection((Vec3 *)&object->matrix.up);
    SetFront(&object->matrix, &object->matrix.front);
    object->matrix.position.y = D_0026F55C + 60.0f;
    body = object->body;
    RandomDirection(&axis);
    func_135320(body, &axis, RandomRange((0.20943953f * STEP), (0.20943953f * STEP)));
    object->matrix.right.w = 0.0f;
    object->matrix.up.w = 0.0f;
    object->matrix.front.w = 0.0f;
    object->matrix.position.w = 1.0f;
    object->scale = 1.0f;
    return object;
}
