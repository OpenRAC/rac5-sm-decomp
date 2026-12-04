typedef void (*MovieCompletion)(void *context);

/* Lvl06EndLevel update callback. Wait for four groups of member records
 * to clear, then arm the destination object. On a later update, queue the
 * transition if the trigger test succeeds.
 */

typedef struct {
    void *object;
    char unknown[0x18];
} Member;

typedef struct {
    unsigned int event;
} EventState;

typedef struct {
    char pad00[0x20];
    unsigned char active;
} EventData;

typedef struct {
    char pad00[0x54];
    EventState *state;
    EventData *data;
} EventObject;

typedef struct {
    char pad00[0x58];
    Member *members;
} Group;

typedef struct {
    Group *groups[4];
    void *trigger;
    EventObject *event;
} LevelEndState;

typedef struct {
    char pad00[0x46];
    unsigned char active;
    char pad47[0x0D];
    LevelEndState *state;
    char pad58[0x0C];
    unsigned int flags;
} LevelEnd;

extern unsigned int D_00222470;
extern int D_00209670;
extern void *func_018B60(void);
struct TriggerVolume;
extern int func_07D818(const struct TriggerVolume *volume, const float *point);
extern int func_026398(unsigned int index, unsigned int event, int mode);
/* The load request stores a callback address and its argument in word slots. */
extern void func_024E28(int a0, int a1, MovieCompletion completion, MovieCompletion secondary,
                        void *context, int a5, int a6);
extern void func_17E2E8(void *context);

void func_17E1E8(LevelEnd *object)
{
    LevelEndState *state = object->state;
    unsigned int i;

    if (!object->active) {
        EventObject *event;
        EventState *event_state;
        EventData *event_data;
        for (i = 0; i < 4; ++i) {
            Member *member = state->groups[i]->members;
            Member *end = member + 12;
            int occupied = 0;

            do {
                if (member->object != 0)
                    ++occupied;
                ++member;
            } while (member < end);
            if (occupied)
                return;
        }
        event = state->event;
        event_state = event->state;
        event_data = event->data;
        event_state->event = D_00222470;
        event_data->active = 1;
        object->active = 1;
    } else if (func_07D818((const struct TriggerVolume *)state->trigger, (const float *)(func_018B60()))) {
        func_026398(D_00209670, 0x6950A9FBu, 1);
        func_024E28(2, 1, func_17E2E8, 0, object, -1, 1);
        object->flags |= 0x10;
    }
}

/*
 * The pinned compiler and SN link reproduce the 256-byte USA body with zero
 * differing words. Integration needs the reviewed descriptor entry and the
 * separate deferred callback at 0x17E2E8 preserved at their retail addresses.
 */
