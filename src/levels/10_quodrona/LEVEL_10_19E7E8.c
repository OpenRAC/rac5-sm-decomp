/* RAC5 role
 * Symbol: func_19E7E8
 * Name: CheckStateEndByDistance
 * Kind: inferred
 * Subsystem: Moby / State
 * Confidence: medium
 * Behavior: Checks whether the current state of a level object is over
 *   (distance to the hero, timers or animation) and requests the next state.
 * Evidence: Its case table has 13 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x19E7E8; one complete USA placement
 */

/* LEVEL_10.REL:0x19E7E8 */
struct Vec {
    float x;
    float y;
    float z;
};

struct Data {
    char pad00[0x60];
    float delay;
    int busy;
    char pad68[8];
    float distance;
    float speed;
};

struct Moby {
    char pad00[0x30];
    struct Vec position;
    char pad3C[9];
    unsigned char state;
    char pad46[0x12];
    struct Data *data;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
};

struct Hero {
    char pad00[0x30];
    struct Vec position;
};

extern struct Hero D_0023E540;
extern void func_19D5E8(struct Moby *moby, unsigned char state);
extern int func_07D0E8(struct Moby *moby, int flag);

static inline struct Hero *GetHero(void)
{
    return &D_0023E540;
}

static inline void Subtract(struct Vec *out, struct Vec *a, struct Vec *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline float LengthSquaredXZ(struct Vec *v)
{
    return v->x * v->x + v->z * v->z;
}

static inline float DistanceSquaredXZ(struct Vec *a, struct Vec *b)
{
    struct Vec d;

    Subtract(&d, a, b);
    return LengthSquaredXZ(&d);
}

void func_19E7E8(struct Moby *moby)
{
    struct Data *data = moby->data;

    switch (moby->state) {
    case 0:
        if ((moby->flags & 0x200000) != 0) {
            func_19D5E8(moby, 1);
        }
        break;
    case 1:
        if (DistanceSquaredXZ(&GetHero()->position, &moby->position) > 1225.0f) {
            func_19D5E8(moby, 3);
        } else if (data->delay <= 0.0f) {
            func_19D5E8(moby, 2);
        }
        break;
    case 2:
        if (func_07D0E8(moby, 0) != 0) {
            if (data->busy != 0) {
                func_19D5E8(moby, 2);
            } else {
                func_19D5E8(moby, 12);
            }
        }
        break;
    case 3:
        if (DistanceSquaredXZ(&GetHero()->position, &moby->position) < 625.0f) {
            func_19D5E8(moby, 1);
        }
        break;
    case 4:
    case 5:
        if (func_07D0E8(moby, 0) != 0) {
            func_19D5E8(moby, 1);
        }
        break;
    case 9:
        if (moby->timer <= 0.0f) {
            func_19D5E8(moby, 6);
        }
        break;
    case 6:
        if (data->delay <= 0.0f) {
            func_19D5E8(moby, 7);
        } else if (data->distance >= 600.0f) {
            func_19D5E8(moby, 11);
        }
        break;
    case 7:
    case 8:
        if (func_07D0E8(moby, 0) != 0) {
            func_19D5E8(moby, 6);
        }
        break;
    case 10:
        if (data->speed >= 7.0f) {
            func_19D5E8(moby, 6);
        }
        break;
    case 11:
        if (data->speed <= 0.0f) {
            func_19D5E8(moby, 5);
        }
        break;
    case 12:
        if (moby->timer <= 0.0f) {
            func_19D5E8(moby, 5);
        }
        break;
    }
}
