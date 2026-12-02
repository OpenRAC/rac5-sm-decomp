/*
 * USA LEVEL_01.REL candidate [0x0891D8, 0x08934C).
 * gnu-ee-trial-divpad / gnu-ee-trial, -quiet -O2 -G0.
 * Linked 372 / 372 bytes.
 * First differing word at +0x18.
 * Compare the scheduling of the bank-index store and flags load with a
 * closely related caller. Seven words remain in the prologue, early store
 * and branch delay slot.
 */
struct AnimGroup {
    int word0;
    int frame_count;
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

struct Animator {
    struct AnimState *copy_source;
    int flags;
    unsigned int word8;
    int bank_index;
    unsigned int word16;
    struct AnimBank *first;
    struct AnimBank *second;
    int count;
    struct AnimState *states[3];
    unsigned char dirty;
};

extern int D_001F628C;
extern unsigned char D_0023D830[];

extern void func_026FE0(void *, const void *, unsigned int);
extern void func_08B1B8(struct AnimBank *, unsigned char, unsigned char,
                        unsigned char, int);
extern void func_08BEF0(struct AnimState *);

void func_0891D8(struct Animator *animator)
{
    int i;

    D_001F628C = animator->bank_index;
    if ((animator->flags & 1) && animator->second) {
        func_026FE0(D_0023D830, animator->copy_source,
                    animator->second->groups[D_001F628C]->frame_count * 3);
    } else if (animator->first) {
        func_08B1B8(animator->first, 0, 0, 0, 0);
    }

    if (animator->second)
        func_08B1B8(animator->second, 0, 0, 0, (animator->flags >> 8) & 1);
    if (!(animator->flags & 4)) {
        for (i = 0; i < animator->count; ++i) {
            struct AnimState *state = animator->states[i];
            if (!state->bank)
                continue;
            if (state->bank_index != D_001F628C)
                func_08BEF0(animator->states[i]);
            if (animator->states[i]->bank &&
                animator->states[i]->bank->active != 0.0f)
                func_08B1B8(animator->states[i]->bank,
                            animator->states[i]->animation,
                            animator->states[i]->event,
                            animator->states[i]->frame_count, 0);
        }
    }
    animator->dirty = 0;
}
