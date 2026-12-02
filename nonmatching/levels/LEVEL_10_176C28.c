/* USA LEVEL_10.REL [0x176C28, 0x176ECC).
 * Isolated link with gnu-ee-trial-divpad (-quiet -O2 -G0), gnu-ee-trial and SN ld.
 * LEVEL_10: 672/676 linked bytes, 163 differing words,
 * first differing word +0x8.
 *
 * Retry: Recover the threshold and stop-weight temporary lifetimes and the playback record
 * layout.
 */

typedef struct {
    int clip;
    float velocity;
} Keyframe;

typedef struct {
    char pad00[4];
    Keyframe *keys;
    int count;
    int current;
    unsigned char advance;
    char pad11[3];
    float velocity;
    float acceleration;
    float startTime;
    float endTime;
} Playback;

typedef struct {
    float *transform;
    char pad04[0x74];
    unsigned int flags;
    float stopWeight;
    char pad80[0x4C];
    float offset[3];
} AnimatedObject;

typedef struct {
    unsigned int clip;
    char pad04[8];
    float startFraction;
    float endFraction;
} Clip;

extern Clip D_0022A470[];
extern float func_1731E8(void **object);
extern float func_1731B0(char *object);
extern float func_173168(AnimatedObject *object, unsigned int clip);
extern void func_1730A0(AnimatedObject *object, unsigned int clip, float blendIn, float blendOut);
extern void func_173898(int *object);

int func_176C28(Playback *sequence, AnimatedObject *obj)
{
    float tick = 0.033333335f;
    float time = func_1731E8((void **)obj) + tick;
    float start;
    float end;
    float duration;
    float invSpan;
    float speed;
    float step;
    float *axis;
    int index;
    Clip *clip;

    if (sequence->current + 1 < sequence->count &&
        sequence->endTime - 0.2f < time && (obj->flags & 0x8000u))
        sequence->advance = 1;

    if (sequence->advance && sequence->endTime < time) {
        index = ++sequence->current;
        clip = &D_0022A470[sequence->keys[index].clip];
        if (index == 0)
            func_1730A0(obj, clip->clip, 0.2f, 0.15f);
        else
            func_1730A0(obj, clip->clip, 0.0f, 0.15f);
        duration = func_173168(obj, clip->clip);
        start = duration * clip->startFraction;
        sequence->startTime = start;
        end = duration * clip->endFraction;
        sequence->endTime = end;
        speed = sequence->keys[index].velocity;
        invSpan = 1.0f / (end - start);
        sequence->advance = 0;
        speed = (speed + speed) * invSpan;
        sequence->velocity = speed * tick;
        sequence->acceleration = -speed * invSpan * tick * tick;
        func_173898((int *)obj);
    } else if (func_1731B0((char *)obj) < time) {
        return 0.0001f < obj->stopWeight;
    }

    if (sequence->startTime < time && time < sequence->endTime) {
        axis = obj->transform;
        speed = sequence->velocity;
        step = sequence->acceleration * 0.5f + speed;
        obj->offset[0] += axis[8] * step;
        obj->offset[1] += axis[9] * step;
        obj->offset[2] += axis[10] * step;
        sequence->velocity = speed + sequence->acceleration;
    }
    return -1;
}
