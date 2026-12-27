/* RAC5 role
 * Symbol: func_166CE0
 * Name: HappyPlaceUpdate
 * Kind: inferred
 * Subsystem: Level objects / Guarded place
 * Confidence: high
 * Behavior: In state 0 the object waits until the position returned by
 *   func_01ACB0 is inside its start volume, then goes to state 1. In state 1
 *   it counts down one delay for each of six slots. An empty slot takes the
 *   matching group member when that member is inside the volume and moves it
 *   to state 3. A filled slot is cleared when its member is in state 3 and too
 *   far from the position, which also moves it to state 6, or when it is in
 *   another state and outside the volume. New delays are 30 to 59 updates.
 *   While the position is inside the volume it calls a fixed sequence of
 *   functions, two of which take its own direction and position.
 * Evidence: The class table names this method CBHappyPlace::update.
 *   func_08B060 is the accepted test of a point in a volume, and func_01AC80
 *   and func_01ACB0 are the accepted sources that copy or return one shared
 *   position. func_1698B8 receives the state byte of the member and the new
 *   state.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x168040
 */

/* LEVEL_02.REL:0x168040 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Actor Actor;
typedef struct Volume Volume;

typedef struct {
    Actor *actor;
    char pad_04[0x18];
} Member;

typedef struct {
    char pad_00[0x54];
    Member *members;
} Group;

typedef struct {
    Volume *volume;
    float range2;
    Actor *slots[6];
    Group *group;
    Volume *start;
    int delays[6];
    unsigned char used[6];
} Place;

struct Actor {
    char pad_00[0x20];
    Vec4 direction;
    Vec4 position;
    char pad_40[5];
    unsigned char state;
    char pad_46[0xE];
    Place *place;
};

extern int rand(void);
extern Vec4 *func_01ACB0(void);
extern void func_01AC80(Vec4 *out);
extern int func_08B060(const Volume *volume, const Vec4 *point);
extern void func_1698B8(Actor *actor, int from, int to);
extern void func_0038B8(Vec4 *direction, int first, int second, float strength);
extern void func_0036E8(int first, float x, float y, int second);
extern void func_003718(int first, int second, float x, float y);
extern void func_040CF0(void *value);
extern void func_003170(float rate, Vec4 *position, int snap);
extern void func_0033D0(float a, float b);
extern void func_003BF0(void);
extern void func_003BA0(int value);

static __inline__ Actor *MemberAt(const Group *group, unsigned char index)
{
    const Member *member = group->members + index;

    return member->actor;
}

static __inline__ void Sub3(Vec3 *d, const Vec4 *a, const Vec4 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ float FlatLength2(const Vec3 *v)
{
    return v->x * v->x + v->z * v->z;
}

static __inline__ int Delay(void)
{
    return rand() % 25 + 25;
}

void func_166CE0(Actor *self)
{
    Place *place;
    Actor *actor;
    Vec3 delta;
    Vec4 target;
    unsigned int i;

    place = self->place;
    if (self->state == 0) {
        if (func_08B060(place->start, func_01ACB0())) {
            self->state = 1;
        }
    } else if (self->state == 1) {
        func_01AC80(&target);
        for (i = 0; i < 6; i++) {
            place->delays[i]--;
            actor = place->slots[i];
            if (actor != 0) {
                Sub3(&delta, &target, &actor->position);
                if (FlatLength2(&delta) > place->range2 && actor->state == 3) {
                    place->slots[i] = 0;
                    place->delays[i] = Delay();
                    place->used[i] = 0;
                    func_1698B8(actor, actor->state, 6);
                } else if (actor->state != 3 && !func_08B060(place->volume, &actor->position)) {
                    place->slots[i] = 0;
                    place->delays[i] = Delay();
                    place->used[i] = 0;
                }
            } else if (place->delays[i] == 0 && !place->used[i]) {
                actor = MemberAt(place->group, i);
                if (actor != 0 && func_08B060(place->volume, &actor->position)) {
                    func_1698B8(actor, actor->state, 3);
                    place->slots[i] = actor;
                    place->used[i] = 1;
                }
            }
            if (place->delays[i] == 0) {
                place->delays[i] = Delay();
            }
        }
        if (func_08B060(place->volume, func_01ACB0())) {
            func_0038B8(&self->direction, 10, 0, (0.1666666716337204f * STEP));
            func_0036E8(10, 10.0f, (0.1666666716337204f * STEP), 0);
            func_003718(10, 0, 6.0f, (0.1666666716337204f * STEP));
            func_040CF0(0);
            func_003170((1.0f / 25.0f), &self->position, 0);
            func_0033D0(0.0f, 0.0f);
            func_003BF0();
            func_003BA0(0);
        }
    }
}
