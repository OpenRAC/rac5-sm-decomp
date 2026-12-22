/* RAC5 role
 * Symbol: func_04BB70
 * Name: Hero_BlendMoveAnimation
 * Kind: descriptive
 * Subsystem: Hero / Animation
 * Confidence: medium
 * Behavior: Paces a movement animation from the actor speed. The speed is
 *   the horizontal length of the velocity when a linked object has flag
 *   0x1000, otherwise a stored value, and it is limited by the caller. It
 *   returns 1 at once in state 0x42 and 0 below the minimum speed. With a
 *   given index, or for the first of ranges 1 and 2 that reaches the speed, it
 *   starts the animation of the range when another one plays, at the matching
 *   time from func_04BA38, and otherwise sets the playing rate from the
 *   position of the speed inside the range.
 * Evidence: func_04F430 starts an animation with a blend time, func_04BA38
 *   converts the time of one animation of a pair to the other, and func_08BEB0
 *   reports that the playback is busy. The caller passes tables of ranges with
 *   their speed limits.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x04BB70; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x04BB70 */
typedef struct {
    float low;
    float high;
    int id;
    float startFrame;
    float endFrame;
    char pad14[4];
    int side;
} Range;

typedef struct {
    char pad00[8];
    float rate;
} Playback;

typedef struct {
    char pad00[0x48];
    Playback *playback;
} Animation;

typedef struct {
    char pad00[0x3C];
    int flags;
} Definition;

typedef struct {
    char pad00[0x10];
    Definition *definition;
} Class;

typedef struct {
    char pad00[0x40];
    Class *type;
} Vehicle;

typedef struct {
    char pad000[0x100];
    short state;
    char pad102[0xB2];
    float velocityX;
    float velocityY;
    float velocityZ;
    char pad1C0[0xB0];
    float speed;
    char pad274[0xC0];
    Vehicle *vehicle;
    char pad338[0x34];
    int animationId;
    char pad370[0x22C];
    Animation *animation;
} Actor;

extern float sqrtf(float x);
extern int func_08BEB0(Playback *playback);
extern int func_04F430(Actor *actor, int id, float blend, int first, int second, float time);
extern float func_04BA38(int first, int second, int left, int right, Animation *animation, Range *ranges);

static __inline__ float GetSpeed(Actor *actor)
{
    if (actor->vehicle != 0 && (actor->vehicle->type->definition->flags & 0x1000) != 0)
        return sqrtf(actor->velocityX * actor->velocityX + actor->velocityZ * actor->velocityZ);
    return actor->speed;
}

static __inline__ void Play(Actor *actor, int id, float time)
{
    actor->animationId = id;
    func_04F430(actor, id, 0.1f, 0, 1, time);
}

static __inline__ int IsBusy(Actor *actor)
{
    return func_08BEB0(actor->animation->playback);
}

int func_04BB70(Actor *actor, Range *ranges, int index, float limit, float minimum)
{
    float speed = GetSpeed(actor);
    Range *range;
    unsigned int i;

    if (actor->state == 0x42)
        return 1;
    if (speed < minimum)
        return 0;
    if (speed > limit)
        speed = limit;
    if (index >= 0) {
        range = &ranges[index];
        if (actor->animationId != range->id) {
            Play(actor, range->id, 0.0f);
        } else if (!IsBusy(actor)) {
            if (speed > range->low) {
                float part = (speed - range->low) / (range->high - range->low);

                actor->animation->playback->rate = (range->high / range->low - 1.0f) * part + 1.0f;
            } else {
                float offset = speed - range[-1].low;
                float part = offset / (range->low - range[-1].low);

                actor->animation->playback->rate = part;
            }
        }
        return 1;
    }
    for (i = 1; i < 3; i++) {
        range = &ranges[i];
        if (speed <= range->high) {
            if (speed > range->low) {
                if (actor->animationId != range->id) {
                    float time = func_04BA38(actor->animationId, range->id, i, range->side, actor->animation, ranges);

                    Play(actor, range->id, time);
                } else if (!IsBusy(actor)) {
                    float part = (speed - range->low) / (range->high - range->low);

                    actor->animation->playback->rate = (range->high / range->low - 1.0f) * part + 1.0f;
                }
                return 1;
            } else {
                float offset = speed - range[-1].low;
                float part = offset / (range->low - range[-1].low);

                if (actor->animationId != range->id) {
                    float time = func_04BA38(actor->animationId, range->id, i, range->side, actor->animation, ranges);

                    Play(actor, range->id, time);
                } else if (!IsBusy(actor)) {
                    actor->animation->playback->rate = part;
                }
                return 1;
            }
        }
    }
    return 0;
}
