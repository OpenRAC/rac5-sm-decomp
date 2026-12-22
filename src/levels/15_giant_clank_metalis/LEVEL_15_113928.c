/* RAC5 role
 * Symbol: func_113928
 * Name: PrepareEasedFlight
 * Kind: descriptive
 * Subsystem: Actors / Path movement
 * Confidence: high
 * Behavior: Fills the derived values of a flight settings record. It scales
 *   the difference of the first two values by 2 to the power -31, doubles the
 *   direction vector and takes its length, and gets the flight time and the
 *   blend part from the length, the speed and the acceleration. It stores the
 *   length, the doubled vector, the reciprocal time, the blend part and a
 *   full-turn angle times the number of turns, negated when the vector points
 *   to positive x.
 * Evidence: LEVEL_15_1119C0 calls it with a record at 0x7C of its settings,
 *   and the state update LEVEL_15:113BD0 reads the same places as the step,
 *   the blend and the turn angle of an eased path. func_0E5A10 computes the
 *   time and blend of a movement that speeds up, cruises and slows down. That
 *   the first two values bound a random number is inferred from the scale.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x113928, LEVEL_21.REL + 0x113928; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x113928 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float low;
    float high;
    Vec3 direction;
    float speed;
    float acceleration;
    float turns;
    char pad20[0x28 - 0x20];
    float step;
    float distance;
    Vec3 offset;
    float rate;
    float blend;
    float turn;
} Flight;

extern float sqrtf(float x);
extern void func_0E5A10(float *time, float *blend, float distance, float speed, float acceleration);

static __inline__ void Double(Vec3 *out, const Vec3 *v)
{
    out->x = v->x + v->x;
    out->y = v->y + v->y;
    out->z = v->z + v->z;
}

static __inline__ float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ float Sign(float x)
{
    float sign = 1.0f;

    if (x < 0.0f)
        sign = -1.0f;
    return sign;
}

void func_113928(Flight *flight)
{
    Vec3 offset;
    float time;
    float blend;
    float distance;
    float rate;
    float turn;

    flight->step = (flight->high - flight->low) * 4.656612873077393e-10f;
    Double(&offset, &flight->direction);
    distance = Length(&offset);
    func_0E5A10(&time, &blend, distance, flight->speed, flight->acceleration);
    rate = 1.0f / time;
    turn = Sign(offset.x) * -6.2831855f * flight->turns;
    flight->distance = distance;
    flight->offset = offset;
    flight->rate = rate;
    flight->blend = blend;
    flight->turn = turn;
}
