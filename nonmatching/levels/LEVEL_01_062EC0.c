/* USA LEVEL_01.REL:0x062EC0, 92 bytes.
 * Clears selected global state fields and stores two sound handles.
 * Pinned GNU EE with -fno-schedule-insns reproduces all 20 diagnostic links.
 * The handle slots are four bytes apart in every module. Struct and array
 * forms emitted 100 bytes and differed at +0x08. Another retail function
 * reads the second slot in each module, but those consumers remain unaccepted.
 * Reopen with reviewed placement-local bindings for both sound handles.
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
