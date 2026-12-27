/* RAC5 role
 * Symbol: func_173030
 * Name: UpdateBeamPoints
 * Kind: inferred
 * Subsystem: Weapons / Flexible beam
 * Confidence: medium
 * Behavior: Moves the eight points of a flexible beam. With the reset flag
 *   set it lays them on the front axis of the matrix at even steps of the beam
 *   length and clears the flag. Otherwise each point moves toward its place on
 *   that axis, by two thirds of a unit at most or all the way when it is
 *   nearer. It also builds a local matrix for each part from the point before
 *   it and the up axis.
 * Evidence: The point array at 0x218, the length at 0x278 and the reset byte
 *   at 0x14 of the data at offset 0x58 are the only memory written. The part
 *   matrices stay on the stack and are not used afterwards. The object that
 *   owns the beam is not named.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x174388
 */

/* LEVEL_01.REL:0x174388 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Matrix {
    Vec4 side;
    Vec4 up;
    Vec4 front;
    Vec4 pos;
} Matrix;

typedef struct Beam {
    char pad000[0x14];
    unsigned char reset;
    char pad015[0x203];
    Vec3 points[8];
    float length;
} Beam;

typedef struct Object {
    char pad00[0x58];
    Beam *beam;
} Object;

extern float sqrtf(float x);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Copy4(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void SetMatrix(Matrix *out, float fx, float fy, float fz, float fw, float sx, float sy, float sz, float sw,
                             float ux, float uy, float uz, float uw, float px, float py, float pz, float pw)
{
    out->front.x = fx;
    out->front.y = fy;
    out->front.z = fz;
    out->front.w = fw;
    out->side.x = sx;
    out->side.y = sy;
    out->side.z = sz;
    out->side.w = sw;
    out->up.x = ux;
    out->up.y = uy;
    out->up.z = uz;
    out->up.w = uw;
    out->pos.x = px;
    out->pos.y = py;
    out->pos.z = pz;
    out->pos.w = pw;
}

static inline void CopyMatrix(Matrix *out, const Matrix *in)
{
    SetMatrix(out, in->front.x, in->front.y, in->front.z, in->front.w, in->side.x, in->side.y, in->side.z, in->side.w,
              in->up.x, in->up.y, in->up.z, in->up.w, in->pos.x, in->pos.y, in->pos.z, in->pos.w);
}

static inline void Add(Vec3 *out, const Vec3 *a)
{
    out->x += a->x;
    out->y += a->y;
    out->z += a->z;
}

static inline void Step(Vec3 *out, const Vec3 *a, float k)
{
    out->x += a->x * k;
    out->y += a->y * k;
    out->z += a->z * k;
}

static inline void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static inline void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Normalize(Vec3 *v)
{
    float square = Dot(v, v);
    float k;

    if (square < 2.3841858e-07f)
        return;
    square = Sqrt(square);
    k = 1.0f / square;
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline void Build(Matrix *part, const Vec4 *tip, const Vec3 *up)
{
    Sub((Vec3 *)&part->front, (const Vec3 *)tip, (Vec3 *)&part->pos);
    Normalize((Vec3 *)&part->front);
    part->front.w = 0.0f;
    Cross((Vec3 *)&part->side, up, (Vec3 *)&part->front);
    part->side.w = 0.0f;
    Normalize((Vec3 *)&part->side);
    Cross((Vec3 *)&part->up, (Vec3 *)&part->front, (Vec3 *)&part->side);
    part->up.w = 0.0f;
}

void func_173030(Object *object, const Matrix *base, int strong)
{
    Beam *beam = object->beam;
    Matrix parts[8]; /* the finished matrices are not used after the loops */
    float step = beam->length * 0.125f;

    Copy4(&parts[0].pos, &base->pos);
    if (beam->reset) {
        unsigned int i;

        CopyMatrix(&parts[0], base);
        for (i = 1; i < 8; i++) {
            CopyMatrix(&parts[i], base);
            Step((Vec3 *)&parts[i].pos, (Vec3 *)&parts[i].front, step * (float)i);
            Copy(&beam->points[i - 1], (Vec3 *)&parts[i].pos);
        }
        AddScaled(&beam->points[7], (Vec3 *)&base->pos, (Vec3 *)&base->front, beam->length);
        beam->reset = 0;
    } else {
        Vec4 tip;
        unsigned int i;
        Vec3 delta;

        tip.w = 1.0f;
        Copy((Vec3 *)&tip, (Vec3 *)&base->pos);
        for (i = 0; i < 8; i++) {
            float square;

            AddScaled((Vec3 *)&tip, (Vec3 *)&base->pos, (Vec3 *)&base->front, step * (float)(i + 1));
            Sub(&delta, (Vec3 *)&tip, &beam->points[i]);
            square = Dot(&delta, &delta);
            if (square < 0.6399999f) {
                Add(&beam->points[i], &delta);
            } else {
                float length = Sqrt(square);

                Step(&beam->points[i], &delta, (0.6666667f * STEP) / length);
            }
            if (i != 7) {
                Copy((Vec3 *)&parts[i + 1].pos, &beam->points[i]);
                parts[i + 1].pos.w = 1.0f;
            }
            Build(&parts[i], &tip, (const Vec3 *)&base->up);
        }
    }
}
