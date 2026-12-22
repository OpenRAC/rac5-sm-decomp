/* RAC5 role
 * Symbol: func_160F48
 * Name: UpdateChaser
 * Kind: inferred
 * Subsystem: Actors / Chaser
 * Confidence: medium
 * Behavior: Frame step of an actor that follows a target. Computes the flat
 *   direction and distance to the target, drops the target at 20 units, and
 *   picks animation 3, 9 or 4 from the distance and the current animation.
 *   When the target is closer than 3 units and in front, changes to state code
 *   3. Otherwise moves with func_186CE8 with one of two configurations and
 *   sets the forward speed. When the mover ends in state 1, restores the
 *   matrix saved before the move and resets the state.
 * Evidence: func_06FDC0 returns the current animation, func_06FB50 tests it
 *   and func_06FCA8 starts another one with a blend of 0.15. func_186CE8 is
 *   the surface movement update. The 64 bytes at the start of the actor are
 *   saved before the move and written back on failure. The meaning of the
 *   state codes is not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x160F48; one complete USA placement
 */

/* LEVEL_16.REL:0x160F48 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float m[16];
} Mat;

typedef struct Obj Obj;

typedef struct {
    char pad_00[0x34];
    float speed;
    char pad_38[8];
    int state;
} Mover;

typedef struct {
    char pad_00[0xC];
    unsigned short flags;
} Node;

typedef struct {
    Mat place;
    Mover mover;
    Node node;
    char pad_92[0x12];
    Obj *target;
} Chaser;

struct Obj {
    char pad_00[0x30];
    Vec3 pos;
    char pad_3C[9];
    unsigned char state;
    char pad_46[2];
    float *velocity;
    char pad_4C[0xC];
    Chaser *chaser;
    char pad_5C[0x14];
    int timer;
};

extern float D_002E5360;
extern float D_002E5364;
extern char D_001D5A80[];
extern char D_001D5AC0[];

extern float sqrtf(float x);
extern int func_06FDC0(Obj *o);
extern void func_160758(Obj *o, int state, int code);
extern int func_06FB50(Obj *o, int flag);
extern void func_06FCA8(Obj *o, unsigned int animation, float blend, int a, int b, float start);
extern int func_186CE8(Mover *mover, Chaser *chaser, Vec3 *goal, void *config, int flag);
extern int func_163950(Vec3 *pos);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Sub(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Copy(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void CopyMat(Mat *d, Mat *s)
{
    d->m[8] = s->m[8];
    d->m[9] = s->m[9];
    d->m[10] = s->m[10];
    d->m[11] = s->m[11];
    d->m[0] = s->m[0];
    d->m[1] = s->m[1];
    d->m[2] = s->m[2];
    d->m[3] = s->m[3];
    d->m[4] = s->m[4];
    d->m[5] = s->m[5];
    d->m[6] = s->m[6];
    d->m[7] = s->m[7];
    d->m[12] = s->m[12];
    d->m[13] = s->m[13];
    d->m[14] = s->m[14];
    d->m[15] = s->m[15];
}

static inline void ScaleFlat(Vec3 *v, float k)
{
    v->x = k * v->x;
    v->z = k * v->z;
}

/* Gives the flat part of the vector the wanted length and returns the old one. */
static inline float SetFlatLength(Vec3 *v, float wanted)
{
    float k = v->x * v->x + v->z * v->z;
    float length;

    if (k < 2.3841858e-7f)
        return 0.0f;
    length = Sqrt(k);
    k = wanted / length;
    ScaleFlat(v, k);
    return length;
}

static inline void SetFlags(Node *node, int flags)
{
    node->flags |= flags;
}

static inline int CanMove(Mover *mover)
{
    return mover->state == 3 || mover->state == 4;
}

static inline int IsMoving(int state)
{
    return state == 3 || state == 4;
}

void func_160F48(Obj *o)
{
    Chaser *c = o->chaser;
    Vec3 *goal = &c->target->pos;
    Vec3 heading;
    Mat before;
    float distance;
    int animation;

    Sub(&heading, goal, (Vec3 *)&c->place.m[12]);
    heading.y = 0.0f;
    distance = SetFlatLength(&heading, 1.0f);
    animation = func_06FDC0(o);
    if (distance < 20.0f) {
        if (distance > 1e-05f) {
            float inverse = 1.0f / distance;

            heading.x *= inverse;
            heading.y *= inverse;
            heading.z *= inverse;
        } else {
            Copy(&heading, (Vec3 *)&c->place.m[8]);
        }
    } else {
        c->target = 0;
        func_160758(o, o->state, 0);
    }
    if (func_06FB50(o, animation != 4)) {
        if (animation == 4) {
            func_06FCA8(o, 3, 0.15f, 0, 1, 0.0f);
            return;
        }
        if (animation == 3 && distance < 8.0f)
            func_06FCA8(o, 9, 0.15f, 0, 1, 0.0f);
        else if (animation == 9 && distance > 8.0f)
            func_06FCA8(o, 3, 0.15f, 0, 1, 0.0f);
    }
    if (distance <= 3.0f && heading.x * c->place.m[8] + heading.z * c->place.m[10] >= 0.8f) {
        func_160758(o, o->state, 3);
        return;
    }
    CopyMat(&before, &c->place);
    SetFlags(&c->node, 8);
    if (animation == 3 || CanMove(&c->mover)) {
        func_186CE8(&c->mover, c, goal, D_001D5A80, 0);
        o->velocity[2] = c->mover.speed * D_002E5360;
    } else if (animation == 9) {
        func_186CE8(&c->mover, c, goal, D_001D5AC0, 0);
        o->velocity[2] = c->mover.speed * D_002E5364;
    }
    func_163950((Vec3 *)&c->place.m[12]);
    if (c->mover.state == 1) {
        CopyMat(&c->place, &before);
        func_160758(o, o->state, 0);
        o->timer = 0;
    } else if (CanMove(&c->mover) && !IsMoving(animation)) {
        func_06FCA8(o, 4, 0.15f, 0, 1, 0.0f);
    }
}
