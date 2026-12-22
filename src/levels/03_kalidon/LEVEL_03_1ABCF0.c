/* RAC5 role
 * Symbol: func_1ABCF0
 * Name: StartMoveTowardPoint
 * Kind: inferred
 * Subsystem: Level objects / Movement
 * Confidence: medium
 * Behavior: Clears two state bits, stores a mode and a time value in the
 *   object's data, and sets the target from a ground point and the stored
 *   height. Computes the unit direction from the point to the object, stores
 *   the spot one unit from the point toward the object, and turns the object's
 *   three axes so that the third one lies along that direction. Then starts
 *   the shared effect D_003B2164 on the object when it exists.
 * Evidence: The axes are rebuilt with cross products from the vector
 *   D_00230D88 and a normalisation. func_0807B0 receives the object and the
 *   effect record with its four floats. The meaning of the mode and time
 *   arguments is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1ABCF0; one complete USA placement
 */

/* LEVEL_03.REL:0x1ABCF0 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec2 {
    float x, z;
} Vec2;

typedef struct Aux {
    Vec3 target;
    int w0C;
    char pad_10[4];
    float height;
    char pad_18[0xC];
    int w24;
    Vec2 stop;
} Aux;

typedef struct Obj {
    Vec3 right;
    int w0C;
    Vec3 up;
    int w1C;
    Vec3 fwd;
    int w2C;
    Vec3 pos;
    char pad_3C[0x1C];
    Aux *aux;
    char pad_5C[8];
    unsigned int pad_bits : 4;
    unsigned int b4 : 1;
    unsigned int b5 : 1;
} Obj;

typedef struct Fx {
    char pad_00[0x14];
    float v14;
    float v18;
    float v1C;
    float v20;
} Fx;

extern Vec3 D_00230D88;
extern Fx *D_003B2164[1];

extern float sqrtf(float x);
extern void func_0807B0(void *obj, void *rec, int e, int f, int g, int h, int i, int j, float a, float b, float c, float d);

static __inline__ void Normalize2(Vec2 *v)
{
    float one = 1.0f;
    float len = v->x * v->x + v->z * v->z;

    if (len < 2.3841858e-07f) {
        return;
    }
    len = one / sqrtf(len);
    v->x = len * v->x;
    v->z = len * v->z;
}

static __inline__ void Normalize3(Vec3 *v)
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

static __inline__ void PutXZ(Vec3 *v, Vec2 *s)
{
    v->x = s->x;
    v->z = s->z;
}

static __inline__ void Add2(Vec2 *o, Vec2 *a, Vec2 *b)
{
    o->x = a->x + b->x;
    o->z = a->z + b->z;
}

static __inline__ void Spawn(void *a, Fx *rec)
{
    if (rec != 0)
        func_0807B0(a, rec, 0, 0, 0, 0, 0, 1, rec->v14, rec->v18, rec->v1C, rec->v20);
}

void func_1ABCF0(Obj *o, int kind, Vec2 *p, int time)
{
    Aux *a = o->aux;
    Vec2 d;

    o->b4 = 0;
    o->b5 = 0;
    a->w0C = kind;
    PutXZ(&a->target, p);
    a->target.y = a->height;
    PutXZ(&a->target, p);
    a->w24 = time;
    d.x = o->pos.x - p->x;
    d.z = o->pos.z - p->z;
    Normalize2(&d);
    Add2(&a->stop, &d, p);
    PutXZ(&o->fwd, &d);
    o->fwd.y = 0.0f;
    Cross(&o->right, &D_00230D88, &o->fwd);
    o->w0C = 0;
    Normalize3(&o->right);
    Cross(&o->up, &o->fwd, &o->right);
    o->w1C = 0;
    Spawn(o, D_003B2164[0]);
}
