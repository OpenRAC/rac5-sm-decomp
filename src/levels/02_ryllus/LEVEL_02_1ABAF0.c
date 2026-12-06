struct TriggerVolume;

/* MoviePlayerChange update in USA LEVEL_02. The class dispatcher supplies
 * a frame delta that this callback ignores. The pinned isolated link
 * reproduces all 120 body bytes. Integrate after review of the movie
 * completion callback and context declarations.
 */

typedef void (*MovieCompletion)(void *context);

typedef struct {
    char pad00[4];
    const struct TriggerVolume *trigger;
} State;

typedef struct {
    char pad00[0x45];
    unsigned char mode;
    unsigned char started;
    char pad47[0x54 - 0x47];
    State *state;
} Object;

extern char D_0024C650[];
extern int func_08B060(const struct TriggerVolume *volume, const float *point);
extern void func_027080(int slot, int start, MovieCompletion completion, MovieCompletion secondary,
                        void *context, int value, int enabled);
extern void func_1ABB68(void *context);

void func_1ABAF0(void *context, float delta)
{
    Object *object = context;
    char *base;

    if (object->started == 1)
        return;
    base = D_0024C650;
    if (func_08B060(object->state->trigger, (const float *)(base + 0x30))) {
        func_027080(object->mode, 1, func_1ABB68, 0, object, -1, 1);
        object->started = 1;
    }
}
