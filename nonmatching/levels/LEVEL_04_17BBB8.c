/* USA LEVEL_04.REL:0x17BBB8 and LEVEL_08.REL:0x1872A8, 268 bytes each.
 * Pinned GCC and GNU EE assembler, -O2 -G0: the Metalis link is exact.
 * The default Dayni Moon link first differs at +0x58 and also at +0x98.
 * Those calls require the corresponding Dayni Moon targets.
 * Before promotion, reconcile both registrations with the two-actor
 * callback signature used by the navigation dispatcher.
 */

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

extern int func_1E47F0(float strength, float effect, Actor *self, Actor *contact);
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
        if (strength >= 0.1666666716337204f)
            func_1E47F0(strength, 2.0f, self, contact);

        entry = func_1D5470(link->owner, self, &self->position, 0, 0,
                            25.0f, 1.0e30f, -1.0f, 0.8660253882408142f);
        target = entry != 0 ? entry->actor : 0;
        if (target != 0) {
            self->mode = 1;
            motion->target = target;
            self->recovery = 90.0f;
        } else if (motion->target != 0) {
            self->mode = 1;
            self->recovery = 120.0f;
        } else {
            self->mode = 2;
        }
    }
}
