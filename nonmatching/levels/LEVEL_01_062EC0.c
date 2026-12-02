/* USA LEVEL_01.REL:0x062EC0, 92 bytes.
 * Clears selected global state fields and resolves two sound asset IDs.
 * Pinned GNU EE -O2 -G0 -fno-schedule-insns links the complete
 * representative body exactly. The default route first differs at +0x14
 * in the scheduling of the final state clear before the first call.
 * Reopen after the per-source flag and module-local bindings are reviewed.
 */

typedef struct {
    unsigned char pad_00[0x2C];
    int state_2c;
    unsigned char pad_30[8];
    int state_38;
    int state_3c;
    int state_40;
    unsigned char flags_44;
    unsigned char flags_45;
} State;

extern State D_00239158;
extern void *D_001F49F0;
extern void *D_001F49F4;
extern int func_12A068(unsigned int asset_id);

void func_062EC0(void *player)
{
    State *state = &D_00239158;
    int handle;

    state->flags_45 = 0;
    state->flags_44 = 0;
    state->state_2c = 0;
    state->state_38 = 0;
    state->state_3c = 0;
    state->state_40 = 0;

    handle = func_12A068(0xBC036931u);
    D_001F49F0 = (void *)handle;
    handle = func_12A068(0xA620A9D9u);
    D_001F49F4 = (void *)handle;
}
