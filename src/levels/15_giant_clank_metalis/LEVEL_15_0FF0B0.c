/* RAC5 role
 * Symbol: func_0FF0B0
 * Name: UpdateTurretMount
 * Kind: inferred
 * Subsystem: Giant Clank / Turrets
 * Confidence: medium
 * Behavior: Runs one frame of a gun mount. A mirrored mount first counts
 *   down a delay and, when it is over, picks a new random delay, a random turn
 *   offset with a random sign and a random tilt offset. The mount then gets
 *   its goal turn and tilt, moves both angles toward the goals with a damped
 *   spring, using a second set of constants when it is mirrored, and fires
 *   from every muzzle whose level lies in the last unit of the phase. The
 *   phase is lowered by one and wraps by the period.
 * Evidence: func_0FE910 writes the two goal angles that the springs read,
 *   func_0E9728 and func_0EC3A0 build the matrix of the configured bone, and
 *   func_0FEB88 receives that matrix with the muzzle index and the target
 *   position D_002ECBA8. The kind of enemy that owns the mount and the
 *   original field names are unknown.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0FF0B0, LEVEL_21.REL + 0x0FF0B0; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0FF0B0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float angle;
    float rate;
    float goal;
} Track;

typedef struct {
    unsigned char mirrored;
    char pad01[3];
    float phase;
    float period;
    float delay;
    float turn_offset;
    float tilt_offset;
    Track turn;
    Track tilt;
} Mount;

typedef struct {
    float pull;
    float damping;
} Spring;

typedef struct {
    float low;
    float high;
} Range;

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
    Range delay;
    Range turn_offset;
    Spring mirrored_turn;
    Range tilt_offset;
    Spring mirrored_tilt;
} Gun;

typedef struct {
    float m[4][4];
} Mat4;

typedef struct {
    char pad00[0xB8];
    Mat4 *bones;
} Pose;

typedef struct Actor Actor;

extern Vec3 D_002ECBA8;

extern int rand(void);
extern void func_0FE910(float *turn_goal, float *tilt_goal, Mount *mount, Gun *gun, Actor *actor, int *kind, void *from, Vec3 *target);
extern void func_0E9728(float (*out)[3], Mat4 *in);
extern void func_0EC3A0(float (*out)[3], float (*a)[3], void *b);
extern void func_0FEB88(Mount *mount, Gun *gun, Actor *actor, int *kind, float (*matrix)[3], int muzzle, Vec3 *target);

static __inline__ float RandomUpTo(float limit)
{
    return limit * ((float)rand() * 4.656612873077393e-10f);
}

static __inline__ int RandomInt(int count)
{
    return rand() % count;
}

static __inline__ float RandomBetween(float low, float high)
{
    return low + RandomUpTo(high - low);
}

static __inline__ float RandomSigned(float low, float high)
{
    return (low + RandomUpTo(high - low)) * ((float)RandomInt(2) * 2.0f + -1.0f);
}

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

static __inline__ void Place(float (*out)[3], Pose *pose, int bone, void *to)
{
    float m[4][3];

    func_0E9728(m, &pose->bones[bone]);
    func_0EC3A0(out, m, to);
}

void func_0FF0B0(Mount *mount, Gun *gun, Actor *actor, int *kind, void *from, void *to, Pose *pose)
{
    int i;
    int count;
    float step;
    float level;
    float height;
    float low;

    if (mount->mirrored) {
        mount->delay -= 1.0f;
        if (mount->delay < 0.0f) {
            mount->delay = RandomBetween(gun->delay.low, gun->delay.high);
            mount->turn_offset = RandomSigned(gun->turn_offset.low, gun->turn_offset.high);
            mount->tilt_offset = RandomBetween(gun->tilt_offset.low, gun->tilt_offset.high);
        }
        func_0FE910(&mount->turn.goal, &mount->tilt.goal, mount, gun, actor, kind, from, &D_002ECBA8);
        EaseAngle(&mount->turn, gun->mirrored_turn.pull, gun->mirrored_turn.damping);
        Ease(&mount->tilt, gun->mirrored_tilt.pull, gun->mirrored_tilt.damping);
    } else {
        func_0FE910(&mount->turn.goal, &mount->tilt.goal, mount, gun, actor, kind, from, &D_002ECBA8);
        EaseAngle(&mount->turn, gun->turn.pull, gun->turn.damping);
        Ease(&mount->tilt, gun->tilt.pull, gun->tilt.damping);
    }
    height = mount->phase;
    low = height - 1.0f;
    count = gun->count;
    step = gun->step;
    level = step * (float)(count - 1);
    for (i = 0; i < count; i++) {
        if (low <= level && level < height) {
            float matrix[4][3];

            Place(matrix, pose, gun->bone, to);
            func_0FEB88(mount, gun, actor, kind, matrix, i, &D_002ECBA8);
        }
        level -= step;
    }
    mount->phase = low;
    if (low <= 0.0f)
        mount->phase = low + mount->period;
}
