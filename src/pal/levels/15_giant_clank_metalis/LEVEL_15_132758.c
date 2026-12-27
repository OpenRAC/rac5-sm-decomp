/* RAC5 role
 * Symbol: func_132758
 * Name: SmoothCameraOffset
 * Kind: descriptive
 * Subsystem: Camera / Smoothing
 * Confidence: high
 * Behavior: Computes the difference between the camera rig's current and
 *   reference positions in single precision and passes each axis through a
 *   damped filter that starts from 0. The result, converted back to double
 *   precision, is added to the reference to give the new current position and
 *   its float copy. The negated offset is stored and published, or set to zero
 *   when the rig's flag is set, and two helpers then receive the offset and
 *   the view vector.
 * Evidence: func_13F5D8 and func_13F580 subtract and add doubles,
 *   func_13FD48 and func_140038 convert between double and float, and the
 *   filter keeps a value, a rate and a target per axis with the step
 *   D_002F3D18. What func_131CB0 does with the offset is still unknown.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x133E48
 */

/* LEVEL_15.REL:0x133E48 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    double x, y, z;
} Position;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float value;
    float rate;
    float target;
} AxisFilter;

typedef struct {
    Position current;
    Position reference;
    Vec3 current_float;
    char pad3C[0x60];
    Vec3 view;
    char padA8[0xC];
    Vec3 offset;
    Vec3 saved_offset;
    Vec3 published_offset;
    char padD8[0x70];
    AxisFilter filter[3];
    unsigned char flag;
} CameraRig;

extern CameraRig D_002F3D20;
extern float D_002F3D18;
extern double func_13F5D8(double left, double right);
extern double func_13F580(double left, double right);
extern int func_13FD48(int);
extern double func_140038(float value);
extern void func_131CB0(Vec3 *offset);
extern void func_013B30(unsigned int index, float *src);

static __inline__ void SubPosition(Position *d, Position *a, Position *b)
{
    d->x = func_13F5D8(a->x, b->x);
    d->y = func_13F5D8(a->y, b->y);
    d->z = func_13F5D8(a->z, b->z);
}

static __inline__ void AddPosition(Position *d, Position *a, Position *b)
{
    d->x = func_13F580(a->x, b->x);
    d->y = func_13F580(a->y, b->y);
    d->z = func_13F580(a->z, b->z);
}

static __inline__ void ToVec3(Vec3 *d, Position *s)
{
    d->x = ((float (*)(double value))func_13FD48)(s->x);
    d->y = ((float (*)(double value))func_13FD48)(s->y);
    d->z = ((float (*)(double value))func_13FD48)(s->z);
}

static __inline__ void ToPosition(Position *d, Vec3 *s)
{
    d->x = func_140038(s->x);
    d->y = func_140038(s->y);
    d->z = func_140038(s->z);
}

static __inline__ void SetVec3(Vec3 *d, float v)
{
    d->x = v;
    d->y = v;
    d->z = v;
}

static __inline__ void NegateVec3(Vec3 *d, Vec3 *s)
{
    d->x = -s->x;
    d->y = -s->y;
    d->z = -s->z;
}

static __inline__ void FilterAxis(AxisFilter *axis, float step)
{
    float error;
    float rate;
    float change;

    error = axis->value - axis->target;
    rate = (axis->rate + error * (0.5f * STEP)) * step;
    change = rate + error * step;
    axis->value = change + axis->target;
    axis->rate = rate - change * (0.5f * STEP);
}

static __inline__ void CopyVec3(Vec3 *d, Vec3 *s)
{
    *d = *s;
}

void func_132758(void)
{
    Position difference;
    Vec3 component;
    float step;
    float *value;
    int i;

    SubPosition(&difference, &D_002F3D20.current, &D_002F3D20.reference);
    ToVec3(&component, &difference);
    step = D_002F3D18;
    value = &component.x;
    for (i = 0; i < 3; i++) {
        D_002F3D20.filter[i].value = 0.0f;
        D_002F3D20.filter[i].target = *value;
        FilterAxis(&D_002F3D20.filter[i], step);
        *value++ = D_002F3D20.filter[i].value;
    }
    ToPosition(&difference, &component);
    if (D_002F3D20.flag) {
        SetVec3(&D_002F3D20.offset, 0.0f);
    } else {
        NegateVec3(&D_002F3D20.offset, &component);
        D_002F3D20.saved_offset = D_002F3D20.offset;
    }
    CopyVec3(&D_002F3D20.published_offset, &D_002F3D20.saved_offset);
    AddPosition(&D_002F3D20.current, &D_002F3D20.reference, &difference);
    ToVec3(&D_002F3D20.current_float, &D_002F3D20.current);
    func_131CB0(&D_002F3D20.offset);
    func_013B30(0, &D_002F3D20.view.x);
}
