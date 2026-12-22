/* RAC5 role
 * Symbol: func_189BF0
 * Name: UpdateLvl3BoltCranker
 * Kind: descriptive
 * Subsystem: Objects / Bolt cranker
 * Confidence: high
 * Behavior: Update of the level 3 bolt cranker machine. While its crank is
 *   being turned, the ten parts follow an eased curve from height -3 to 7 and
 *   one of their flags is cleared. When the turn reaches 0.99 it calls
 *   func_027360, notifies every part and enters the locked mode 1. If the
 *   crank is released early, mode 2 lets the parts sink back along the same
 *   curve until the turn passes 1, then returns to mode 0.
 * Evidence: The class table names this callback Lvl3BoltCranker::update.
 *   func_03A028 supplies the 0..1 turn value and func_039FD8 the id compared
 *   with this machine; the meaning of the part flags 0x10 and 0x20 is not
 *   known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x189BF0; one complete USA placement
 */

/* LEVEL_03.REL:0x189BF0 */
typedef struct Part Part;

typedef struct {
    char pad00[0x28];
    void (*locked)(Part *part);
} Callbacks;

typedef struct {
    char pad00[0x10];
    Callbacks *callbacks;
} ClassInfo;

struct Part {
    char pad00[0x34];
    float height;
    char pad38[8];
    ClassInfo *cls;
    char pad44[0x64 - 0x44];
    int flags;
};

typedef struct {
    float turn;
    float step;
    int id;
    int unk0C;
    Part *parts[10];
} State;

typedef struct {
    char pad00[0x45];
    unsigned char mode;
    unsigned char cranking;
    char pad47[0x54 - 0x47];
    State *state;
} Cranker;

extern int func_039F88(void);
extern int func_039FD8(void);
extern float func_03A028(void);
extern void func_027360(int a, int b, int c);

static __inline__ float RisingHeight(float t)
{
    if (t <= 0.0001f)
        return -3.0f;
    if (t >= 0.999f)
        return 7.0f;
    t = (t * t * -2.0f * t + t * t * 3.0f) * 10.0f + -3.0f;
    return t;
}

static __inline__ float SinkingHeight(float t)
{
    if (t <= 0.0001f)
        return 7.0f;
    if (t >= 0.999f)
        return -3.0f;
    t = (t * t * -2.0f * t + t * t * 3.0f) * -10.0f + 7.0f;
    return t;
}

void func_189BF0(Cranker *o)
{
    State *state = o->state;

    if (o->mode == 0) {
        if (func_039F88() != 0 && func_039FD8() == state->id) {
            float turn = func_03A028();

            state->turn = turn;
            if (turn < 0.99f) {
                float height = state->parts[0]->height;
                float move = RisingHeight(turn) - height;
                unsigned int i;

                for (i = 0; i < 10; i++) {
                    Part *part = state->parts[i];

                    part->height += move;
                    part->flags &= ~0x20;
                }
            } else {
                unsigned int i;

                func_027360(0x2D, 1, 0xFF);
                o->mode = 1;
                for (i = 0; i < 10; i++) {
                    Part *part = state->parts[i];

                    part->flags &= ~0x10;
                    if (part->cls->callbacks->locked != 0)
                        part->cls->callbacks->locked(part);
                }
            }
            o->cranking = 1;
        } else if (o->cranking != 0) {
            unsigned int i;

            state->turn = 1.0f - state->turn;
            o->mode = 2;
            o->cranking = 0;
            for (i = 0; i < 10; i++) {
                Part *part = state->parts[i];

                part->flags = (part->flags & ~0x20) | 0x10;
            }
        }
    } else if (o->mode == 2) {
        float height = state->parts[0]->height;
        float move = SinkingHeight(state->turn) - height;
        unsigned int i;

        for (i = 0; i < 10; i++)
            state->parts[i]->height += move;
        state->turn += state->step;
        if (state->turn > 1.0f)
            o->mode = 0;
    }
}
