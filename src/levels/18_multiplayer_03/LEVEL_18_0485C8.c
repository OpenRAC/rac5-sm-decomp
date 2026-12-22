/* RAC5 role
 * Symbol: func_0485C8
 * Name: PushOutOfBox
 * Kind: descriptive
 * Subsystem: Collision / Resolution
 * Confidence: high
 * Behavior: Takes the position of an object raised by 0.75 and pushes a
 *   sphere of radius 0.4 at that point out of an oriented box given by its
 *   center, half sizes and three axes. When the sphere touched the box, the
 *   difference between the pushed and the original point is added to the
 *   accumulated offset of the object at +0xAA4.
 * Evidence: func_0FC128 moves the point out of the box and tells whether it
 *   touched; the last argument is the squared length of the first axis. Eight
 *   calls from neighbouring functions pass the object and a box. The use of
 *   the accumulated offset is not visible here.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0485C8; one complete USA placement
 */

/* LEVEL_18.REL:0x0485C8 */
typedef struct {
    float x, y, z;
    float w;
} Vec4;

typedef struct {
    char pad00[0x30];
    Vec4 pos;
    char pad40[0xAA4 - 0x40];
    Vec4 acc;
} Obj;

extern int func_0FC128(Vec4 *p, float radius, const Vec4 *center, const Vec4 *half, const Vec4 *axis_x, const Vec4 *axis_y, const Vec4 *axis_z, float scale_squared);

static __inline__ void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddTo(Vec4 *out, const Vec4 *a)
{
    out->x += a->x;
    out->y += a->y;
    out->z += a->z;
}

static __inline__ float Dot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void func_0485C8(Obj *o, const Vec4 *center, const Vec4 *half, const Vec4 *axis)
{
    Vec4 point[2];
    Vec4 push;
    unsigned char touched;

    Copy(&point[0], &o->pos);
    point[0].y += 0.75f;
    Copy(&point[1], &point[0]);
    touched = func_0FC128(&point[0], 0.4f, center, half, &axis[0], &axis[1], &axis[2], Dot(axis, axis));
    if (touched) {
        Subtract(&push, &point[0], &point[1]);
        AddTo(&o->acc, &push);
    }
}
