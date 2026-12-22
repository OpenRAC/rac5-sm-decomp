/* RAC5 role
 * Symbol: func_1B6028
 * Name: ThrowRandomPiece
 * Kind: descriptive
 * Subsystem: Effects / Debris
 * Confidence: medium
 * Behavior: Takes a point. Builds a matrix at that point with a random
 *   orientation (two random unit vectors completed by func_138660), picks one
 *   of the three 0xF0-byte records of D_003E7CD8 at random and a random unit
 *   direction whose first two components are within 0.3, and passes all of
 *   them to func_2034E8 with a factor of 1.
 * Evidence: The caller LEVEL_08:0x1B5AF8 calls this function for each piece
 *   of a broken obstruction. func_138660 is the basis builder; that
 *   func_2034E8 creates the thrown object is inferred from this use.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1B6028; one complete USA placement
 */

/* LEVEL_08.REL:0x1B6028 */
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

typedef struct Piece {
    char pad00[0xF0];
} Piece;

extern Piece D_003E7CD8[3];

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void func_138660(Vec4 *right, Vec4 *up, const Vec4 *front, const Vec4 *guide);
extern void func_2034E8(Piece *item, Matrix *matrix, Vec3 *direction, float scale);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * 4.656612873077393e-10f);
}

static inline int RandomInt(int low, int high)
{
    int range = high - low;

    return low + rand() % range;
}

static inline void RandomDirection(Vec4 *out)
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

static inline void SetPosition(Matrix *m, const Vec3 *p)
{
    m->position.x = p->x;
    m->position.y = p->y;
    m->position.z = p->z;
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->front.w = 0.0f;
    m->position.w = 1.0f;
}

void func_1B6028(Vec3 *position)
{
    Matrix matrix;
    Vec3 direction;
    int kind;

    RandomDirection(&matrix.front);
    RandomDirection(&matrix.up);
    SetFront(&matrix, &matrix.front);
    SetPosition(&matrix, position);
    kind = RandomInt(0, 3);
    direction.x = RandomFloat(-0.3f, 0.3f);
    direction.y = RandomFloat(-0.3f, 0.3f);
    direction.z = sqrtf(1.0f - direction.x * direction.x - direction.y * direction.y);
    func_2034E8(&D_003E7CD8[kind], &matrix, &direction, 1.0f);
}
