/* RAC5 role
 * Symbol: func_1955D8
 * Name: SegmentCrossesObjectPlanes
 * Kind: inferred
 * Subsystem: Level objects / Segment test
 * Confidence: medium
 * Behavior: Takes the positions of a fixed actor record and of the current
 *   hero record (or a default record when func_000FE0 returns zero) as the
 *   ends of a segment and compares them with two planes of the object: the
 *   planes pass through two local offsets moved into world space and use the
 *   axis at 0x20 of the transform as normal. For state 4 it returns 0 when
 *   both ends lie outside the same plane and 1 otherwise; for other states it
 *   returns 1 only when the ends lie on opposite sides of the tested plane.
 * Evidence: func_132058 transforms an offset with the matrix of the object,
 *   and D_0023C918 and D_0023C928 are the two offsets. func_000FE0 returns the
 *   hero record or zero. What D_0024F950 stands for and the meaning of state 4
 *   are not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1955D8; one complete USA placement
 */

/* LEVEL_04.REL:0x1955D8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
} Actor;

typedef struct {
    char pad_00[0x20];
    Vec3 normal;
} Transform;

typedef struct {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0x58 - 0x46];
    Transform *transform;
} Obj;

extern Vec3 D_0023C918;
extern Vec3 D_0023C928;
extern Actor D_0024F950;
extern Actor D_00231740;

extern Actor *func_000FE0(void);
extern void func_132058(Vec3 *out, Transform *transform, Vec3 *offset);

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void GetPosition(Vec3 *out, const Actor *actor)
{
    Copy(out, &actor->position);
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

int func_1955D8(Obj *obj)
{
    Vec3 front = D_0023C918;
    Transform *transform = obj->transform;
    Vec3 back = D_0023C928;
    Vec3 from;
    Vec3 to;
    Vec3 plane;

    GetPosition(&from, &D_0024F950);
    GetPosition(&to, func_000FE0() ? func_000FE0() : &D_00231740);
    if (obj->state == 4) {
        Vec3 offset;

        func_132058(&plane, transform, &front);
        Subtract(&offset, &from, &plane);
        if (Dot(&offset, &transform->normal) > 0.0f) {
            Subtract(&offset, &to, &plane);
            if (Dot(&offset, &transform->normal) > 0.0f)
                return 0;
        } else {
            func_132058(&plane, transform, &back);
            Subtract(&offset, &from, &plane);
            if (Dot(&offset, &transform->normal) < 0.0f) {
                Subtract(&offset, &to, &plane);
                if (Dot(&offset, &transform->normal) < 0.0f)
                    return 0;
            }
        }
        return 1;
    } else {
        Vec3 offset;

        func_132058(&plane, transform, &front);
        Subtract(&offset, &from, &plane);
        if (Dot(&offset, &transform->normal) > 0.0f) {
            Subtract(&offset, &to, &plane);
            if (Dot(&offset, &transform->normal) < 0.0f)
                return 1;
        } else {
            func_132058(&plane, transform, &back);
            Subtract(&offset, &from, &plane);
            if (Dot(&offset, &transform->normal) < 0.0f) {
                Subtract(&offset, &to, &plane);
                if (Dot(&offset, &transform->normal) > 0.0f)
                    return 1;
            }
        }
        return 0;
    }
}
