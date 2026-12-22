/* RAC5 role
 * Symbol: func_044580
 * Name: ProbeActorGround
 * Kind: descriptive
 * Subsystem: Actors / Ground contact
 * Confidence: medium
 * Behavior: Clears the grounded flag, then casts a ray from the anchor point
 *   of the actor, raised by the given height, along the direction from the
 *   anchor to the actor. When the ray hits at a positive distance, computes
 *   the hit point, lowers it again by the height if the surface is not level,
 *   adds a short push of fixed length along the ray, writes the result to the
 *   position and sets the grounded flag.
 * Evidence: func_01E550 is the accepted mesh contact query that returns the
 *   distance and the contact normal. The meaning of the point at 0x278 and of
 *   flag bit 53 as grounded are inferred from this use. The caller passes two
 *   more float values that this function does not read.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x044580; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x044580 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Contact {
    float normal[3];
    unsigned int surface;
    const void *object;
    int hitKind;
    char pad_18[8];
} Contact;

typedef struct Actor {
    char pad_00[0x30];
    Vec3 pos;
    char pad_3C[0x23C];
    Vec3 anchor;
    char pad_284[0x6DC];
    unsigned long flagsLow : 53;
    unsigned long grounded : 1;
    unsigned long flagsHigh : 10;
} Actor;

extern Vec3 D_001C4580;
extern float D_001C458C;

extern float sqrtf(float x);
extern int func_01E550(float distance, float *output, Contact *contact, const Vec3 *origin, const Vec3 *direction, unsigned int filter_mask, unsigned int filter_value, unsigned int reject_flags);

static __inline__ void Copy3(Vec3 *out, Vec3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void Add3(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub3(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void MulAdd3(Vec3 *out, Vec3 *a, float k, Vec3 *b)
{
    out->x = k * a->x + b->x;
    out->y = k * a->y + b->y;
    out->z = k * a->z + b->z;
}

static __inline__ float LenSq3(Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float Normalize3(Vec3 *v)
{
    float lenSq;
    float len;
    float inv;

    lenSq = LenSq3(v);
    if (lenSq < 2.3841858e-07f)
        return 0.0f;
    len = sqrtf(lenSq);
    inv = 1.0f / len;
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
    return len;
}

static __inline__ void ScaleTo3(Vec3 *out, Vec3 *a, float length)
{
    float k;

    k = length / sqrtf(LenSq3(a));
    out->x = k * a->x;
    out->y = k * a->y;
    out->z = k * a->z;
}

void func_044580(Actor *o, float height, float unusedB, float unusedC)
{
    Vec3 from;
    Vec3 dir;
    Contact contact;
    Vec3 hit;
    Vec3 push;
    float t;
    float len;

    o->grounded = 0;
    Copy3(&from, &o->anchor);
    from.y = from.y + height;
    dir = D_001C4580;
    Sub3(&dir, &o->pos, &o->anchor);
    len = Normalize3(&dir);
    if (func_01E550(len + 0.0f, &t, &contact, &from, &dir, 0x268, 0x200, 0) != 0 && 0.0f < t) {
        MulAdd3(&hit, &dir, t, &from);
        if (contact.normal[1] < 1.0f)
            hit.y = hit.y - height;
        ScaleTo3(&push, &dir, D_001C458C);
        Add3(&o->pos, &hit, &push);
        o->grounded = 1;
    }
}
