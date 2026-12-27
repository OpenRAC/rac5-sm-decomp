/* RAC5 role
 * Symbol: func_16AA88
 * Name: UpdateHomingPickup
 * Kind: descriptive
 * Subsystem: Multiplayer / Pickups
 * Confidence: medium
 * Behavior: Moves a pickup that homes on the player stored in its state.
 *   When the player already holds the maximum amount, func_0383A8 reports true
 *   for the player, or the player is not active, it calls func_16B0F8 with
 *   mode 0. Within 0.75 units it hands the pickup over through func_16B3F0,
 *   beyond 32 units it removes the object through func_06F940. Otherwise it
 *   moves along its direction, raises its speed up to about 0.8 and turns the
 *   direction toward a point 0.6 above the player.
 * Evidence: func_0220C8 returns the table cell for the kind and column,
 *   whose amount is compared with the limit of its current slot, and
 *   func_16B3F0 adds to that same amount. The multiplayer body repeats the
 *   structure of the LEVEL_01 pickup at 0x19B5F0. The original class name and
 *   the meaning of func_0383A8 are not established.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x16BDD8
 */

/* LEVEL_16.REL:0x16BDD8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Slot {
    char pad0[0x38];
    int amount;
} Slot;

typedef struct Cell {
    char pad0[0x10];
    Slot *slots[11];
    int slot_index;
    int amount;
} Cell;

typedef struct Target {
    char pad0[0x30];
    float position[4];
    char pad40[0xF4 - 0x40];
    unsigned int active;
    int column;
} Target;

typedef struct State {
    Target *target;
} State;

typedef struct Homing {
    float direction[3];
    float speed;
    char pad10[8];
    unsigned char kind;
} Homing;

typedef struct Object {
    char pad0[0x30];
    float position[4];
    char pad40[0x54 - 0x40];
    Homing *homing;
    State *state;
} Object;

extern float D_001E0630;
extern float sqrtf(float x);
extern Cell *func_0220C8(unsigned int row, int column);
extern int func_0383A8(char *object);
extern int func_16B0F8(Object *object, int mode);
extern void func_16B3F0(char *object, void *unused, char *state);
extern void func_06F940(Object *object, int notify);

static __inline__ void Copy3(float *dst, const float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

static __inline__ void Sub3(float *out, const float *a, const float *b)
{
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

static __inline__ void MulAdd3(float *out, const float *a, const float *b, float s)
{
    out[0] = a[0] + b[0] * s;
    out[1] = a[1] + b[1] * s;
    out[2] = a[2] + b[2] * s;
}

void func_16AA88(Object *object)
{
    State *state;
    Target *target;
    Homing *homing;
    Cell *cell;
    float delta[4];
    float aim[4];
    float limit[4];
    float *selected;
    float *speed;
    float distance_squared;
    float length_squared;
    float inverse_length;

    state = object->state;
    target = state->target;
    homing = object->homing;
    if (target != 0) {
        Copy3(delta, target->position);
        delta[1] = delta[1] + 0.6f;
        Sub3(delta, delta, object->position);
        distance_squared = delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2];
        cell = func_0220C8(homing->kind, state->target->column);
        if (cell->amount == cell->slots[cell->slot_index]->amount ||
            func_0383A8((char *)target) != 0 || target->active == 0) {
            func_16B0F8(object, 0);
        } else if (distance_squared < 0.5625f) {
            func_16B3F0((char *)object, state->target, (char *)cell);
        } else if (1024.0f < distance_squared) {
            func_06F940(object, 1);
        } else {
            speed = &homing->speed;
            MulAdd3(object->position, object->position, homing->direction, homing->speed * D_001E0630);
            homing->speed = homing->speed + D_001E0630 * (0.060000002f * STEP);
            limit[0] = (0.6666667f * STEP);
            selected = limit;
            if (homing->speed < (0.6666667f * STEP))
                selected = speed;
            homing->speed = *selected;
            Copy3(aim, target->position);
            aim[1] = aim[1] + 0.6f;
            Sub3(aim, aim, object->position);
            length_squared = aim[0] * aim[0] + aim[1] * aim[1] + aim[2] * aim[2];
            if (!(length_squared < 2.3841858e-07f)) {
                inverse_length = 1.0f / sqrtf(length_squared);
                aim[0] = aim[0] * inverse_length;
                aim[1] = aim[1] * inverse_length;
                aim[2] = aim[2] * inverse_length;
            }
            if (homing->speed < (0.6666667f * STEP)) {
                homing->direction[0] = (aim[0] - homing->direction[0]) * 0.12f + homing->direction[0];
                homing->direction[1] = (aim[1] - homing->direction[1]) * 0.12f + homing->direction[1];
                homing->direction[2] = (aim[2] - homing->direction[2]) * 0.12f + homing->direction[2];
            } else if (homing->direction[1] > 0.0f) {
                homing->direction[0] = (aim[0] - homing->direction[0]) * 0.3f + homing->direction[0];
                homing->direction[1] = (aim[1] - homing->direction[1]) * 0.3f + homing->direction[1];
                homing->direction[2] = (aim[2] - homing->direction[2]) * 0.3f + homing->direction[2];
            } else {
                Copy3(homing->direction, aim);
            }
        }
    }
}
