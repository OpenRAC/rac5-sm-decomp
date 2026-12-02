/* Update the gadget's pending action and position from the actor transform.
 *
 * The pinned USA Pokitaru link emits 708 bytes for the 704-byte body. The
 * first difference is +0x08. Reopen by tracing the position temporary's
 * lifetime across the lookups and reviewing the placement-local data and calls.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[16];
} Mat4;

typedef struct {
    char pad00[0xF8];
    int index;
    char padFC[0x9E8 - 0xFC];
    unsigned char blocked;
} Player;

typedef struct {
    char pad00[0x40];
    unsigned int progress;
} GadgetRecord;

typedef struct {
    char pad00[0x38];
    unsigned int limit;
} GadgetStats;

typedef struct {
    Player *player;
    char pad04[4];
    char *action;
    char *target;
    char pad10[4];
    float effectTime;
    float actionTime;
    char pad1C[0x48 - 0x1C];
    char actionState[0x334 - 0x48];
    unsigned char pendingEffect;
} ActorState;

typedef struct {
    Mat4 transform;
    char pad40[5];
    unsigned char state;
    char pad46[0x58 - 0x46];
    ActorState *privateState;
} Actor;

extern Vec3 D_00208DF0;
extern Vec3 D_00227A60;

extern GadgetRecord *func_024628(int slot, int playerIndex);
extern GadgetStats *func_024670(unsigned int slot, int playerIndex);
extern void func_125E78(Vec3 *out, Mat4 *transform, Vec3 *point);
extern int func_1B5420(char *action);
extern int func_1B5408(char *action);
extern void func_1B4170(Actor *actor, Vec3 *position, Vec3 *direction);
extern void func_1D7B30(char *actionState, Vec3 *position, int mode);
extern void func_0807B0(char *target, Vec3 *position, int a2, int a3);
extern char *func_03B410(char *player);
extern void func_0EF930(unsigned int index, float *position);
extern void func_1B54C8(char *action, Vec3 *position, Vec3 *direction);
extern float sqrtf(float x);

void func_1B3EB0(Actor *actor)
{
    ActorState *state = actor->privateState;
    Player *player = state->player;
    Vec3 position;
    Vec3 backward;
    Vec3 direction;

    if (actor->state == 1) {
        GadgetRecord *record = func_024628(12, player->index);
        GadgetStats *stats = func_024670(12, state->player->index);

        if (record->progress < stats->limit) {
            func_125E78(&position, &actor->transform, &D_00208DF0);
            backward.x = -actor->transform.m[4];
            backward.y = -actor->transform.m[5];
            backward.z = -actor->transform.m[6];
            if (player->blocked == 0) {
                unsigned int progress = (unsigned int)func_1B5420(state->action);

                record = func_024628(12, state->player->index);
                progress += record->progress;
                if (func_1B5408(state->action) == 0) {
                    stats = func_024670(12, state->player->index);
                    if (progress < stats->limit && state->actionTime == 0.0f)
                        func_1B4170(actor, &position, &backward);
                }
            }
        }
    }

    func_125E78(&position, &actor->transform, &D_00208DF0);
    func_1D7B30(state->actionState, &position, 0);

    if (state->pendingEffect && state->effectTime == 0.0f) {
        Vec3 *fallback;
        float lengthSquared;

        func_125E78(&position, &actor->transform, &D_00227A60);
        if (state->target != 0) {
            func_0807B0(state->target, &direction, 0, 0);
            direction.x -= position.x;
            direction.y -= position.y;
            direction.z -= position.z;
            lengthSquared = direction.x * direction.x + direction.y * direction.y
                          + direction.z * direction.z;
            if (!(lengthSquared < 2.3841858e-7f)) {
                float inverseLength = 1.0f / sqrtf(lengthSquared);
                direction.x *= inverseLength;
                direction.y *= inverseLength;
                direction.z *= inverseLength;
            } else {
                fallback = (Vec3 *)(func_03B410((char *)state->player) + 0x20);
                direction.x = fallback->x;
                direction.y = fallback->y;
                direction.z = fallback->z;
            }
        } else {
            fallback = (Vec3 *)(func_03B410((char *)state->player) + 0x20);
            direction.x = fallback->x;
            direction.y = fallback->y;
            direction.z = fallback->z;
        }
        func_0EF930(31, &position.x);
        func_1B54C8(state->action, &position, &direction);
        state->pendingEffect = 0;
    }
}
