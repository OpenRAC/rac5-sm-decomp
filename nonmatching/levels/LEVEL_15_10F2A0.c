/* LEVEL_15:0x10F2A0. Advances the actor on its launch path and switches state on arrival. */
typedef struct { float x, y, z; } Vec3;
typedef struct { float e[9]; } Rotation;
typedef struct Actor Actor;
typedef struct {
    char pad_00[8];
    void (*enter)(Actor *);
    void (*leave)(Actor *);
    char pad_10[0xC];
} State;
typedef struct { State *states; int count; } StateSet;

struct MoveConfig {
    int state_set;
    char pad_04[0xCC];
};

struct Slot {
    int key;
    float weight;
    float speed;
    char payload[0x4C];
};

struct Q {
    struct Slot slot[3];
    unsigned int first, count;
};

struct Actor {
    char pad_00[4];
    int state;
    char pad_08[4];
    float travel, step, turn_point, decay, curve_factor;
    Vec3 displacement;
    unsigned char queued_turn;
    char pad_2D[3];
    float pose_base, pose_rate;
    char pad_38[4];
    float local[9];
    Vec3 position;
    float parent[12];
    float world[12];
    float attachment[12];
    struct Q queue;
    Vec3 origin;
    char pad_218[0x18];
    float scale;
    char pad_234[0xA0];
    struct MoveConfig *config;
    char pad_2D8[0xE0];
    float pose_time;
};

extern StateSet D_00170198[];
extern float D_001700A8[3];
extern float D_002EFE1C[];
extern char D_002ECBA8[];
extern void func_0FD140(void *actor, void *payload, float weight);
extern char *func_0FCE88(struct Q *queue, int key, float rate);
extern void func_0FD100(char *payload, char *config);
extern void func_10D440(Actor *actor, void *target);
extern void func_0EC3A0(float *out, float *parent, float *local);
extern void func_0ECE10(int flag, Rotation *basis, float x, float y, float z);
extern void func_0EC9F8(float *out, void *unused, const float *source, float x, float y, float z);

void func_10F2A0(Actor *actor)
{
    float travel = actor->travel + actor->step;
    struct MoveConfig *config = actor->config;
    float fraction;
    float pose;
    float scale;

    if (1.0f <= travel) {
        StateSet *sets = D_00170198;
        State *state;

        actor->position.x = actor->origin.x + actor->displacement.x;
        actor->position.y = actor->origin.y + actor->displacement.y;
        actor->position.z = actor->origin.z + actor->displacement.z;
        state = &sets[actor->config->state_set].states[actor->state];
        if (state->leave)
            state->leave(actor);
        actor->state = 3;
        state = &sets[actor->config->state_set].states[3];
        if (state->enter)
            state->enter(actor);
    } else {
        float slope = actor->curve_factor;
        float scaled = travel * slope;
        float remaining = slope - scaled;
        actor->travel = travel;
        if (actor->turn_point * slope <= remaining)
            fraction = scaled + scaled;
        else
            fraction = 1.0f - (1.0f - travel) * actor->decay * remaining;

        actor->position.x = actor->origin.x + actor->displacement.x * fraction;
        actor->position.y = actor->origin.y + actor->displacement.y * fraction;
        actor->position.z = actor->origin.z + actor->displacement.z * fraction;
        pose = travel * actor->pose_rate + actor->pose_base;
        if (0.0f <= pose) {
            if (!actor->queued_turn) {
                actor->queued_turn = 1;
                func_0FD100(func_0FCE88(&actor->queue, (int)func_0FD140, 0.095238097f),
                            (char *)config + 0x7C);
            }
            func_10D440(actor, D_002ECBA8);
            func_0EC3A0(actor->world, actor->parent, actor->local);
            func_0ECE10(0, (Rotation *)actor->world, actor->scale, actor->scale, actor->scale);
            scale = D_002EFE1C[11];
            func_0EC9F8(actor->attachment, 0, actor->world, D_001700A8[0], D_001700A8[1], D_001700A8[2]);
            func_0ECE10(0, (Rotation *)actor->attachment, scale, scale, scale);
            actor->pose_time = 1.0f - pose;
        }
    }
}

/* gnu-ee-trial-divpad, 2 linked USA placements. 628/664 bytes, 152 differing words, first difference +0x8.
 * Reopen when the following evidence is available.
 * Locate the dispatcher for state record +0x10 and use the transform working-set provenance to explain the displaced callee-saved registers.
 */
