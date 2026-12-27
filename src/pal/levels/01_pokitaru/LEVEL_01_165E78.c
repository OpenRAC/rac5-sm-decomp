/* RAC5 role
 * Symbol: func_165E78
 * Name: DropshipB::activate
 * Kind: inferred
 * Subsystem: Level 01 / Dropship
 * Confidence: high
 * Behavior: Starts a dropship. It installs func_168080 as the update
 *   function of its mover, relocates the path pointer and two more pointers of
 *   the level record, and fails when the path or the second pointer is empty
 *   or the byte at +0x16 of the path is 0. It multiplies the stored speed by about 2.4, takes
 *   the first path point as position, turns the third axis toward the second
 *   path point, rebuilds the other two axes, clears the timer and sets object
 *   flag 0x20. Returns 1 on success.
 * Evidence: The class table places this function in the activate slot of
 *   DropshipB. D_00206D94 is the base that is added to stored level offsets,
 *   as in the other activate functions. Path points are 16 bytes apart.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x1671B0
 */

/* LEVEL_01.REL:0x1671B0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Path {
    char pad_00[4];
    float *pts;
    char pad_08[0xE];
    unsigned char closed;
} Path;

typedef struct Info {
    char pad_00[0xA0];
    float speed;
    char pad_A4[0xC];
    Path *path;
    void *landing;
    void *marker;
} Info;

typedef struct Obj Obj;

typedef struct Mover {
    char pad_00[0xDC];
    void (*update)(Obj *o);
} Mover;

struct Obj {
    float m[4][4];
    char pad_40[8];
    Mover *mover;
    char pad_4C[8];
    Info *info;
    char pad_58[0xC];
    unsigned int flags;
    char pad_68[8];
    float timer;
};

extern int D_00206D94;

extern float sqrtf(float x);
extern void func_168080(Obj *o);

static __inline__ int Relocate(int *p)
{
    if (*p == 0) {
        return 0;
    }
    *p = D_00206D94 + *p;
    return 1;
}

static __inline__ void Normalize(float *v)
{
    float len = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    float inv;

    if (len < 2.384185791015625e-07f) {
        return;
    }
    len = sqrtf(len);
    inv = 1.0f / len;
    v[0] *= inv;
    v[1] *= inv;
    v[2] *= inv;
}

static __inline__ void Cross(float *d, const float *a, const float *b)
{
    d[0] = a[1] * b[2] - a[2] * b[1];
    d[1] = a[2] * b[0] - a[0] * b[2];
    d[2] = a[0] * b[1] - a[1] * b[0];
}

static __inline__ void Sub3(float *d, const Vec4 *a, const float *b)
{
    d[0] = a->x - b[0];
    d[1] = a->y - b[1];
    d[2] = a->z - b[2];
}

int func_165E78(Obj *o)
{
    Info *info;
    Vec4 next;

    info = o->info;
    o->mover->update = func_168080;
    if (!Relocate((int *)&info->path)) {
        return 0;
    }
    if (info->path->closed == 0) {
        return 0;
    }
    if (!Relocate((int *)&info->landing)) {
        return 0;
    }
    Relocate((int *)&info->marker);
    info->speed *= (2.0f * STEP);
    o->m[3][0] = info->path->pts[0];
    o->m[3][1] = info->path->pts[1];
    o->m[3][2] = info->path->pts[2];
    next.w = 1.0f;
    next.x = info->path->pts[4];
    next.y = info->path->pts[5];
    next.z = info->path->pts[6];
    Sub3(o->m[2], &next, o->m[3]);
    Normalize(o->m[2]);
    Cross(o->m[0], o->m[1], o->m[2]);
    o->m[0][3] = 0.0f;
    Normalize(o->m[0]);
    Cross(o->m[1], o->m[2], o->m[0]);
    o->m[1][3] = 0.0f;
    o->flags |= 0x20;
    o->timer = 0.0f;
    return 1;
}
