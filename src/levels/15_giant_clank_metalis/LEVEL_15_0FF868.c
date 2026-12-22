/* RAC5 role
 * Symbol: func_0FF868
 * Name: PlaceOnHeightStep
 * Kind: inferred
 * Subsystem: Giant Clank / Turret placement
 * Confidence: low
 * Behavior: Tests evenly spaced levels from the highest one down and picks
 *   the one that lies at most one unit below the object's height. When one is
 *   found it copies the object's two angles and rates, solves two goal angles,
 *   and moves the angles toward them with a damped spring, using a second set
 *   of constants when the object's first byte is set. It then builds the
 *   output from one bone matrix and an input matrix and returns 1; otherwise
 *   it returns 0.
 * Evidence: func_0FE910 writes the wrapped angle and the second goal,
 *   func_0E9728 copies a 4 by 4 matrix to four rows of three, and func_0EC3A0
 *   combines the result with the input. The eased angles are local and are not
 *   returned, and the kind of object is unknown.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0FF868, LEVEL_21.REL + 0x0FF868; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0FF868 */
typedef struct {
    float angle;
    float rate;
} Swing;

typedef struct {
    unsigned char mirrored;
    char pad01[3];
    float height;
    char pad08[0x18 - 0x08];
    Swing turn;
    char pad20[4];
    Swing tilt;
} Obj;

typedef struct {
    float pull;
    float damping;
} Spring;

typedef struct {
    char pad00[8];
    int bone;
    char pad0C[0x78 - 0x0C];
    int count;
    float step;
    char pad80[0x88 - 0x80];
    Spring turn;
    char pad90[0x9C - 0x90];
    Spring tilt;
    char padA4[0xB4 - 0xA4];
    Spring mirrored_turn;
    char padBC[0xC4 - 0xBC];
    Spring mirrored_tilt;
} Config;

typedef struct {
    float m[4][4];
} Mat4;

typedef struct {
    char pad00[0xB8];
    Mat4 *bones;
} Pose;

typedef struct {
    float angle;
    float rate;
    float goal;
} Track;

extern char D_002ECBA8[];

extern void func_0FE910(float *yaw_out, float *score_out, Obj *cur, Config *tgt, void *m, void *unused, void *a, void *b);
extern void func_0E9728(float (*out)[3], Mat4 *in);
extern void func_0EC3A0(void *out, float (*m)[3], void *in);

static __inline__ float WrapAngle(float a)
{
    if (a > 3.1415927f)
        a -= 6.2831855f;
    else if (a < -3.1415927f)
        a += 6.2831855f;
    return a;
}

static __inline__ void EaseAngle(Track *s, float pull, float damping)
{
    float *angle = &s->angle;
    float *rate = &s->rate;
    float target = s->goal;
    float d = WrapAngle(*angle - target);
    float r = (*rate + d * pull) * damping;
    float a = r + d * damping;

    *rate = r - a * pull;
    *angle = WrapAngle(a + target);
}

static __inline__ void Ease(Track *s, float pull, float damping)
{
    float *angle = &s->angle;
    float *rate = &s->rate;
    float target = s->goal;
    float d = *angle - target;
    float r = (*rate + d * pull) * damping;
    float a = r + d * damping;

    *rate = r - a * pull;
    *angle = a + target;
}

static __inline__ void Place(void *out, Pose *pose, int bone, void *to)
{
    float m[4][3];

    func_0E9728(m, &pose->bones[bone]);
    func_0EC3A0(out, m, to);
}

int func_0FF868(void *out, Obj *o, Config *cfg, void *frame, void *unused, void *from, void *to, Pose *pose)
{
    Track turn;
    Track tilt;
    int i;
    int count = cfg->count;
    float step = cfg->step;
    float level = step * (float)(count - 1);
    float height = o->height;
    float low = height - 1.0f;

    for (i = 0; i < count; i++) {
        if (low <= level && level < height) {
            turn.angle = o->turn.angle;
            turn.rate = o->turn.rate;
            tilt.angle = o->tilt.angle;
            tilt.rate = o->tilt.rate;
            func_0FE910(&turn.goal, &tilt.goal, o, cfg, frame, unused, from, D_002ECBA8);
            if (o->mirrored) {
                EaseAngle(&turn, cfg->mirrored_turn.pull, cfg->mirrored_turn.damping);
                Ease(&tilt, cfg->mirrored_tilt.pull, cfg->mirrored_tilt.damping);
            } else {
                EaseAngle(&turn, cfg->turn.pull, cfg->turn.damping);
                Ease(&tilt, cfg->tilt.pull, cfg->tilt.damping);
            }
            Place(out, pose, cfg->bone, to);
            return 1;
        }
        level -= step;
    }
    return 0;
}
