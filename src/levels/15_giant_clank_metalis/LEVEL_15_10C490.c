/* RAC5 role
 * Symbol: func_10C490
 * Name: PrepareTravelProfile
 * Kind: descriptive
 * Subsystem: Giant Clank / Movement
 * Confidence: medium
 * Behavior: Fills the derived fields of a movement record. It scales the
 *   difference of the first two values by 2 to the power of -31, doubles the
 *   stored vector and takes its length, and stores the inverse of the travel
 *   time and the share of it spent accelerating.
 * Evidence: func_0E5A10 solves the travel time for a distance, a speed and
 *   an acceleration and returns the acceleration share. The scale is the
 *   inverse of the range of rand, so the first two values are probably the
 *   limits of a random range.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x10C490, LEVEL_21.REL + 0x10C490; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x10C490 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float low;
    float high;
    Vec3 half;
    float speed;
    float acceleration;
    char pad_1C[0x28 - 0x1C];
    float range;
    float length;
    Vec3 offset;
    float rate;
    float share;
} Motion;

extern float sqrtf(float x);
extern void func_0E5A10(float *time, float *share, float distance, float speed, float acceleration);

static __inline__ void Scale(Vec3 *out, const Vec3 *v, float s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static __inline__ float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

void func_10C490(Motion *motion)
{
    float length;
    float share;
    float time;
    Vec3 offset;

    motion->range = (motion->high - motion->low) * 4.656613e-10f;
    Scale(&offset, &motion->half, 2.0f);
    length = Length(&offset);
    func_0E5A10(&time, &share, length, motion->speed, motion->acceleration);
    motion->length = length;
    motion->offset = offset;
    motion->rate = 1.0f / time;
    motion->share = share;
}
