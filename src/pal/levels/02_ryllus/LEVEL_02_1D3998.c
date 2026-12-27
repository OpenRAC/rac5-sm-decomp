/* RAC5 role
 * Symbol: func_1D3998
 * Name: UpdateSproutomaticPickup
 * Kind: descriptive
 * Subsystem: Weapons / Sproutomatic
 * Confidence: high
 * Behavior: Removes the pickup if already collected. Otherwise the trigger starts movie
 *   two, and state two shows text 0x167B until removal at 25 frames.
 * Evidence: The item check uses 0x11. The movie callback receives the pickup and the
 *   message path increments its own timer.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x1D4E90
 */
typedef void (*MovieCompletion)(void *context);

typedef struct {
    void *trigger;
} State;

typedef struct {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0x54 - 0x46];
    State *state;
    char pad58[0x70 - 0x58];
    float timer;
} Object;

extern int func_025828(int category, int selector);
struct O07C670;
extern void func_082F58(struct O07C670 *object, int notify);
extern int func_01ADF0(void *trigger);
extern void func_027080(int slot, int start, MovieCompletion completion, MovieCompletion secondary,
                        void *context, int value, int enabled);
extern void func_1D3A90(void *context);
extern char *func_138860(int key);
extern void func_0BBDB8(int mode, const char *text, const char *secondary,
                        void *arg3);

void func_1D3998(void *context, float delta)
{
    Object *object = context;
    State *state = object->state;

    switch (object->mode) {
    case 0:
        if (func_025828(0x11, -1)) {
            func_082F58((struct O07C670 *)object, 1);
        } else if (func_01ADF0(state->trigger)) {
            func_027080(2, 1, func_1D3A90, 0, object, -1, 1);
            object->mode = 1;
        }
        break;
    case 2:
        object->timer += 1.0f;
        if (object->timer >= 25.0f)
            func_082F58((struct O07C670 *)object, 1);
        func_0BBDB8(1, func_138860(0x167B), 0, 0);
        break;
    }
}
