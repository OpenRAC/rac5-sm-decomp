/* RAC5 role
 * Symbol: func_176C90
 * Name: MoveInFrontOfTarget
 * Kind: descriptive
 * Subsystem: Actors / Enemy movement
 * Confidence: medium
 * Behavior: Computes a goal point in front of the target: its position plus
 *   twice its forward vector, at the object's own height. When the object is
 *   on the target's front side and the allowing byte is set, it tests its own
 *   forward direction with func_177260; on success it stores a new movement
 *   mode, resets the speed record and returns early. Otherwise, when the speed
 *   is above 1/30, it tests the normalized flat direction to the target the
 *   same way. It then asks the navigation helper for the next point toward the
 *   goal, updates the movement with that point and the test result, and
 *   finishes the frame.
 * Evidence: func_1D57E0, func_177720 and func_176BD0 are the closing calls
 *   of the accepted path update LEVEL_04:0x176F08, and func_177260 tests a
 *   direction against the collider. The meaning of the allowing byte at 0x164
 *   is not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x176C90; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x176C90 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x20];
    Vec3 dir_20;
    float w_2C;
    Vec3 pos_30;
} Target;

typedef struct {
    char pad_00[0xB4];
    float speed_B4;
    char pad_B8[0x154 - 0xB8];
    Target *target_154;
    char pad_158[0x164 - 0x158];
    unsigned char b_164;
} State;

typedef struct {
    char pad_00[0x14];
    void *w_14;
} Tune;

typedef struct {
    void *nav_00;
} Init;

typedef struct {
    char pad_00[0x20];
    Vec3 dir_20;
    float w_2C;
    Vec3 pos_30;
    char pad_3C[0x54 - 0x3C];
    Init *init_54;
    State *state_58;
} Obj;

extern char D_002442D0[];
extern char D_0023A278[];

extern float sqrtf(float x);
extern Tune *func_177868(Obj *o);
extern int func_177260(Obj *o, Vec3 *dir);
extern void func_1DD998(Obj *o, void *p);
extern void func_176918(Obj *o, unsigned char mode);
extern void func_031D58(float *sub, Obj *o, void *tune, float a, float b);
extern void func_033678(Obj *o);
extern int func_1D57E0(void *nav, Obj *o, Vec3 *out, Vec3 *goal);
extern void func_177720(float *sub, Obj *o, Vec3 *pos, void *tune, int flag);
extern void func_176BD0(Obj *o, void *a1);

static __inline__ void SetGoal(Vec3 *out, Target *t, float y)
{
    out->x = t->pos_30.x + t->dir_20.x * 2.0f;
    out->z = t->pos_30.z + t->dir_20.z * 2.0f;
    out->y = y;
}

static __inline__ void SetDirection(Vec3 *out, Vec3 *to, Vec3 *from)
{
    out->x = to->x - from->x;
    out->z = to->z - from->z;
    out->y = 0.0f;
}

static __inline__ float DotXZ(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->z * b->z;
}

static __inline__ void SetLengthXZ(Vec3 *v, float length)
{
    float len;

    len = v->x * v->x + v->z * v->z;
    if (!(len < 2.384185791015625e-07f)) {
        len = length / sqrtf(len);
        v->x = len * v->x;
        v->z = len * v->z;
    }
}

static __inline__ int CanMove(Obj *o, Vec3 *d, Target *t)
{
    return DotXZ(d, &t->dir_20) < 0.0f && func_177260(o, d) != 0;
}

void func_176C90(Obj *o, void *a1)
{
    Vec3 goal;
    Vec3 d;
    Vec3 out;
    Init *init;
    State *st;
    Tune *tune;
    int hit;

    hit = 0;
    init = o->init_54;
    st = o->state_58;
    tune = func_177868(o);
    SetGoal(&goal, st->target_154, o->pos_30.y);
    SetDirection(&d, &st->target_154->pos_30, &o->pos_30);
    if (DotXZ(&d, &st->target_154->dir_20) < 0.0f && st->b_164 != 0) {
        if (func_177260(o, &o->dir_20) != 0) {
            func_1DD998(o, D_002442D0);
            func_176918(o, 0);
            func_031D58(&st->speed_B4, o, tune->w_14, 0.0f, 0.0f);
            func_033678(o);
            return;
        }
        if (st->speed_B4 > 0.03333333507180214f) {
            SetLengthXZ(&d, 1.0f);
            hit = CanMove(o, &d, st->target_154);
        }
    }
    func_1D57E0(init->nav_00, o, &out, &goal);
    func_177720(&st->speed_B4, o, &out, D_0023A278, hit);
    func_176BD0(o, a1);
}
