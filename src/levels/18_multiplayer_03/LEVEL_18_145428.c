/* RAC5 role
 * Symbol: func_145428
 * Name: LaunchShotAtTarget
 * Kind: descriptive
 * Subsystem: Weapons / Shot launch
 * Confidence: medium
 * Behavior: Takes the unit direction from the frame's position to the target
 *   and moves the aim point four units further along it. Copies the frame,
 *   shifts its position by the two offsets of D_001D4988 along the forward and
 *   right axes, creates an object of the class with tag 0x8A517B there, and
 *   hands it with the aim point, the owner and the second rate of the current
 *   weapon to func_1465E0.
 * Evidence: The tag search in the class list D_001B5D20 followed by
 *   func_06EEF8 is the usual creation sequence of this level. func_1465E0
 *   stores the vector from the new object to the aim point in the object's
 *   state. The meaning of the rate, read from the record of D_001D1A20 in
 *   D_001D0250, is not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x145428; one complete USA placement
 */

/* LEVEL_18.REL:0x145428 */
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

typedef struct Mat {
    Vec4 right;
    Vec4 up;
    Vec4 at;
    Vec4 pos;
} Mat;

typedef struct Class {
    char pad00[0x24];
    unsigned int tag;
    char pad28[0x1C];
} Class;

typedef struct ClassList {
    char pad00[0x34];
    Class *classes;
    unsigned int count;
} ClassList;

typedef struct Rate {
    float value;
    float w4;
} Rate;

typedef struct Weapon {
    char pad00[0x10];
    Rate rate[2];
} Weapon;

extern float D_001D4988[2];
extern ClassList *D_001B5D20;
extern int D_001D1A20;
extern Weapon D_001D0250[];

extern float sqrtf(float x);
extern void *func_06EEF8(Class *cls, int tag, Mat *frame, int flags);
extern void func_1465E0(void *shot, Vec3 *target, void *owner, float speed);

static __inline__ Class *FindClass(unsigned int tag)
{
    unsigned int i;

    for (i = 0; i < D_001B5D20->count; i++) {
        if (D_001B5D20->classes[i].tag == tag)
            return &D_001B5D20->classes[i];
    }
    return 0;
}

static __inline__ void *Create(unsigned int tag, Mat *frame)
{
    Class *cls;

    cls = FindClass(tag);
    if (cls == 0)
        return 0;
    return func_06EEF8(cls, 0, frame, 0xFF);
}

static __inline__ void Sub(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void AddScaled(Vec3 *d, Vec3 *a, Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static __inline__ void Normalize(Vec3 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 2.3841858e-07f)
        return;
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ void CopyMat(Mat *d, Mat *s)
{
    d->at.x = s->at.x;
    d->at.y = s->at.y;
    d->at.z = s->at.z;
    d->at.w = s->at.w;
    d->right.x = s->right.x;
    d->right.y = s->right.y;
    d->right.z = s->right.z;
    d->right.w = s->right.w;
    d->up.x = s->up.x;
    d->up.y = s->up.y;
    d->up.z = s->up.z;
    d->up.w = s->up.w;
    d->pos.x = s->pos.x;
    d->pos.y = s->pos.y;
    d->pos.z = s->pos.z;
    d->pos.w = s->pos.w;
}

static __inline__ float GetRate(int weapon, int mode)
{
    return D_001D0250[weapon - 16].rate[mode].value;
}

void func_145428(Mat *m, Vec3 *target, void *owner)
{
    Vec3 aim;
    Mat frame;
    void *shot;

    Sub(&aim, target, (Vec3 *)&m->pos);
    Normalize(&aim);
    AddScaled(&aim, target, &aim, 4.0f);
    CopyMat(&frame, m);
    frame.pos.x = frame.pos.x + frame.at.x * D_001D4988[1] + frame.right.x * D_001D4988[0];
    frame.pos.z = frame.pos.z + frame.at.z * D_001D4988[1] + frame.right.z * D_001D4988[0];
    shot = Create(0x8A517B, &frame);
    func_1465E0(shot, &aim, owner, GetRate(D_001D1A20, 1));
}
