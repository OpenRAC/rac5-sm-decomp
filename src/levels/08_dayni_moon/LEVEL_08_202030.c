/* RAC5 role
 * Symbol: func_202030
 * Name: BuildRandomTiltMatrix
 * Kind: descriptive
 * Subsystem: Corn / Pooled pieces
 * Confidence: medium
 * Behavior: Builds a random orientation for a new piece. The up axis is
 *   tilted by a random angle of up to 10 degrees toward a random direction,
 *   and a second random direction gives the twist around it. The three axes
 *   are made orthogonal, the position is set to zero, and the matrix is
 *   written to the output with each axis scaled by the scale of the source
 *   record.
 * Evidence: rand feeds all three angles; 0.1745329 is 10 degrees in radians.
 *   func_13A0E0 scales the three rows of a matrix and sets its fourth column.
 *   Both callers, SpawnAnimatedPiece and SpawnPieceByDistance, create pooled
 *   pieces with it, and the setup code of the Corn actors stands just before
 *   it.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x202030; one complete USA placement
 */

/* LEVEL_08.REL:0x202030 */
extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);

typedef struct Src {
    char pad00[0x2C];
    float scale;
} Src;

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
    Vec4 pos;
} Matrix;

extern void func_13A0E0(float *out, int unused, float *in, float s0, float s1, float s2);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float SineOf(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static __inline__ float RandAngle(void)
{
    float r = (float)rand() * 4.656612873077393e-10f;

    r = r + r;
    return r * 3.1415927410125732f;
}

static __inline__ void Cross(Vec4 *out, Vec4 *a, Vec4 *b)
{
    float x = a->y * b->z - a->z * b->y;
    float y = a->z * b->x - a->x * b->z;
    float z = a->x * b->y - a->y * b->x;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (square < 2.384185791015625e-07f)
        return;
    inv = 1.0f / Sqrt(square);
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
}

void func_202030(float *out, Src *src)
{
    float dir[2];
    Matrix m;
    Vec4 *row;
    float tilt;
    float cosine;
    float sine;
    float angle;

    tilt = (float)rand() * 4.656612873077393e-10f * 0.1745329350233078f;
    cosine = cosf(tilt);
    sine = SineOf(tilt, cosine);
    angle = RandAngle();
    dir[0] = cosf(angle);
    dir[1] = sinf(angle);
    m.right.w = 0.0f;
    row = &m.up;
    row->w = 0.0f;
    row++;
    row->w = 0.0f;
    row++;
    row->w = 1.0f;
    m.up.x = sine * dir[0];
    m.up.y = cosine;
    m.up.z = sine * dir[1];
    m.pos.x = 0.0f;
    m.pos.y = 0.0f;
    m.pos.z = 0.0f;
    m.front.y = 0.0f;
    angle = RandAngle();
    m.front.x = cosf(angle);
    m.front.z = sinf(angle);
    Cross(&m.right, &m.up, &m.front);
    Normalize(&m.right);
    Cross(&m.front, &m.right, &m.up);
    func_13A0E0(out, 0, (float *)&m, src->scale, src->scale, src->scale);
}
