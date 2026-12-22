/* RAC5 role
 * Symbol: func_1571F0
 * Name: ActivateButterfly
 * Kind: descriptive
 * Subsystem: Moby classes / Butterfly
 * Confidence: high
 * Behavior: Turns the stored path offset into a pointer, then returns 0 when
 *   there is no path or the speed is within 1e-05 of zero. Otherwise moves the
 *   object to the first path point, builds its three axes from the direction
 *   of the first path segment, converts the speed to a per-update value and
 *   returns 1.
 * Evidence: The function is the activate callback registered for the class
 *   Butterfly. The path offset is added to the base D_00206D94 and the side
 *   axis is a cross product with the vector D_00217E88.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1571F0; one complete USA placement
 */

/* LEVEL_01.REL:0x1571F0 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Path {
    int count;
    Vec4 *points;
} Path;

typedef struct Data {
    char pad_00[0x4C];
    Path *path;
    float speed;
} Data;

typedef struct Obj {
    Vec3 right;
    int w0C;
    Vec3 up;
    int w1C;
    Vec3 fwd;
    int w2C;
    Vec3 pos;
    char pad_3C[0x18];
    Data *data;
} Obj;

extern int D_00206D94;
extern Vec3 D_00217E88;

extern float sqrtf(float x);
extern float fabsf(float x);

static __inline__ int ResolvePath(Path **path)
{
    if (*path == 0) {
        return 0;
    }
    *path = (Path *)(D_00206D94 + (int)*path);
    return 1;
}

static __inline__ int NearZero(float v)
{
    return fabsf(v) <= 1e-05f;
}

static __inline__ void Copy(Vec3 *o, Vec3 *a)
{
    o->x = a->x;
    o->y = a->y;
    o->z = a->z;
}

static __inline__ void Sub(Vec3 *o, Vec3 *a, Vec3 *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static __inline__ void Normalize(Vec3 *v)
{
    float len = v->x * v->x + v->y * v->y + v->z * v->z;
    float k;

    if (len < 2.3841858e-07f) {
        return;
    }
    k = 1.0f / sqrtf(len);
    v->x = v->x * k;
    v->y = v->y * k;
    v->z = v->z * k;
}

static __inline__ void Cross(Vec3 *o, Vec3 *a, Vec3 *b)
{
    o->x = a->y * b->z - a->z * b->y;
    o->y = a->z * b->x - a->x * b->z;
    o->z = a->x * b->y - a->y * b->x;
}

int func_1571F0(Obj *o)
{
    Data *data = o->data;
    Path *path;
    Vec4 *points;

    if (!ResolvePath(&data->path)) {
        return 0;
    }
    if ((unsigned char)NearZero(data->speed)) {
        return 0;
    }
    path = data->path;
    Copy(&o->pos, (Vec3 *)&path->points[0]);
    points = path->points;
    Sub(&o->fwd, (Vec3 *)&points[1], (Vec3 *)&points[0]);
    Normalize(&o->fwd);
    Cross(&o->right, &D_00217E88, &o->fwd);
    o->w0C = 0;
    Normalize(&o->right);
    Cross(&o->up, &o->fwd, &o->right);
    o->w1C = 0;
    data->speed = data->speed * 0.5f * 0.033333335f * 60.0f;
    return 1;
}
