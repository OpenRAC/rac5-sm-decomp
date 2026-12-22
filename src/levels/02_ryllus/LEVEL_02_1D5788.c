/* RAC5 role
 * Symbol: func_1D5788
 * Name: SpawnDebrisPieces
 * Kind: descriptive
 * Subsystem: Effects / Debris
 * Confidence: medium
 * Behavior: Copies the object's matrix, replaces its position by the
 *   transformed point D_00240498, and spawns four objects of class id
 *   0x2F40AFE5 with the keys of D_002404A8. Each one is placed at its joint
 *   from D_002404E8 and brought into the object's space, then thrown away from
 *   the center on the ground plane with a random elevation between 45 and 60
 *   degrees through func_1E48B8.
 * Evidence: rand scales between the two angles in radians, cosf gives the
 *   horizontal length and sinf the vertical part of the direction. The class
 *   record is searched by id in the table of D_0021BD50 before func_082E40
 *   creates the object. What the object is was not identified.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1D5788; one complete USA placement
 */

/* LEVEL_02.REL:0x1D5788 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct ClassRec {
    char pad_00[0x24];
    unsigned int id;
    char pad_28[0x1C];
} ClassRec;

typedef struct ClassTable {
    char pad_00[0x34];
    ClassRec *recs;
    unsigned int count;
} ClassTable;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Mat4 {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
} Mat4;

typedef struct Piece Piece;

typedef struct Obj {
    Mat4 matrix;
    char pad_40[0x18];
    Piece *piece;
} Obj;

extern ClassTable *D_0021BD50;
extern Mat4 D_0022CD40;
extern Vec3 D_00240498;
extern int D_002404A8[];
extern char D_002404D0[];
extern int D_002404E8[];

extern float sqrtf(float x);
extern float cosf(float x);
extern float sinf(float x);
extern int rand(void);
extern Obj *func_082E40(ClassRec *rec, int key, const Mat4 *matrix, int flags);
extern float func_083780(Obj *o, Obj *out, int joint);
extern void func_12B268(Obj *out, Obj *a, Obj *b);
extern void func_1E48B8(Obj *o, Piece *piece, void *params, Vec3 *dir, int spin);
extern void func_12C1D8(Vec3 *out, Obj *o, Vec3 *in);

static __inline__ ClassRec *FindClass(unsigned int id)
{
    unsigned int i;

    for (i = 0; i < D_0021BD50->count; i++) {
        if (D_0021BD50->recs[i].id == id)
            return &D_0021BD50->recs[i];
    }
    return 0;
}

static __inline__ Obj *Spawn(unsigned int id, int key, const Mat4 *matrix, int flags)
{
    ClassRec *rec = FindClass(id);

    if (rec == 0)
        return 0;
    return func_082E40(rec, key, matrix, flags);
}

static __inline__ void CopyMatrix(Mat4 *out, const Mat4 *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->pos.x = in->pos.x;
    out->pos.y = in->pos.y;
    out->pos.z = in->pos.z;
    out->pos.w = in->pos.w;
}

static __inline__ void SubXZ(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static __inline__ float Random(float low, float high)
{
    float range = high - low;

    return (float)rand() * 4.656612873077393e-10f * range + low;
}

static __inline__ void SetLengthXZ(Vec3 *v, float length)
{
    float len2 = v->x * v->x + v->z * v->z;

    if (len2 < 2.3841858e-07f)
        return;
    len2 = length / sqrtf(len2);
    v->x = len2 * v->x;
    v->z = len2 * v->z;
}

void func_1D5788(Obj *o)
{
    Mat4 center;
    Vec3 dir;
    Obj *obj;
    float angle;
    unsigned int i;

    CopyMatrix(&center, &o->matrix);
    func_12C1D8((Vec3 *)&center.pos, o, &D_00240498);
    center.pos.w = 1.0f;
    for (i = 0; i < 4; i++) {
        obj = Spawn(0x2F40AFE5, D_002404A8[i], &D_0022CD40, 0xFF);
        if (obj != 0) {
            func_083780(o, obj, D_002404E8[i]);
            func_12B268(obj, obj, o);
            SubXZ(&dir, (Vec3 *)&obj->matrix.pos, (Vec3 *)&center.pos);
            angle = Random(0.7853982f, 1.0471976f);
            SetLengthXZ(&dir, cosf(angle));
            dir.y = sinf(angle);
            func_1E48B8(obj, obj->piece, D_002404D0, &dir, -1);
        }
    }
}
