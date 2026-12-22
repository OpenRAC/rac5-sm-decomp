/* RAC5 role
 * Symbol: func_055D80
 * Name: UpdatePoseTrack
 * Kind: descriptive
 * Subsystem: Animation / Pose tracks
 * Confidence: high
 * Behavior: Finds the last keyed frame at or before the current frame and
 *   the next keyed frame after it, wrapping around when func_015B68 reports a
 *   closed track, and sums the frame times between them. It evaluates both key
 *   poses with func_055CE0, using the previous pose where no key exists, and
 *   blends them by elapsed time over total time into the target pose. Finally
 *   it advances five damped springs, each with its own gain and damping from
 *   two tables, from their current values towards the target.
 * Evidence: func_055CE0 evaluates five floats from the key's coefficient
 *   list, and the result feeds the spring step that uses D_002178D0 and
 *   D_002422F8. What the five values drive is still unknown.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x055D80; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x055D80 */
typedef struct {
    char pad00[0xC];
    float *coef;
} Key;

typedef struct {
    char pad00[4];
    Key *keys;
    float *times;
    char pad0C[8];
    unsigned short count;
    unsigned char channels;
} Track;

typedef struct {
    char pad000[0xC88];
    int cur;
    float time;
    char padC90[0x80];
    float from[5];
    float to[5];
    float velocity[5];
    float value[5];
} Pose;

extern float D_002178D0[5];
extern float D_002422F8[5];
extern int func_015B68(Track *track, float limit);
extern void func_055CE0(float *dst, Pose *pose, float *coef, int count);

static __inline__ void Copy5(float *dst, float *src)
{
    int i;

    for (i = 0; i < 5; i++)
        dst[i] = src[i];
}

static __inline__ void StepSpring(float *value, float *velocity, float target, float gain, float damping)
{
    float error = *value - target;
    float v = (*velocity + error * gain) * damping;
    float next = v + error * damping;

    *value = next + target;
    *velocity = v - next * gain;
}

static __inline__ int IsKeyed(Key *keys, int index)
{
    keys += index;
    return keys->coef != 0;
}

void func_055D80(Pose *pose, Track *track)
{
    float from[5];
    float to[5];
    int wrap;
    int count;
    int cur;
    int stop;
    int next;
    int index;
    unsigned int i;
    int j;
    float before;
    float total;
    float blend;
    Key *keys;
    float *times;

    wrap = func_015B68(track, 0.0625f);
    count = track->count;
    keys = track->keys;
    times = track->times;
    cur = pose->cur;
    stop = wrap ? cur - count : -1;
    before = pose->time;
    while (cur != stop) {
        index = cur > -1 ? cur : cur + count;
        if (IsKeyed(keys, index))
            break;
        before += times[index];
        cur--;
    }
    total = times[pose->cur] - pose->time;
    next = pose->cur + 1;
    stop = wrap ? next + count - 1 : count;
    for (; next != stop; next++) {
        int slot = next < count ? next : next - count;

        total += times[slot];
        if (IsKeyed(keys, slot))
            break;
    }
    if (cur == -1 || keys[cur].coef == 0) {
        Copy5(from, pose->from);
    } else {
        func_055CE0(from, pose, keys[cur].coef, track->channels);
        Copy5(pose->from, from);
    }
    if (next == count || keys[next].coef == 0)
        Copy5(to, pose->from);
    else
        func_055CE0(to, pose, keys[next].coef, track->channels);
    if (before + total < 1.0f / 2048.0f) {
        Copy5(pose->to, to);
    } else {
        blend = before / (before + total);
        for (j = 0; j < 5; j++)
            pose->to[j] = (to[j] - from[j]) * blend + from[j];
    }
    for (i = 0; i < 5; i++)
        StepSpring(&pose->value[i], &pose->velocity[i], pose->to[i], D_002178D0[i], D_002422F8[i]);
}
