/* USA LEVEL_01.REL [0x162968, 0x162AA0), scene event callback.
 * The divpad/r5900-mfc1 route emits 304 of 312 bytes, first differing
 * at +0x18. Review flag reload and call scheduling against a sibling body.
 */
typedef struct {
    char *actor;
    unsigned char reserved_04[4];
    float start;
    float end;
    unsigned char reserved_10[0x2C];
    unsigned int event_flags;
} SniperEventState;

typedef struct {
    unsigned char reserved_00[0x58];
    SniperEventState *state;
} SniperEventObject;

typedef struct {
    char *actor;
} SniperEvent;

typedef struct {
    unsigned char reserved_00[0x24];
    int mode;
} SceneState;

extern SceneState *D_001F3FAC;
extern const char D_0021FB68[];
extern const char D_0021FB80[];
extern int D_002074F8[][4];

extern int func_0B39F8(int slot, const char *name, int event, unsigned int mask);
extern int func_06AB80(char *object);
extern void func_03BE20(void *object);
extern void func_0B5BB0(int index, int value, unsigned char flag, float amount);

void func_162968(const SniperEventObject *object, const SniperEvent *event)
{
    SniperEventState *state = object->state;
    float amount;

    if (state->event_flags == 0)
        return;

    if ((state->event_flags & 1) && state->actor == event->actor)
        func_0B39F8(0, D_0021FB68, -137, 0xFFFFFFFFu);

    if ((state->event_flags & 2) && state->actor == event->actor &&
        func_06AB80(state->actor)) {
        func_03BE20(event->actor);
        if (D_001F3FAC->mode != 2)
            func_0B39F8(0, D_0021FB80, -138, 0xFFFFFFFFu);
        amount = (state->end - state->start) / (state->end - 0.1f);
        func_0B5BB0(0, D_002074F8[(int)(amount * 3.0f)][0], 3, amount);
    }
}
