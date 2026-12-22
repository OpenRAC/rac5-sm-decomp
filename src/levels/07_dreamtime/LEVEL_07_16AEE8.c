/* RAC5 role
 * Symbol: func_16AEE8
 * Name: BreakObject
 * Kind: descriptive
 * Subsystem: Moby classes / Breakable objects
 * Confidence: medium
 * Behavior: Handles a hit on an object. Two classes of object are broken: a
 *   matching replacement moby is created at the same matrix, an effect is
 *   started a little above it, a sound is played, the camera shakes more
 *   strongly the closer the hero is, and four pieces are thrown upwards in
 *   random directions from the offsets in a table. The hit object is then
 *   removed and loses its lowest flag. A third class destroys the object found
 *   by its id, and it and every other class are removed by the common removal
 *   function.
 * Evidence: The two model pointers, heights and the third model are fields
 *   of the record D_0021B9E8, and the two piece tables at D_00234AD0 and
 *   D_00234B10 hold a class kind and an offset for each of four entries.
 *   func_1C3A90 creates a moby from two configs, a matrix and a direction,
 *   func_0A22D0 starts a camera shake and func_0011D8 returns the hero. The
 *   names of the classes are not in the module.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x16AEE8; one complete USA placement
 */

/* LEVEL_07.REL:0x16AEE8 */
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
    char pad28[0x1C];
} MobyClass;

typedef struct {
    char pad00[0x34];
    MobyClass *classes;
    unsigned int count;
} ClassTable;

typedef struct {
    void *model;
} Model;

typedef struct {
    Matrix matrix;
    Model *model;
    char pad44[0x1D];
    unsigned char flags;
} Moby;

typedef struct {
    int kind;
    Vec3 offset;
} Piece;

typedef struct {
    void *model;
    float height;
} Breakable;

typedef struct {
    char pad00[8];
    Breakable tall;
    void *owned;
    char pad14[0x0C];
    Breakable small;
} Breakables;

typedef struct {
    char pad00[0x14];
    float values[4];
} Sound;

extern ClassTable *D_0021B090;
extern Sound *D_0021B9CC;
extern Breakables D_0021B9E8;
extern char D_00223F30[];
extern Piece D_00234AD0[4];
extern Piece D_00234B10[4];
extern char D_00234B60[];
extern char D_00234B78[];
extern char D_0024F650[];

extern float cosf(float x);
extern int rand(void);
extern float sqrtf(float x);
extern Moby *func_0011D8(void);
extern void func_0734A0(Matrix *matrix, char *a, char *b);
extern Moby *func_07E6D8(MobyClass *mobyClass, unsigned int signature, Matrix *matrix, int alpha);
extern void func_07E7F0(Moby *moby, int notify);
extern void func_082B38(Moby *moby, Sound *sound, void *handle, int loop, int a, int b, int priority, int c,
                        float f0, float f1, float f2, float f3);
extern void func_086728(Moby *moby);
extern void func_0A22D0(int index, float x, float y, float w);
extern Moby *func_1981C0(Moby *moby);
extern void func_19B798(Moby *moby);
extern Moby *func_1C3A90(char *a, char *b, int kind, Matrix *matrix, Vec4 *direction);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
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

static __inline__ float DistanceSquared(Vec4 *a, Vec4 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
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

static __inline__ MobyClass *FindClass(unsigned int signature)
{
    unsigned int i;

    for (i = 0; i < D_0021B090->count; i++) {
        if (D_0021B090->classes[i].signature == signature)
            return &D_0021B090->classes[i];
    }
    return 0;
}

static __inline__ Moby *Spawn(unsigned int signature, unsigned int key, Matrix *matrix)
{
    MobyClass *mobyClass = FindClass(signature);

    if (mobyClass == 0)
        return 0;
    return func_07E6D8(mobyClass, key, matrix, 0xFF);
}

static __inline__ void PlaySound(Moby *moby, Sound *sound)
{
    if (sound)
        func_082B38(moby, sound, 0, 0, 0, 0, 0, 1, sound->values[0], sound->values[1], sound->values[2], sound->values[3]);
}

static __inline__ void ShakeCamera(Vec4 *position)
{
    float distance = DistanceSquared(position, &func_0011D8()->matrix.position);
    float strength = 10.0f;

    if (distance > 1600.0f)
        strength = 0.0f;
    else if (distance > 169.0f)
        strength *= 1.0f - (distance - 169.0f) / 1431.0f;
    func_0A22D0(0, strength, 20.0f, 0.6f);
}

static __inline__ void Add(Vec4 *out, Vec4 *a, Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ Moby *Throw(char *a, char *b, int kind, Matrix *matrix, Vec4 *direction)
{
    return func_1C3A90(a, b, kind, matrix, direction);
}

void func_16AEE8(Moby *source, int unused, Moby *moby)
{
    Matrix matrix;
    Vec4 base;
    Vec4 direction;
    Piece *pieces;
    unsigned int count;
    unsigned int key;
    float height;
    unsigned int i;

    if (moby == 0)
        return;
    if (moby->model->model == D_0021B9E8.tall.model) {
        height = D_0021B9E8.tall.height;
        pieces = D_00234AD0;
        count = sizeof(D_00234AD0) / sizeof(D_00234AD0[0]);
        key = 0x8A3BD472;
    } else if (moby->model->model == D_0021B9E8.small.model) {
        height = D_0021B9E8.small.height;
        pieces = D_00234B10;
        count = sizeof(D_00234B10) / sizeof(D_00234B10[0]);
        key = 0xB08EA6ED;
    } else {
        if (moby->model->model == D_0021B9E8.owned) {
            Moby *owner = func_1981C0(moby);

            if (owner)
                func_07E7F0(owner, 1);
        }
        func_19B798(moby);
        return;
    }

    CopyMatrix(&matrix, &moby->matrix);
    base.x = matrix.position.x;
    base.y = matrix.position.y;
    base.z = matrix.position.z;
    Spawn(0x69657FF4, key, &matrix);
    matrix.position.y += height;
    func_0734A0(&matrix, D_0024F650, D_00223F30);
    PlaySound(source, D_0021B9CC);
    ShakeCamera(&matrix.position);
    for (i = 0; i < count; i++) {
        RandomDirection(&direction);
        direction.y = __builtin_fabsf(direction.y);
        Add(&matrix.position, &base, &pieces[i].offset);
        Throw(D_00234B78, D_00234B60, pieces[i].kind, &matrix, &direction);
    }
    func_086728(moby);
    moby->flags &= 0xFE;
}
