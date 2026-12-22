/* RAC5 role
 * Symbol: func_15B140
 * Name: UpdateCrateTeleporter
 * Kind: descriptive
 * Subsystem: Moby / CrateTeleporter
 * Confidence: high
 * Behavior: Updates the crate teleporter: drops links to destroyed objects,
 *   then waits, sends or watches for the hero by state.
 * Evidence: It is the registered update callback of the class
 *   CrateTeleporter (config/levels/class_callbacks.tsv). Its case table has 5
 *   entries. The meaning of the single states is read from the called
 *   functions only.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x15B140; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x15B140 */
struct Vec {
    float x;
    float y;
    float z;
    float w;
};

struct Vars {
    int id;
    float interval;
    float range;
};

struct Data {
    char effect[0x60];
    struct Moby *crate;
    char pad64[8];
    struct Moby *other;
    unsigned char finished;
    char pad71[3];
    unsigned char next;
};

struct Moby {
    char pad00[0x30];
    struct Vec position;
    char pad40[5];
    unsigned char state;
    char pad46[0xE];
    struct Vars *vars;
    struct Data *data;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
};

extern struct Moby D_0023E540;
extern void func_15B3F0(struct Moby *moby, unsigned char state);
extern void func_075F50(struct Data *data);
extern void func_07CCA0(struct Moby *moby, int notify);
extern int func_15B370(struct Moby *moby, int id, int c, int d);

static inline unsigned char IsZero(float value)
{
    if (!(__builtin_fabsf(value) <= 0.00001f)) {
        return 0;
    }
    return 1;
}

static inline float DistanceSquared(struct Vec *a, struct Vec *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static inline struct Moby *GetHero(void)
{
    return &D_0023E540;
}

void func_15B140(struct Moby *moby)
{
    struct Data *data = moby->data;
    struct Vars *vars = moby->vars;
    float range;

    if (data->crate != 0 && (data->crate->flags & 6) != 0) {
        data->crate = 0;
    }
    if (data->other != 0 && (data->other->flags & 6) != 0) {
        data->other = 0;
    }
    switch (moby->state) {
    case 1:
        moby->timer -= 1.0f;
        if (moby->timer <= 0.0f) {
            func_15B3F0(moby, 2);
        }
        break;
    case 2:
        moby->timer -= 1.0f;
        if (moby->timer <= 0.0f) {
            func_075F50(data);
            func_15B3F0(moby, 3);
        }
        break;
    case 3:
        if (data->finished != 0) {
            func_07CCA0(moby, 1);
        } else if (data->crate == 0) {
            func_15B3F0(moby, data->next);
        }
        break;
    case 4:
        range = vars->range;
        if (IsZero(range) || !(DistanceSquared(&GetHero()->position, &moby->position) < range)) {
            moby->timer += 0.033333335f;
            if (vars->interval <= moby->timer) {
                func_15B370(moby, vars->id, 0, 0);
                moby->timer = 0.0f;
            }
        }
        break;
    case 0:
        break;
    }
}
