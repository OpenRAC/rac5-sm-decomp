/* RAC5 role
 * Symbol: func_17AC30
 * Name: CollectSurfaceContact
 * Kind: inferred
 * Subsystem: Movement / Surface contact
 * Confidence: medium
 * Behavior: Takes one contact of a moving object. It adds the part of the
 *   contact along the surface normal to the depth, keeps a normalized running
 *   average of the tangent, and selects the next state: 0 from state 4,
 *   otherwise 0 or 1 with a timer of 15 frames, except in state 3.
 * Evidence: The depth, the tangent and the state are written in the state
 *   record of the object and sqrtf normalizes the tangent. The callers pass
 *   the contact from a collision step; the names of the states are not
 *   established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x17AC30, LEVEL_08.REL + 0x1862F0; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_04.REL:0x17AC30 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float z;
} Vec2;

typedef struct {
    float depth_00;
    char pad_04[8];
    float length_0C;
    Vec2 tangent_10;
} Contact;

typedef struct {
    char pad_00[0x20];
    Vec3 normal_20;
    char pad_2C[0x19];
    unsigned char state_45;
    char pad_46[0x12];
    Contact *contact_58;
    char pad_5C[0x14];
    float timer_70;
} Object;

extern float sqrtf(float value);

static inline float DotXZ(const Vec3 *a, const Vec2 *b)
{
    return a->x * b->x + a->z * b->z;
}

static inline void AddNormal(Vec2 *out, const Vec2 *base, const Vec3 *normal, float amount)
{
    out->x = base->x + normal->x * amount;
    out->z = base->z + normal->z * amount;
}

static inline void AddScaled(Vec2 *out, const Vec2 *base, const Vec2 *step, float amount)
{
    out->x = base->x + step->x * amount;
    out->z = base->z + step->z * amount;
}

static inline float Sqrt(float value)
{
    return sqrtf(value);
}

static inline float Normalize(Vec2 *vector)
{
    float one = 1.0f;
    float value = vector->x * vector->x + vector->z * vector->z;
    float length;

    if (value < 2.384185791015625e-7f)
        return 0.0f;
    length = Sqrt(value);
    value = one / length;
    vector->x = value * vector->x;
    vector->z = value * vector->z;
    return length;
}

static inline void NormalizeTo(Vec2 *vector, float *length)
{
    *length = Normalize(vector);
}

void func_17AC30(Object *object, Object *other, const Vec2 *delta, const Vec2 *point, int replay)
{
    Contact *contact = object->contact_58;
    Vec2 tangent;
    float amount;

    amount = DotXZ(&object->normal_20, delta);
    contact->depth_00 += amount;
    AddNormal(&tangent, delta, &object->normal_20, -amount);
    AddScaled(&contact->tangent_10, &tangent, &contact->tangent_10, contact->length_0C);
    NormalizeTo(&contact->tangent_10, &contact->length_0C);
    if (replay) {
        if (object->state_45 == 4)
            object->state_45 = 0;
    } else if (object->state_45 != 3) {
        if (contact->depth_00 < 0.0f) {
            object->state_45 = 0;
        } else {
            object->state_45 = 1;
            object->timer_70 = 15.0f;
        }
    }
}
