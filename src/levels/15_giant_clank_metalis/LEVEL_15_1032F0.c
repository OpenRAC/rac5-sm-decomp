/* RAC5 role
 * Symbol: func_1032F0
 * Name: PrepareMotionRecord
 * Kind: descriptive
 * Subsystem: Giant Clank actors / Motion setup
 * Confidence: medium
 * Behavior: Fills the cached half of a motion record: the difference of its
 *   first two values scaled by 2^-31, twice its offset vector and the length
 *   of that vector, the reciprocal of the first value solved by func_0E5A10
 *   from that length and two more values of the record, and the second solved
 *   value. Returns nothing.
 * Evidence: All reads and writes stay in one 0x38 byte record. func_0E5A10
 *   solves a quadratic pair from a length and two parameters, which fits a
 *   distance with a speed and an acceleration. The scale 2^-31 turns a random
 *   integer into the range between the two values; the original names are
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x1032F0, LEVEL_21.REL + 0x1032F0; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x1032F0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float low;
    float high;
    Vec3 offset;
    float value_14;
    float value_18;
    float rate;
    float length;
    Vec3 span;
    float inverse;
    float value_34;
} Record;

extern float sqrtf(float x);
extern void func_0E5A10(float *first, float *second, float length, float value_14, float value_18);

static __inline__ void Scale(Vec3 *out, const Vec3 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

static __inline__ float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

void func_1032F0(Record *record)
{
    Vec3 span;
    float first;
    float second;
    float length;

    record->rate = (record->high - record->low) * 4.656612873077393e-10f;
    Scale(&span, &record->offset, 2.0f);
    length = Length(&span);
    func_0E5A10(&first, &second, length, record->value_14, record->value_18);
    record->length = length;
    record->span = span;
    record->inverse = 1.0f / first;
    record->value_34 = second;
}
