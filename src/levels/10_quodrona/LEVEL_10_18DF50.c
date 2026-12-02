/* USA LEVEL_10.REL 0x18DF50. Clears the listed triggers when the active
 * actor is outside the configured volume or the volume is absent.
 */

struct TriggerVolume;

typedef struct TriggerState {
    unsigned char reserved[0x21];
    unsigned char ids[8];
    unsigned char reserved_29[0x50 - 0x29];
    const struct TriggerVolume *volume;
} TriggerState;

typedef struct TriggerController {
    unsigned char reserved[0x54];
    TriggerState *state;
} TriggerController;

extern char *func_000F68(void);
extern int func_084D08(const struct TriggerVolume *volume, const float *position);
extern void func_017978(int id, int enabled);

void func_18DF50(TriggerController *controller)
{
    TriggerState *state = controller->state;
    char *actor = func_000F68();
    unsigned char *id;
    unsigned char *end;

    /* Retail adds the position offset even when the getter returns zero. */
    if (state->volume != 0 &&
        func_084D08(state->volume, (const float *)((unsigned int)actor + 0x30)) != 0) {
        return;
    }
    id = state->ids;
    end = id + sizeof(state->ids);
    do {
        if (*id != 0xFF)
            func_017978(*id, 0);
        id++;
    } while (id < end);
}
