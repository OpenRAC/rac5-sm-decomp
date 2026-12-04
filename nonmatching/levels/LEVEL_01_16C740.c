/* USA LEVEL_01.REL:0x16C740.
 *
 * The EndMovie update tests the trigger and queues the existing transition
 * callback before setting mode 3. Reopen when the base-address lifetime
 * used for the trigger position is recovered.
 * The pinned route links 144 bytes with 13 differing words from +0x4.
 * The queue stores the callback and object as word arguments.
 */
typedef struct {
    void *trigger;
} Config;

typedef struct {
    char pad00[0x30];
    float position[3];
} TriggerContext;

typedef struct {
    char pad00[0x45];
    unsigned char id;
    unsigned char mode;
    char pad47[0xD];
    Config *config;
    int *state;
} Object;

extern TriggerContext D_00235140;

void func_16C7D0(Object *object);
extern int func_084708(void *trigger, float *position);
extern void func_0267A8(int id, int mode, int callback, int group, int object,
                        int state, int enabled);

void func_16C740(Object *object)
{
    int *state;
    TriggerContext *context = &D_00235140;

    if (object->mode != 4) {
        state = object->state;
        if (func_084708(object->config->trigger, context->position) &&
            object->mode != 3) {
            func_0267A8(object->id, 1, (int)func_16C7D0, 0, (int)object, *state, 1);
            object->mode = 3;
        }
    }
}
