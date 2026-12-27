/* RAC5 role
 * Symbol: func_19ABB0
 * Name: UpdateTurretTrigger
 * Kind: descriptive
 * Subsystem: Moby classes / SentryTurret01Trigger
 * Confidence: high
 * Behavior: Per-frame update of a trigger that wakes up to three turrets. In
 *   state 0 it moves along a closed path of points with linear interpolation,
 *   rebuilds the scaled matrix of its trigger volume and the inverse matrix,
 *   and tests the player's position. In state 1 it stands still, tests the
 *   player and may blink; in state 3 it blinks and returns to its first state
 *   after six blinks. When the player is inside the volume, every linked
 *   turret is activated and the trigger enters state 3.
 * Evidence: The function is the update slot of the SentryTurret01Trigger
 *   class. func_018B30 copies the player position, func_07D818 tests a point
 *   against a trigger volume, func_199BF8 activates a turret, func_19AF20 sets
 *   the state of the trigger and func_19B0E8 advances its blink. The purpose
 *   of the linked objects is inferred from the class name.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x19C0B0
 */

/* LEVEL_06.REL:0x19C0B0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[4];
    Vec4 *points;
    char pad08[0xC];
    u16 count;
} Path;

typedef struct TriggerVolume {
    char pad00[4];
    Vec4 world[4];
    Vec4 inverse[4];
} TriggerVolume;

typedef struct {
    Path *path;
    TriggerVolume *volume;
    float step;
    float fadeStart;
    float fadeEnd;
    char *turrets[3];
    float scale[3];
    u8 next;
    u8 previous;
    u8 start;
    u8 blinking;
    char pad30[0xC];
    u8 firstState;
    u8 blinkCount;
} TriggerData;

typedef struct {
    Vec4 rows[3];
    Vec4 position;
    char pad40[5];
    u8 state;
    u8 blinkState;
    char pad47[0xD];
    TriggerData *data;
    char pad58[0x18];
    float progress;
} Trigger;

extern int func_11A8C0(float *dst, float *m);
extern void func_018B30(Vec4 *position);
extern int func_07D818(const TriggerVolume *volume, const float *point);
extern void func_199BF8(char *turret);
extern void func_19AF20(Trigger *trigger, int state);
extern void func_19B0E8(Trigger *trigger, float start, float rate, float end);

static __inline__ void Lerp(Vec4 *out, Vec4 *a, Vec4 *b, float t)
{
    out->x = (b->x - a->x) * t + a->x;
    out->y = (b->y - a->y) * t + a->y;
    out->z = (b->z - a->z) * t + a->z;
}

static __inline__ void ScaleRow(Vec4 *dst, Vec4 *src, float s)
{
    dst->x = s * src->x;
    dst->y = s * src->y;
    dst->z = s * src->z;
}

static __inline__ void CopyRow(Vec4 *dst, Vec4 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->w = src->w;
}

static __inline__ void BuildScaledMatrix(Vec4 *dst, Vec4 *rows, Vec4 *pos, float *scale)
{
    ScaleRow(&dst[0], &rows[0], scale[0]);
    ScaleRow(&dst[1], &rows[1], scale[1]);
    ScaleRow(&dst[2], &rows[2], scale[2]);
    CopyRow(&dst[3], pos);
}

static __inline__ void CheckPlayer(Trigger *trigger, TriggerData *data)
{
    Vec4 player;
    unsigned int i;

    func_018B30(&player);
    if (func_07D818(data->volume, &player.x)) {
        for (i = 0; i < 3; i++) {
            if (data->turrets[i])
                func_199BF8(data->turrets[i]);
        }
        func_19AF20(trigger, 3);
    }
}

void func_19ABB0(Trigger *trigger)
{
    TriggerData *data = trigger->data;

    switch (trigger->state) {
    case 0: {
        Path *path = data->path;
        Vec4 *next;
        Vec4 *previous;
        TriggerVolume *volume;

        trigger->progress += data->step;
        if (trigger->progress > 1.0f) {
            data->next++;
            if (data->next == path->count)
                data->next = 0;
            data->previous++;
            if (data->previous == path->count)
                data->previous = 0;
            trigger->progress = 0.0f;
        }
        previous = &path->points[data->previous];
        next = &path->points[data->next];
        Lerp(&trigger->position, previous, next, trigger->progress);
        volume = data->volume;
        BuildScaledMatrix(volume->world, trigger->rows, &trigger->position, data->scale);
        func_11A8C0(&volume->inverse[0].x, &volume->world[0].x);
        CheckPlayer(trigger, data);
        break;
    }
    case 1:
        if (!data->blinking) {
            CheckPlayer(trigger, data);
        } else {
            if (!trigger->blinkState)
                CheckPlayer(trigger, data);
            func_19B0E8(trigger, data->fadeStart, (2.0f / 25.0f), data->fadeEnd);
        }
        break;
    case 3:
        func_19B0E8(trigger, 0.1f, (0.2777778f * STEP), 0.1f);
        if (data->blinkCount >= 6)
            trigger->state = data->firstState;
        break;
    }
}
