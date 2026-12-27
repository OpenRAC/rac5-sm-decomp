/* RAC5 role
 * Symbol: func_17BBB8
 * Name: EnemyRamTorsoOnContact
 * Kind: descriptive
 * Subsystem: Enemies / Ram torso
 * Confidence: medium
 * Behavior: Contact callback of a ram torso enemy. Unless the enemy is in
 *   mode 3, it reports the contact with its present strength when that is at
 *   least one sixth, then looks for a target that is at least 5 units away.
 *   With a new target it stores it, enters mode 1 and waits 75 frames; with
 *   only an old target it enters mode 1 for 100 frames; without any it enters
 *   mode 2.
 * Evidence: LEVEL_04:0x17C268 installs the function in a callback record
 *   next to the other handlers of the class EnemyRamTorso. func_1E47F0
 *   registers a hit and pushes the actor back, and func_1D5470 selects the
 *   nearest target between two distances and two cosines. The names of the
 *   modes are not known.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x17CEE8
 */

/* LEVEL_04.REL:0x17CEE8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Actor Actor;

typedef struct {
    float strength;
    char unknown_04[0x104];
    Actor *target;
} MotionState;

typedef struct {
    Actor *owner;
} OwnerLink;

typedef struct {
    Actor *actor;
} TargetEntry;

typedef struct {
    float x;
    float y;
    float z;
} Position;

struct Actor {
    char unknown_00[0x30];
    Position position;
    char unknown_3C[9];
    unsigned char mode;
    char unknown_46[0xE];
    OwnerLink *link;
    MotionState *motion;
    char unknown_5C[0x14];
    float recovery;
};

extern int func_1E47F0(Actor *actor, Actor *target, float strength, float damage);
extern TargetEntry *func_1D5470(Actor *owner, Actor *self, Position *position,
                                float *distance, Actor *excluded, float min_distance_squared,
                                float max_distance_squared, float min_dot, float max_dot);

void func_17BBB8(Actor *self, Actor *contact)
{
    MotionState *motion = self->motion;
    OwnerLink *link = self->link;
    TargetEntry *entry;
    Actor *target;
    float strength;

    if (self->mode != 3) {
        strength = motion->strength;
        if (strength >= (0.1666666716337204f * STEP))
            func_1E47F0(self, contact, strength, 2.0f);

        entry = func_1D5470(link->owner, self, &self->position, 0, 0,
                            25.0f, 1.0e30f, -1.0f, 0.8660253882408142f);
        target = entry != 0 ? entry->actor : 0;
        if (target != 0) {
            self->mode = 1;
            motion->target = target;
            self->recovery = 75.0f;
        } else if (motion->target != 0) {
            self->mode = 1;
            self->recovery = 100.0f;
        } else {
            self->mode = 2;
        }
    }
}
