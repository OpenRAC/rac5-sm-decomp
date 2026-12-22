/* RAC5 role
 * Symbol: func_1C17B0
 * Name: TurnTowardTarget
 * Kind: descriptive
 * Subsystem: Enemies / Turning
 * Confidence: high
 * Behavior: Runs the turn state of an actor. When the animation has ended it
 *   chooses the next state with func_1C10C8 and enters it. While the animation
 *   time lies between 0.167 and 0.533 it measures the signed horizontal angle
 *   between the facing of the actor and the shared target and rotates the
 *   actor by that angle divided by the number of 30 Hz frames left before
 *   0.533, so that the turn ends on time. It returns nothing.
 * Evidence: func_01ACA0 returns the shared target position, func_084A18 the
 *   animation time and func_084A40 whether the animation has ended;
 *   func_135350 builds a rotation matrix from an angle and func_136C80
 *   multiplies the actor matrix by it. The facing is the vector at 0x20 and
 *   the playback speed is at 8 of the animation record.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1C17B0; one complete USA placement
 */

/* LEVEL_08.REL:0x1C17B0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float z;
} Vec2;

typedef struct {
    float m[12];
} Mat4x3;

typedef struct {
    char pad_00[8];
    float speed_08;
} Anim;

typedef struct {
    char pad_00[0x20];
    Vec3 dir_20;
    char pad_2C[4];
    Vec3 pos_30;
    char pad_3C[9];
    unsigned char state_45;
    char pad_46[2];
    Anim *anim_48;
} Obj;

extern float sqrtf(float x);
extern float acosf(float x);
extern float ceilf(float x);
extern char *func_01ACA0(void);
extern float func_084A18(void *o);
extern int func_084A40(char *o, int mode);
extern void func_135350(float *m, float angle);
extern void func_136C80(float *out, float *a, float *b);
extern int func_1C10C8(Obj *o);
extern void func_1C1258(Obj *o, int state, int next);

static __inline__ void OffsetToTarget(Vec2 *d, Vec3 *from)
{
    Vec3 *to = (Vec3 *)func_01ACA0();

    d->x = to->x - from->x;
    d->z = to->z - from->z;
}

static __inline__ float Normalize2(Vec2 *v)
{
    float sq = v->x * v->x + v->z * v->z;
    float one = 1.0f;
    float s;
    float r;

    if (sq < 2.3841858e-07f) {
        r = 0.0f;
    } else {
        s = sqrtf(sq);
        sq = one / s;
        v->x = sq * v->x;
        v->z = sq * v->z;
        r = s;
    }
    return r;
}

static __inline__ float *Clamp(float *v, float *lo, float *hi)
{
    if (*v < *lo) {
        return lo;
    }
    if (*hi < *v) {
        return hi;
    }
    return v;
}

static __inline__ float DotXZ(Vec3 *a, Vec2 *b)
{
    return b->x * a->x + b->z * a->z;
}

static __inline__ float CrossXZ(Vec3 *a, Vec2 *b)
{
    return a->z * b->x - a->x * b->z;
}

void func_1C17B0(Obj *o)
{
    float time;

    if (func_084A40((char *)o, 0)) {
        int next = func_1C10C8(o);

        func_1C1258(o, o->state_45, next);
        return;
    }
    time = func_084A18(o);
    if (time >= 0.16666667f && time + 0.00001f < 0.53333336f) {
        Vec3 *dir;
        Vec2 to;
        float dot;
        float lo;
        float hi;
        float angle;
        float left;
        float frames;
        Mat4x3 turn;

        OffsetToTarget(&to, &o->pos_30);
        Normalize2(&to);
        dir = &o->dir_20;
        dot = DotXZ(dir, &to);
        lo = -1.0f;
        hi = 1.0f;
        angle = acosf(*Clamp(&dot, &lo, &hi));
        if (CrossXZ(dir, &to) < 0.0f) {
            angle = -angle;
        }
        left = (0.53333336f - time) / o->anim_48->speed_08;
        frames = ceilf((float)(int)(left * 30.0f));
        if (frames < 1.0f) {
            return;
        }
        func_135350(turn.m, angle / frames);
        func_136C80((float *)o, (float *)o, turn.m);
    }
}
