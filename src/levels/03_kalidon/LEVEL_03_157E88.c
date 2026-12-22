/* RAC5 role
 * Symbol: func_157E88
 * Name: SpawnDebrisBurst
 * Kind: descriptive
 * Subsystem: Effects / Debris
 * Confidence: high
 * Behavior: Throws a burst of debris pieces from a point. It copies the axes
 *   of a matrix, puts the point in as position, and creates as many pieces as
 *   the global count asks for. The first piece starts along the forward axis
 *   and every other one in a random direction. Each direction keeps its
 *   heading but is raised to a random elevation between 45 and 60 degrees, is
 *   normalized, and is given to the piece as its start direction. Pieces that
 *   cannot be created are skipped.
 * Evidence: func_07C350 creates an object from the class with signature
 *   0xF858C9D7 in the table at D_0021F410, and func_1E03B8 sets position
 *   offset, spin axis, size and rate of a piece from ranges in D_00237998. The
 *   count is read from D_0021FB30 again after every piece. Which effect calls
 *   it is not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x157E88; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x157E88 */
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
    char pad28[0x1C];
} MobyClass;

typedef struct {
    char pad00[0x34];
    MobyClass *classes;
    unsigned int count;
} ClassTable;

typedef struct {
    char pad00[0x58];
    void *data;
} Moby;

extern ClassTable *D_0021F410;
extern unsigned int D_0021FB30;
extern char D_00237998[];

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern Moby *func_07C350(MobyClass *mobyClass, unsigned int signature, Matrix *matrix, int alpha);
extern void func_1E03B8(Moby *moby, void *data, void *config, Vec4 *direction, char spin);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void PlaceMatrix(Matrix *out, Matrix *in, Vec4 *position)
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
    out->position.w = 1.0f;
    out->position.x = position->x;
    out->position.y = position->y;
    out->position.z = position->z;
}

static __inline__ float RandomFloat(float limit)
{
    return (float)rand() * 4.656612873077393e-10f * limit;
}

static __inline__ float RandomRange(float low, float high)
{
    return RandomFloat(high - low) + low;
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

static __inline__ float SetFlatLength(Vec4 *v, float wanted)
{
    float square = v->x * v->x + v->z * v->z;
    float length;

    if (square < 2.384185791015625e-07f)
        return 0.0f;
    length = Sqrt(square);
    square = wanted / length;
    v->x = square * v->x;
    v->z = square * v->z;
    return length;
}

static __inline__ void Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 2.384185791015625e-07f)
        return;
    scale = 1.0f / Sqrt(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ MobyClass *FindClass(unsigned int signature)
{
    unsigned int i;

    for (i = 0; i < D_0021F410->count; i++) {
        if (D_0021F410->classes[i].signature == signature)
            return &D_0021F410->classes[i];
    }
    return 0;
}

static __inline__ Moby *Spawn(unsigned int signature, Matrix *matrix)
{
    MobyClass *mobyClass = FindClass(signature);

    if (mobyClass == 0)
        return 0;
    return func_07C350(mobyClass, signature, matrix, 0xFF);
}

void func_157E88(Matrix *source, Vec4 *position)
{
    Matrix matrix;
    Vec4 direction;
    unsigned int i;

    PlaceMatrix(&matrix, source, position);
    for (i = 0; i < D_0021FB30; i++) {
        Moby *moby = Spawn(0xF858C9D7, &matrix);
        void *data;
        float tilt;

        if (moby == 0)
            continue;
        data = moby->data;
        if (i == 0) {
            direction.x = matrix.forward.x;
            direction.y = matrix.forward.y;
            direction.z = matrix.forward.z;
        } else {
            RandomDirection(&direction);
        }
        tilt = RandomRange(0.7853982f, 1.0471976f);
        SetFlatLength(&direction, cosf(tilt));
        direction.y = sinf(tilt);
        Normalize(&direction);
        func_1E03B8(moby, data, D_00237998, &direction, -1);
    }
}
