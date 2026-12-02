/* USA LEVEL_17.REL:0x14FC58, target selection and transition. */
typedef struct Object Object;

typedef struct Player {
    char pad00[0xF4];
    int ready;
    char padF8[0x4A4];
    Object *owner;
} Player;

typedef struct State {
    Object *target;
    void *region;
    char pad08[0x5C];
    unsigned char special;
} State;

struct Object {
    char pad00[0x30];
    float pos[3];
    char pad3C[9];
    unsigned char mode;
    char pad46[0x12];
    union {
        State *state;
        Player **player;
    } link;
    char pad5C[8];
    unsigned int flags;
    char pad68[0x18];
};

extern Object *D_001B11BC, *D_001B11C0;
extern char *func_14DC30(Object *);
extern int func_16A7E0(char *);
extern void func_14FFC8(Object *, void *);
extern Player *func_111F10(float *, float *);
extern int func_037C08(Player *);
extern void func_150B48(Object *, unsigned char, unsigned char);
extern void func_116D70(char *);

static __inline__ float distance_xz(const Object *a, const Object *b)
{
    float dx = a->pos[0] - b->pos[0];
    float dz = a->pos[2] - b->pos[2];
    return dx * dx + dz * dz;
}

void func_14FC58(Object *object)
{
    State *state = object->link.state;
    Object *old = state->target;
    Object *entry, *best = 0;
    float limit = 1444.0f;
    float distance;
    Player *player;

    state->target = 0;
    if (state->region) {
        func_14FFC8(object, state->region);
    } else {
        for (entry = D_001B11BC; entry != D_001B11C0; ++entry) {
            if ((entry->flags & 1) && entry->mode - 2U < 2) {
                unsigned int count = func_16A7E0(func_14DC30(entry));
                distance = distance_xz(entry, object) / (float)(count * count);
                if (distance < limit) {
                    limit = distance;
                    best = entry;
                }
            }
        }
        if (best) {
            state->target = best;
            state->special = 0;
        }
        if (!state->target) {
            for (entry = D_001B11BC; entry != D_001B11C0; ++entry) {
                if (entry->mode == 1) {
                    distance = distance_xz(entry, object);
                    if (distance < limit) {
                        limit = distance;
                        best = entry;
                    }
                }
            }
        }
        if (best) {
            state->target = best;
            state->special = 0;
        }
        if (!state->target) {
            player = func_111F10(object->pos, &distance);
            if (player && distance < 36.0f) {
                state->special = 1;
                state->target = player->owner;
            }
            if (!state->target && old && (old->flags & 1) && state->special &&
                !func_037C08(*old->link.player) && (*old->link.player)->ready &&
                distance_xz(object, old) < 324.0f) {
                state->target = old;
            }
        }
    }
    if (state->target)
        func_150B48(object, object->mode, 2);
    else if (object->mode == 2)
        func_150B48(object, object->mode, old != 0);
    if (state->target && state->target != old &&
        (state->special || state->target->mode == 1)) {
        func_116D70((char *)*state->target->link.player);
    }
}

/* USA linked trial with pinned and gnu-ee-trial (-quiet -O2 -G0).
 * 856/880 bytes and 215 differing words. First difference at +0x0.
 * Recover the compare and unsigned count-to-float sequence in the first ranking loop.
 */
