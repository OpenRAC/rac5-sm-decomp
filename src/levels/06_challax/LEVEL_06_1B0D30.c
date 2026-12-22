/* RAC5 role
 * Symbol: func_1B0D30
 * Name: TorsoRocket::activate
 * Kind: inferred
 * Subsystem: Weapons / Homing rocket
 * Confidence: medium
 * Behavior: Starts a homing rocket: clears its timer, sets its delay to 0.1
 *   and takes its position lowered by 0.5. It aims at the target point, with
 *   the height taken from a separate routine, normalizes that direction,
 *   builds the right and up axes from the fixed up vector and returns 1.
 * Evidence: func_018B30 fills the target point and func_014380 supplies its
 *   height; D_00206D08 is used as the up vector. The class name comes from the
 *   activation callback table, and the use of the last cleared field is not
 *   confirmed.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x1B0D30; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x1B0D30 */
typedef struct { float x, y, z, w; } Vec4;

typedef struct Data {
    char pad00[4];
    float f04;
    float f08;
    char pad0C[0xC];
    float f18;
} Data;

typedef struct Obj {
    Vec4 right;
    Vec4 up;
    Vec4 fwd;
    Vec4 pos;
    char pad40[0x14];
    Data *data;
    char pad58[0x18];
    float timer;
} Obj;

extern float D_00206D08[4];
extern float sqrtf(float x);
extern void func_018B30(float dst[4]);
extern float func_014380(void);

static __inline__ void Copy(Vec4 *o, Vec4 *a)
{
    o->x = a->x;
    o->y = a->y;
    o->z = a->z;
    o->w = a->w;
}

static __inline__ void Sub(Vec4 *o, Vec4 *a, Vec4 *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static __inline__ void Scale(Vec4 *o, Vec4 *v, float s)
{
    o->x = v->x * s;
    o->y = v->y * s;
    o->z = v->z * s;
}
static __inline__ void Normalize(Vec4 *v)
{
    float len = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(len < 2.3841858e-07f))
        Scale(v, v, 1.0f / sqrtf(len));
}

static __inline__ void Cross(Vec4 *o, Vec4 *a, Vec4 *b)
{
    o->x = a->y * b->z - a->z * b->y;
    o->y = a->z * b->x - a->x * b->z;
    o->z = a->x * b->y - a->y * b->x;
}

int func_1B0D30(Obj *o)
{
    Data *d = o->data;
    Vec4 tgt;
    Vec4 q;

    o->timer = 0.0f;
    d->f08 = 0.1f;
    d->f04 = 0.0f;
    Copy(&q, &o->pos);
    q.y -= 0.5f;
    func_018B30((float *)&tgt);
    tgt.y = func_014380();
    Sub(&o->fwd, &tgt, &q);
    Normalize(&o->fwd);
    Cross(&o->right, (Vec4 *)D_00206D08, &o->fwd);
    o->right.w = 0.0f;
    Normalize(&o->right);
    Cross(&o->up, &o->fwd, &o->right);
    o->up.w = 0.0f;
    d->f18 = 0.0f;
    return 1;
}
