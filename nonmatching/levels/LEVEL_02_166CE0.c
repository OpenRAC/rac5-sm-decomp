/* USA LEVEL_02.REL:0x166CE0, 744-byte CBHappyPlace update.
 * Pinned GNU EE links 740 bytes, with 172 differing words from +0x0.
 * The three random calls use the retail rand import at shifted sites.
 * Revisit the timed-slot loop after recovering its vector temporary
 * and continue paths from neighbouring implementations.
 */
typedef struct Actor Actor;
typedef struct Region Region;

typedef struct {
    Actor *actor;
    char pad04[0x18];
} GroupSlot;

typedef struct {
    char pad00[0x54];
    GroupSlot *members;
} ActorGroup;

typedef struct {
    Region *region;
    float radius_squared;
    Actor *actors[6];
    ActorGroup *group;
    Region *initial_region;
    int timers[6];
    unsigned char occupied[6];
} SlotState;

struct Actor {
    char pad00[0x20];
    float facing[4];
    float position[4];
    char pad40[5];
    unsigned char state;
    char pad46[0xe];
    SlotState *slots;
};

extern int rand(void);
extern char *func_01ACB0(void);
extern void func_01AC80(float *position);
extern int func_08B060(Region *, const float *position);
extern void func_1698B8(Actor *, int old_state, int new_state);
extern void func_0038B8(float *direction, int first, int second, float amount);
extern void func_0036E8(int first, int second, float x, float y);
extern void func_003718(int first, int second, float x, float y);
extern void func_040CF0(void *value);
extern void func_003170(float rate, float *position, int snap);
extern void func_0033D0(float, float);
extern void func_003BF0(void);
extern void func_003BA0(int value);

void func_166CE0(Actor *self)
{
    SlotState *slots = self->slots;
    float position[4];
    unsigned int i;
    Actor *actor;
    int *timer;
    unsigned char *occupied;
    Actor **entry;
    float amount;

    if (self->state == 0) {
        if (func_08B060(slots->initial_region, (const float *)func_01ACB0()))
            self->state = 1;
        return;
    }
    if (self->state != 1)
        return;

    func_01AC80(position);
    timer = &slots->timers[0];
    occupied = &slots->occupied[0];
    entry = &slots->actors[0];
    for (i = 0; i < 6; i++, timer++, occupied++, entry++) {
        --*timer;
        actor = *entry;
        if (actor != 0) {
            float dx = position[0] - actor->position[0];
            float dz = position[2] - actor->position[2];

            if (slots->radius_squared < dx * dx + dz * dz &&
                actor->state == 3) {
                *entry = 0;
                *timer = rand() % 30 + 30;
                *occupied = 0;
                func_1698B8(actor, actor->state, 6);
            } else if (actor->state != 3 &&
                       !func_08B060(slots->region, actor->position)) {
                *entry = 0;
                *timer = rand() % 30 + 30;
                *occupied = 0;
            }
        } else {
            if (*timer != 0)
                continue;
            if (!*occupied) {
                actor = slots->group->members[(unsigned char)i].actor;
                if (actor != 0 && func_08B060(slots->region, actor->position)) {
                    func_1698B8(actor, actor->state, 3);
                    *entry = actor;
                    *occupied = 1;
                }
            }
        }
        if (*timer == 0)
            *timer = rand() % 30 + 30;
    }

    if (func_08B060(slots->region, (const float *)func_01ACB0())) {
        amount = 0.16666667f;
        func_0038B8(self->facing, 10, 0, amount);
        func_0036E8(10, 0, 10.0f, amount);
        func_003718(10, 0, 6.0f, amount);
        func_040CF0(0);
        func_003170(0.033333335f, self->position, 0);
        func_0033D0(0.0f, 0.0f);
        func_003BF0();
        func_003BA0(0);
    }
}
