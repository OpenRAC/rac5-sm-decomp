/* RAC5 role
 * Symbol: func_19A048
 * Name: SetupTargetCamera
 * Kind: descriptive
 * Subsystem: Camera / System setup
 * Confidence: high
 * Behavior: Computes a camera position 42 units along the target frame axis
 *   from the target position, and the normalized direction from there back to
 *   the target. Fills the static 4x4 matrix with the side vector, the default
 *   up vector, the direction and the position, stores the matrix with a scale
 *   that depends on the aspect ratio, and registers the update callback for
 *   camera system 0.
 * Evidence: func_000E90 is CAMERA_SetSystemUpdate and receives system 0, the
 *   callback at D_00001180 and the parameter record D_003B14C0; the side row
 *   is the cross product of D_00231808 and the direction. The meaning of the
 *   scale values is inferred from g_AspectRatioID only.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x19A048; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x19A048 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Matrix {
    Vec4 row[4];
} Matrix;

typedef struct Frame {
    char pad0[0x20];
    Vec3 axis;
    char pad1[4];
    Vec3 pos;
} Frame;

typedef struct Holder {
    Frame *frame;
} Holder;

typedef struct Target {
    char pad[0x54];
    Holder *holder;
} Target;

typedef struct CamParams {
    Matrix *m;
    int w4;
    float scale;
} CamParams;

extern Matrix D_003B1480;
extern CamParams D_003B14C0;
extern Vec4 D_00231808;
extern int g_AspectRatioID;
extern char D_00001180[];
extern void func_000E90(int index, void *update, void *params);
extern float sqrtf(float x);

static __inline__ void Cross(Vec4 *d, Vec4 *a, Vec3 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

static __inline__ void SetDirection(Vec4 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void SetPosition(Vec4 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = 1.0f;
}

static __inline__ void Copy4(Vec4 *d, Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static __inline__ void SetParams(Matrix *m)
{
    D_003B14C0.m = m;
    D_003B14C0.w4 = 0;
    if (g_AspectRatioID == 0)
        D_003B14C0.scale = 0.26661667f;
    else
        D_003B14C0.scale = 0.2f;
}

void func_19A048(Target *t)
{
    Holder *h;
    Vec3 pos;
    Vec3 dir;
    Vec3 *p;
    float len2;
    float inv;

    h = t->holder;
    p = &h->frame->axis;
    pos.x = p->x * 42.0f;
    pos.y = p->y * 42.0f;
    pos.z = p->z * 42.0f;
    p = &h->frame->pos;
    pos.x += p->x;
    pos.y += p->y;
    pos.z += p->z;
    SetPosition(&D_003B1480.row[3], &pos);
    p = &h->frame->pos;
    dir.x = p->x - pos.x;
    dir.y = p->y - pos.y;
    dir.z = p->z - pos.z;
    len2 = dir.x * dir.x + dir.y * dir.y + dir.z * dir.z;
    if (!(len2 < 2.384185791015625e-07f)) {
        inv = 1.0f / sqrtf(len2);
        dir.x *= inv;
        dir.y *= inv;
        dir.z *= inv;
    }
    SetDirection(&D_003B1480.row[2], &dir);
    Copy4(&D_003B1480.row[1], &D_00231808);
    Cross(&D_003B1480.row[0], &D_00231808, &dir);
    SetParams(&D_003B1480);
    func_000E90(0, D_00001180, &D_003B14C0);
}
