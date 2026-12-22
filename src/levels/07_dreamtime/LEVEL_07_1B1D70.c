/* RAC5 role
 * Symbol: func_1B1D70
 * Name: BuildLookAtAxes
 * Kind: descriptive
 * Subsystem: Vector math / Orientation
 * Confidence: high
 * Behavior: Builds the three unit axes of a frame that looks from one point
 *   to another. The forward axis is the normalized difference of the points,
 *   the right axis comes from a fixed up vector and forward, and the up axis
 *   from forward and right.
 * Evidence: The fixed vector is D_0022CB88 and both derived axes are
 *   normalized cross products. The function does not write the fourth value of
 *   each row or the position.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1B1D70; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1B1D70 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 right;
    float unk_0C;
    Vec3 up;
    float unk_1C;
    Vec3 forward;
    float unk_2C;
} Matrix;

extern Vec3 D_0022CB88;
extern float sqrtf(float x);

static __inline__ void Sub3(Vec3 *dst, Vec3 *a, Vec3 *b)
{
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

static __inline__ void Cross3(Vec3 *dst, Vec3 *a, Vec3 *b)
{
    dst->x = a->y * b->z - a->z * b->y;
    dst->y = a->z * b->x - a->x * b->z;
    dst->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize3(Vec3 *v)
{
    float length_squared = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (length_squared < 2.3841857910156250e-07f) {
        return;
    }
    scale = 1.0f / sqrtf(length_squared);
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

static __inline__ void CrossUnit3(Vec3 *dst, Vec3 *a, Vec3 *b)
{
    Cross3(dst, a, b);
    Normalize3(dst);
}

void func_1B1D70(Matrix *matrix, Vec3 *from, Vec3 *to)
{
    Sub3(&matrix->forward, to, from);
    Normalize3(&matrix->forward);
    CrossUnit3(&matrix->right, &D_0022CB88, &matrix->forward);
    CrossUnit3(&matrix->up, &matrix->forward, &matrix->right);
}
