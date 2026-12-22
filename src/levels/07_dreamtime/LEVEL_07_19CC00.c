/* RAC5 role
 * Symbol: func_19CC00
 * Name: BreakObjectOnHit
 * Kind: descriptive
 * Subsystem: Moby classes / Breakable objects
 * Confidence: medium
 * Behavior: Damage callback of an object that only one kind of source can
 *   break. For any other source it returns 1. Otherwise it marks the object,
 *   removes its node from a pool, sets a flag on its partner object, emits
 *   forty particles two units above it, and throws six pieces, two of each of
 *   three kinds, from random points around that place in random directions. It
 *   then returns 3.
 * Evidence: The function has the parameters and return values of the other
 *   damage callbacks and is referenced only through a pointer. func_0976E0
 *   removes an entry from the pool at D_00244FF8, func_19D010 moves a point by
 *   a random horizontal offset, and func_1C3A90 creates an object from a kind,
 *   a matrix and a direction. The class behind the signature 0xF44DD93F and
 *   the class of the object are not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x19CC00; one complete USA placement
 */

/* LEVEL_07.REL:0x19CC00 */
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
    Vec4 position;
} Matrix;

typedef struct {
    char pad00[0x24];
    unsigned int signature;
} MobyClass;

typedef struct {
    unsigned short index;
    char pad02;
    unsigned char pool;
} NodeHandle;

typedef struct {
    char pad00[0x61];
    unsigned char flags;
} Partner;

typedef struct {
    Partner *partner;
} Params;

typedef struct {
    Matrix matrix;
    MobyClass *mobyClass;
    char pad44[0x10];
    Params *params;
    NodeHandle *node;
    char pad5C[8];
    unsigned int flags;
} Moby;

typedef struct {
    char data[0x68];
} NodePool;

typedef struct {
    Vec3 position;
    float value0C;
    float value10;
    float value14;
    float value18;
    char *preset;
} Emission;

extern int D_0021D08C;
extern int D_002399E8[3];
extern char D_002399F8[];
extern char D_00239A10[];
extern NodePool D_00244FF8[];
extern char D_003AC720[];

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void func_0976E0(NodePool *pool, unsigned int index);
extern void func_1034E0(int effect, Emission *emission, int count, float a, float b);
extern void func_19D010(Vec4 *center, Vec4 *out);
extern void *func_1C3A90(char *a, char *b, int kind, Matrix *matrix, Vec4 *direction);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void CopyVec3(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void CopyMatrix(Matrix *out, Matrix *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->position.x = in->position.x;
    out->position.y = in->position.y;
    out->position.z = in->position.z;
    out->position.w = in->position.w;
}

static __inline__ void ReleaseNode(NodePool *pool, unsigned short *index)
{
    if (*index != 0xFFFF) {
        func_0976E0(pool, *index);
        *index = 0xFFFF;
    }
}

static __inline__ void EmitParticles(int effect, Emission *emission, int count, float start, float end)
{
    func_1034E0(effect, emission, count, start, end);
}

static __inline__ void RandomDirection(Vec4 *out)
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

int func_19CC00(Moby *moby, int damage, int type, Vec3 *position, float *direction, Moby *source)
{
    Params *params = moby->params;
    NodeHandle *node = moby->node;
    Emission emission;
    Matrix matrix;
    Vec4 center;
    Vec4 aim;
    unsigned int i;
    unsigned int j;
    int kind;

    if (source == 0 || source->mobyClass->signature != 0xF44DD93F)
        return 1;

    moby->flags |= 0x20;
    ReleaseNode(&D_00244FF8[node->pool], &node->index);
    params->partner->flags |= 1;

    emission.preset = D_003AC720;
    CopyVec3(&emission.position, (Vec3 *)&moby->matrix.position);
    emission.position.y += 2.0f;
    emission.value10 = 2.0f;
    emission.value0C = 2.0f;
    emission.value18 = 1.0f;
    emission.value14 = -1.0f;
    EmitParticles(D_0021D08C, &emission, 40, 0.0f, 0.0f);

    CopyMatrix(&matrix, &moby->matrix);
    CopyVec3((Vec3 *)&center, (Vec3 *)&matrix.position);
    center.y += 2.0f;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 2; j++) {
            RandomDirection(&aim);
            func_19D010(&center, &matrix.position);
            kind = D_002399E8[i];
            func_1C3A90(D_00239A10, D_002399F8, kind, &matrix, &aim);
        }
    }
    return 3;
}
