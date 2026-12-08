/* SproutomaticPickup update in USA LEVEL_02. State 2 advances the timer
 * by one per update and requests the message after the teardown check.
 * The pinned isolated link reproduces all 244 body bytes. Integrate after
 * review of the trigger return, message mode and movie completion ABI.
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
        if (object->timer >= 30.0f)
            func_082F58((struct O07C670 *)object, 1);
        func_0BBDB8(1, func_138860(0x24A), 0, 0);
        break;
    }
}
