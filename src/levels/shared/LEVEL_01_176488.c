/* RAC5 role
 * Symbol: func_176488
 * Name: UpdateSpinAngles
 * Kind: descriptive
 * Subsystem: Moby / Rotation
 * Confidence: high
 * Behavior: Walks a linked list of batches and updates the angle of every
 *   record in each batch. The rate in degrees per second is converted to
 *   radians per frame at 30 frames per second and is added or subtracted
 *   according to a byte in the info record of the object. When the angle
 *   passes half a turn the limit value of the object is taken off or added,
 *   and the result is wrapped to between minus and plus half a turn. The
 *   element count is stored back unchanged.
 * Evidence: The constants are pi, 180, one thirtieth and two pi, and fmodf
 *   reduces the angle. Records are 0x1C bytes with the object pointer first.
 *   The object types that use these batches are not identified.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x176488, LEVEL_02.REL + 0x18CD18,
 *   LEVEL_03.REL + 0x172A88 and 3 more placements of this source; 6 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x176488 */
typedef struct {
    char pad_00[0xE];
    unsigned char reverse;
} Info;

typedef struct {
    float limit;
} Range;

typedef struct {
    char pad_00[0x54];
    Info *info;
    Range *range;
} Obj;

typedef struct {
    Obj *object;
    float rate;
    int pad_08;
    float angle;
    int pad_10[3];
} Spin;

typedef struct Batch {
    struct Batch *next;
    char pad_04[8];
    Spin *spins;
    int count;
} Batch;

typedef struct {
    char pad_00[8];
    Batch *first;
} Owner;

extern float fmodf(float a, float b);

static __inline__ float WrapAngle(const float *p)
{
    float angle = fmodf(*p, 6.2831854820251465f);

    if (angle < -3.1415927410125732f) {
        angle += 6.2831854820251465f;
    } else if (angle >= 3.1415927410125732f) {
        angle -= 6.2831854820251465f;
    }
    return angle;
}

void func_176488(Owner *owner)
{
    Batch *batch;
    Spin *spin;
    Spin *end;
    Obj *object;
    Info *info;
    Range *range;
    float angle;

    for (batch = owner->first; batch != 0; batch = batch->next) {
        spin = batch->spins;
        end = spin + batch->count;
        do {
            object = spin->object;
            info = object->info;
            range = object->range;
            if (info->reverse != 0) {
                angle = spin->angle;
                spin->angle = angle - spin->rate * 3.1415927410125732f / 180.0f * 0.03333333507180214f;
                if (spin->angle < -3.1415927410125732f) {
                    spin->angle += range->limit;
                }
            } else {
                angle = spin->angle;
                spin->angle = angle + spin->rate * 3.1415927410125732f / 180.0f * 0.03333333507180214f;
                if (spin->angle > range->limit - 3.1415927410125732f) {
                    spin->angle -= range->limit;
                }
            }
            spin->angle = WrapAngle(&spin->angle);
            spin++;
        } while (spin != end);
        batch->count = end - batch->spins;
    }
}
