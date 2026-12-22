/* RAC5 role
 * Symbol: func_15C9B8
 * Name: UpdateMountedView
 * Kind: inferred
 * Subsystem: Multiplayer 03 / Mounted view
 * Confidence: medium
 * Behavior: Finds the managed object with the given id and updates the view
 *   kept in its record. The view position is a fixed offset transformed by the
 *   object, the pitch plus a constant is limited to a range, and the view
 *   direction points from that position to a spot 300 units ahead of the
 *   object. Two further axes are built from the direction and a reference
 *   vector.
 * Evidence: func_15C210 returns the element for the id, D_001D65B0 and
 *   D_001D65B4 limit the pitch, 300.0f scales the direction added to the
 *   object's position, and D_001CE2C8 is the reference vector of the first
 *   Cross. That the object is a mounted gun or vehicle is not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x15C9B8; one complete USA placement
 */

/* LEVEL_18.REL:0x15C9B8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 v;
    float pad;
} Axis;

typedef struct {
    char pad_000[0x16C];
    float pitch;
    char pad_170[0x38];
    Axis right;
    Axis up;
    Axis forward;
    Vec3 position;
} View;

typedef struct {
    Vec3 forward;
    float pad_0C;
    char pad_10[0x20];
    Vec3 position;
    char pad_3C[0x1C];
    View *view;
} Object;

extern float D_001D65B0;
extern float D_001D65B4;
extern float D_001D65B8;
extern Vec3 D_001CE2C8;

extern float sqrtf(float x);
extern float fabsf(float x);
extern Object *func_15C210(int id);
extern void func_102DB8(Vec3 *out, Object *m, Vec3 *v);

static __inline__ float *ClampRef(float *v, float *lo, float *hi)
{
    if (*v < *lo) {
        return lo;
    }
    return *hi < *v ? hi : v;
}

static __inline__ void SetVec(Vec3 *out, Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ float LengthSq(Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Scale(Vec3 *out, float s, Vec3 *v)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void AddScaled(Vec3 *out, Vec3 *a, Vec3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void Sub(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void SetLengthXZ(Vec3 *v, float length)
{
    float lengthSq = v->x * v->x + v->z * v->z;

    if (!(lengthSq < 2.384185791015625e-07f)) {
        lengthSq = length / sqrtf(lengthSq);
        v->x = lengthSq * v->x;
        v->z = lengthSq * v->z;
    }
}

static __inline__ void NormalizeSafe(Vec3 *v)
{
    float lengthSq = LengthSq(v);

    if (!(lengthSq < 2.384185791015625e-07f)) {
        float s = 1.0f / sqrtf(lengthSq);

        v->x *= s;
        v->y *= s;
        v->z *= s;
    }
}

static __inline__ void SetXYZ(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

void func_15C9B8(int id)
{
    Vec3 eye;
    Vec3 dir;
    Vec3 aim;
    float pitch;
    Object *o;
    View *view;

    o = func_15C210(id);
    if (o == 0) {
        return;
    }
    view = o->view;
    SetXYZ(&eye, 10.0f, 10.0f - view->pitch * 0.0f, 0.0f);
    func_102DB8(&eye, o, &eye);
    pitch = view->pitch + D_001D65B8;
    pitch = *ClampRef(&pitch, &D_001D65B0, &D_001D65B4);
    dir.x = o->forward.x;
    dir.z = o->forward.z;
    SetLengthXZ(&dir, 1.0f - fabsf(pitch));
    dir.y = pitch;
    Scale(&dir, 1.0f / sqrtf(LengthSq(&dir)), &dir);
    AddScaled(&aim, &o->position, &dir, 300.0f);
    Sub(&aim, &aim, &eye);
    NormalizeSafe(&aim);
    SetVec(&view->position, &eye);
    SetVec(&view->forward.v, &aim);
    Cross(&view->right.v, &D_001CE2C8, &view->forward.v);
    Cross(&view->up.v, &view->forward.v, &view->right.v);
}
