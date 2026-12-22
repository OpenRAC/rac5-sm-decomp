/* RAC5 role
 * Symbol: func_0374D8
 * Name: FlagCuesAndEmitBurst
 * Kind: descriptive
 * Subsystem: Player / Animation effects
 * Confidence: medium
 * Behavior: Compares the two cue frames of an animation, divided by 30, with
 *   the time window of the current step and stores one flag for each cue that
 *   falls inside it. It then emits a particle burst at the actor's horizontal
 *   position and stored ground height, at angles between 60 and 85 degrees
 *   from the up axis.
 * Evidence: func_05EB30 returns the current animation time and the window
 *   length is the playback rate divided by 30. func_0C8840 emits particles
 *   around a point between two angles, with the settings at D_0013B920. What
 *   the two flags at 0x570 and 0x571 trigger is unknown.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0374D8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0374D8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[8];
    float rate;
} Playback;

typedef struct {
    char pad_00[0x48];
    Playback *playback;
} Animated;

typedef struct {
    char pad_00[0xC];
    float first;
    float second;
} Cue;

typedef struct {
    char pad_000[0x30];
    float x;
    char pad_034[4];
    float z;
    char pad_03C[0x56C - 0x3C];
    float ground;
    unsigned char at_first;
    unsigned char at_second;
    char pad_572[0x59C - 0x572];
    Animated *animated;
} Actor;

extern int D_00104808;
extern char D_0013B920[];
extern float func_05EB30(Animated *o);
extern void func_0C8840(int emitter, const Vec3 *center, const void *settings, float angle_min, float angle_max);

static __inline__ int Within(float time, float from, float to)
{
    return from <= time && time < to;
}

void func_0374D8(Actor *actor, Cue *cue)
{
    Vec3 position;

    if (cue != 0) {
        float now = func_05EB30(actor->animated);
        float next = now + actor->animated->playback->rate * 0.033333335f;

        actor->at_first = Within(cue->first / 30.0f, now, next);
        actor->at_second = Within(cue->second / 30.0f, now, next);
    }
    position.x = actor->x;
    position.z = actor->z;
    position.y = actor->ground;
    func_0C8840(D_00104808, &position, D_0013B920, 1.0471976f, 1.4835298f);
}
