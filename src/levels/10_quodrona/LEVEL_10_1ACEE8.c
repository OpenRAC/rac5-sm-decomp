/* RAC5 role
 * Symbol: func_1ACEE8
 * Name: SpawnPiecesAtJoints
 * Kind: descriptive
 * Subsystem: Effects / Debris
 * Confidence: medium
 * Behavior: Creates one effect piece for each entry of a key list and places
 *   it at the matching joint of an object. Each piece is thrown away from the
 *   middle of the object at a random angle between 45 and 60 degrees upward, a
 *   small or a large effect is started at its position, and three words given
 *   by the caller are stored in its record.
 * Evidence: func_07CB88 creates an object of class 0x218B0EED, func_07D4E0
 *   reads the joint and func_1D3FC8 receives the direction. The caller
 *   LEVEL_06_186740 passes key and joint tables. The meaning of the three
 *   stored words is not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1ACEE8; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x1ACEE8 */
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

typedef struct Part {
    char pad_00[0x28];
    float height;
    char pad_2C[8];
} Part;

typedef struct Model {
    char pad_00[4];
    Part *parts;
} Model;

typedef struct Piece {
    char pad_00[0x24];
    int w24;
    char pad_28[4];
    int w2C;
    int w30;
    int w34;
} Piece;

typedef struct Obj {
    char pad_00[0x30];
    Vec3 pos;
    char pad_3C[4];
    Model *model;
    unsigned char part;
    char pad_45[0x13];
    Piece *piece;
} Obj;

extern ClassTable *D_0020F9F0;

extern float sqrtf(float x);
extern float cosf(float x);
extern float sinf(float x);
extern int rand(void);
extern Obj *func_07CB88(ClassRec *rec, int key, Obj *parent, int flags);
extern float func_07D4E0(Obj *o, Obj *out, int joint);
extern void func_123238(Obj *out, Obj *a, Obj *b);
extern void func_1D3FC8(Obj *o, Piece *piece, void *params, Vec3 *dir, int spin);
extern void func_0EF270(unsigned int index, Vec3 *pos);

static __inline__ ClassRec *FindClass(unsigned int id)
{
    unsigned int i;

    for (i = 0; i < D_0020F9F0->count; i++) {
        if (D_0020F9F0->recs[i].id == id)
            return &D_0020F9F0->recs[i];
    }
    return 0;
}

static __inline__ Obj *Spawn(unsigned int id, int key, Obj *parent, int flags)
{
    ClassRec *rec = FindClass(id);

    if (rec == 0)
        return 0;
    return func_07CB88(rec, key, parent, flags);
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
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

void func_1ACEE8(Obj *o, unsigned int count, int *keys, int *joints, int large, void *params, int w2C, int w30, int w34)
{
    Vec3 center;
    Vec3 dir;
    Obj *obj;
    Piece *piece;
    float angle;
    unsigned int i;

    Copy(&center, &o->pos);
    center.y += o->model->parts[o->part].height;
    for (i = 0; i < count; i++) {
        obj = Spawn(0x218B0EED, keys[i], 0, 0xFF);
        if (obj != 0) {
            func_07D4E0(o, obj, joints[i]);
            func_123238(obj, obj, o);
            SubXZ(&dir, &obj->pos, &center);
            angle = Random(0.7853982f, 1.0471976f);
            SetLengthXZ(&dir, cosf(angle));
            dir.y = sinf(angle);
            piece = obj->piece;
            piece->w24 = 0;
            func_1D3FC8(obj, piece, params, &dir, -1);
            if (large)
                func_0EF270(0x16, &obj->pos);
            else
                func_0EF270(0x17, &obj->pos);
            piece->w34 = w34;
            piece->w30 = w30;
            piece->w2C = w2C;
        }
    }
}
