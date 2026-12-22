/* RAC5 role
 * Symbol: func_1C7EC0
 * Name: SetObjectState
 * Kind: inferred
 * Subsystem: Moby / State
 * Confidence: medium
 * Behavior: Changes the state of a level object and does the entry action of
 *   the new state (animation, timer, flags or direction).
 * Evidence: Its case table has 8 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1C7EC0; one complete USA placement
 */

/* LEVEL_10.REL:0x1C7EC0 */
struct Vec2 {
    float x;
    float y;
};

struct Data {
    char pad00[0xB0];
    float speed;
    float turn;
    struct Vec2 direction;
    float delay;
    int counter;
    int target;
    int previous;
};

struct Counter {
    char pad00[0x42];
    unsigned short count;
};

struct Moby {
    char pad00[0x40];
    struct Counter *counter;
    char pad44[1];
    unsigned char state;
    unsigned char phase;
    char pad47[0x11];
    struct Data *data;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
};

extern int rand(void);
extern float func_07D258(struct Moby *moby, unsigned int animation);
extern void func_07D358(struct Moby *moby, unsigned int animation, float blend, int c, int d, float start);
extern int func_07D470(struct Moby *moby);

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return (float)rand() * 4.656612873077393e-10f * range + low;
}

static inline float RandomUpTo(float high)
{
    return (float)rand() * 4.656612873077393e-10f * high;
}

static inline void Negate(struct Vec2 *v)
{
    v->x = -v->x;
    v->y = -v->y;
}

static inline void Remove(struct Moby *moby)
{
    if ((moby->flags & 6) == 0) {
        if (moby->counter != 0) {
            moby->counter->count++;
        }
    }
    moby->flags |= 6;
}

void func_1C7EC0(struct Moby *moby, unsigned int state)
{
    struct Data *data = moby->data;

    switch (state) {
    case 0:
        moby->timer = RandomUpTo(60.0f);
        func_07D258(moby, 0);
        state = 1;
        break;
    case 1:
        func_07D358(moby, 0, 0.15f, 0, 1, 0.0f);
        if (moby->state == 2) {
            moby->timer = RandomRange(0.15f, 60.0f);
        } else {
            moby->timer = 60.0f;
        }
        break;
    case 2:
        func_07D358(moby, 1, 0.15f, 0, 1, 0.0f);
        break;
    case 3:
        func_07D358(moby, 2, 0.15f, 0, 1, 0.0f);
        moby->timer = 60.0f;
        break;
    case 4:
        state = 5;
        moby->timer = data->delay;
        moby->flags |= 0x400;
        Remove(moby);
    case 5:
        if (func_07D470(moby) != 0) {
            func_07D358(moby, 0, 0.15f, 0, 1, 0.0f);
        }
        data->target = 0;
        data->counter = 0;
        break;
    case 6:
        state = 7;
        Negate(&data->direction);
    case 7:
        data->speed = 0.0f;
        data->turn = 0.0f;
        break;
    }
    moby->phase = 0;
    data->previous = moby->state;
    moby->state = state;
}
