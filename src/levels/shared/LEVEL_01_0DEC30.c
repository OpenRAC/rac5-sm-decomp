/* RAC5 role
 * Symbol: func_0DEC30
 * Name: PlaceOffsetPoint
 * Kind: descriptive
 * Subsystem: Vector math / Transform
 * Confidence: high
 * Behavior: Turns the offset stored at 0x28 of a settings record into a
 *   world point with the axes and the position of a matrix. When a second
 *   matrix is given, the point is then moved towards the position of that
 *   matrix by half of the given distance; the direction is left unscaled when
 *   the two points are almost equal. The result is written to the output
 *   vector. Returns nothing.
 * Evidence: The body scales the three axes by the offset components, adds
 *   the position row and normalizes the difference to the second position with
 *   sqrtf. It is called three times by the function at LEVEL_01:0x0DEE18,
 *   which has no source yet, so the use of the point is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0DEC30, LEVEL_02.REL + 0x0E55C0,
 *   LEVEL_03.REL + 0x0DEA18 and 11 more placements of this source; 14 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x0DEC30 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 right;
    float right_w;
    Vec3 up;
    float up_w;
    Vec3 front;
    float front_w;
    Vec3 position;
    float position_w;
} Matrix;

typedef struct {
    char pad_00[0x28];
    Vec3 offset;
} Settings;

extern float sqrtf(float x);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void Scale(Vec3 *out, const Vec3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static inline void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    Set(out, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void Accumulate(Vec3 *out, const Vec3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static inline void SetLength(Vec3 *v, float length)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.384185791015625e-7f)) {
        float current = Sqrt(square);
        float scale = length / current;

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

void func_0DEC30(Vec3 *out, const Settings *settings, const Matrix *target, const Matrix *matrix, float distance)
{
    const Vec3 *offset = &settings->offset;
    Vec3 step;

    Scale(&step, &matrix->right, offset->x);
    Add(out, &matrix->position, &step);
    Scale(&step, &matrix->up, offset->y);
    Accumulate(out, &step);
    Scale(&step, &matrix->front, offset->z);
    Accumulate(out, &step);
    if (target != 0) {
        Subtract(&step, &target->position, out);
        SetLength(&step, distance * 0.5f);
        Accumulate(out, &step);
    }
}
