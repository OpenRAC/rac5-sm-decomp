/* RAC5 role
 * Symbol: func_1B08F8
 * Name: UpdateImpactTrail
 * Kind: descriptive
 * Subsystem: Particles / Projectile effects
 * Confidence: medium
 * Behavior: Places the effects at the tip of a projectile. It turns the
 *   forward axis of the object around, builds a frame around it and moves the
 *   frame 0.6 backward along the flight. It then starts or continues a trail
 *   from the last contact point, or from the present position when there is
 *   none, to the present position, stores the new contact point 0.6 ahead, and
 *   emits about six particles from a cone at the tip.
 * Evidence: func_133318 completes a basis from a direction and func_0F7E88
 *   selects one of the 52-byte trail records and continues the trail given as
 *   its last argument or allocates a new one. func_0E6E78 is the cone emitter
 *   that receives a transform, a spread of 22.5 degrees and a table. The owner
 *   class is not known, so the word impact is a guess.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1B08F8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1B08F8 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float x, y, z;
} Vec3;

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
} Basis;

typedef struct {
    char pad00[8];
    unsigned int kind;
    char pad0C[0x30 - 0xC];
    void *trail;
    Vec4 contact;
} State;

typedef struct {
    Matrix transform;
    char pad40[0x58 - 0x40];
    State *state;
} Object;

typedef struct {
    Matrix *transform;
    float spread;
    void *table;
} EmitShape;

typedef struct {
    int system;
    int pad04;
} EmitTarget;

extern int D_00222314;
extern Vec4 D_00231808;
extern char D_003B1CA8[];

extern float sqrtf(float x);
extern float floorf(float x);
extern Matrix *func_000FE0(void);
extern void func_133318(Vec3 *right, Vec3 *up, Vec4 *forward, Vec4 *a, Vec4 *b);
extern void *func_0F7E88(int kind, Vec4 *from, Vec4 *to, Basis *basis, void *trail);
extern void func_0E6E78(EmitTarget *target, EmitShape *shape, int count, float a, float b);

static __inline__ void Copy3(Vec4 *out, const Vec4 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void Copy4(Vec4 *out, const Vec4 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
    out->w = a->w;
}

static __inline__ void CopyTransform(float *dst, const float *src)
{
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[12] = src[12];
    dst[13] = src[13];
    dst[14] = src[14];
    dst[15] = src[15];
}

static __inline__ void Negate(Vec4 *out, const Vec4 *a)
{
    out->x = -a->x;
    out->y = -a->y;
    out->z = -a->z;
}

static __inline__ void AddScaled(Vec4 *out, const Vec4 *a, const Vec4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Scale(Vec4 *out, float scale)
{
    out->x *= scale;
    out->y *= scale;
    out->z *= scale;
}

static __inline__ float Dot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Normalize(Vec4 *vector)
{
    float square;
    float inverse;

    square = Dot(vector, vector);
    if (!(square < 2.3841858e-07f)) {
        inverse = 1.0f / Sqrt(square);
        Scale(vector, inverse);
    }
}

static __inline__ void FaceAlong(Matrix *matrix, const Vec4 *up)
{
    Cross(&matrix->right, up, &matrix->forward);
    matrix->right.w = 0.0f;
    Normalize(&matrix->right);
    Cross(&matrix->up, &matrix->forward, &matrix->right);
    matrix->up.w = 0.0f;
}

static __inline__ void MakeBasis(Basis *basis, Vec4 *forward)
{
    Matrix *view = func_000FE0();

    func_133318(&basis->right, &basis->up, forward, &view->forward, &view->up);
    Copy3((Vec4 *)&basis->forward, forward);
}

static __inline__ void Emit(int system, EmitShape *shape, float rate, float minimum, float a, float b)
{
    EmitTarget target;
    float count;

    count = floorf(rate);
    if (count > minimum) {
        target.system = system;
        target.pad04 = 0;
        func_0E6E78(&target, shape, (int)count, a, b);
    }
}

void func_1B08F8(Object *object)
{
    Matrix frame;
    Basis basis;
    Matrix cone;
    EmitShape shape;
    State *state;
    int kind;
    Vec4 *from;

    state = object->state;
    CopyTransform((float *)&frame, (const float *)&object->transform);
    Negate(&frame.forward, &frame.forward);
    FaceAlong(&frame, &D_00231808);
    AddScaled(&frame.position, &frame.position, &frame.forward, 0.6f);

    MakeBasis(&basis, &object->transform.forward);
    from = state->trail != 0 ? &state->contact : &object->transform.position;
    kind = state->kind >= 3 ? 2 : 1;
    state->trail = func_0F7E88(kind, from, &object->transform.position, &basis, state->trail);
    Copy3(&state->contact, &object->transform.position);
    AddScaled(&state->contact, &state->contact, &object->transform.forward, 0.6f);

    Copy4(&cone.forward, &object->transform.up);
    Copy4(&cone.right, &object->transform.right);
    Negate(&cone.up, &object->transform.forward);
    cone.up.w = 0.0f;
    AddScaled(&cone.position, &object->transform.position, &frame.forward, 0.6f);
    cone.position.w = 1.0f;
    shape.transform = &cone;
    shape.table = D_003B1CA8;
    shape.spread = 0.3926991f;
    Emit(D_00222314, &shape, 6.3333335f, 0.0f, -0.59999996f, 0.29999998f);
}
