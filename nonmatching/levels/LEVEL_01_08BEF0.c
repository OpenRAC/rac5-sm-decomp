/*
 * USA LEVEL_01.REL candidate [0x08BEF0, 0x08C078).
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Linked 416 / 392 bytes.
 * First differing word at +0x0.
 * Recover the animation bank overlay and establish the zero-count invariant
 * or the EE behavior for that load.
 */
struct AnimGroup {
    int word0;
    int frame_count;
    unsigned char *frames;
    int word12;
    int word16;
    unsigned char *remaps;
};

struct AnimBank {
    struct AnimGroup **groups;
    unsigned char *metadata;
    int word8;
    float active;
};

struct AnimState {
    unsigned char requested;
    unsigned char animation;
    unsigned char frame_count;
    unsigned char event;
    unsigned char reserved;
    signed char bank_index;
    unsigned char padding[2];
    struct AnimBank *bank;
};

struct AnimEvent {
    unsigned char reserved[4];
    unsigned char animation;
    unsigned char padding[11];
};

struct RemapControl {
    unsigned char reserved[0x14];
    unsigned int enabled;
};

extern int D_001F628C;
extern struct RemapControl *D_0023F034;

void func_08BEF0(struct AnimState *state)
{
    int i;
    struct AnimBank *bank;
    struct AnimGroup *group;

    if (!state->bank->metadata[D_001F628C + 0x2f])
        state->bank = 0;
    state->animation = state->requested;
    if (D_0023F034->enabled)
        state->animation = state->bank->groups[D_001F628C]->remaps[state->animation];

    bank = state->bank;
    for (i = 0; i < bank->metadata[D_001F628C + 0x2f]; ++i) {
        const struct AnimEvent *events =
            ((const struct AnimEvent *const *)bank->metadata)[D_001F628C + 3];
        if (events[i].animation == state->animation) {
            state->event = i;
            break;
        }
    }

    state->frame_count = 1;
    bank = state->bank;
    group = bank->groups[D_001F628C];
    for (i = state->animation + 1; i < group->frame_count; ++i) {
        if (group->frames[i * 0x50 + 0x44] < state->animation)
            break;
        ++state->frame_count;
        group = bank->groups[D_001F628C];
    }
    state->bank_index = D_001F628C;
}
