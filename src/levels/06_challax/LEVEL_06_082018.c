/* USA LEVEL_06.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0891D8.c
   (LEVEL_01.REL 0x0891D8, matched in PR #477), placed at 0x082018. Calls and data
   use this module's local addresses. */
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

extern int D_001E518C[];
extern unsigned char D_0022A5B0[];

extern void func_025490(void *, const void *, unsigned int);
extern void func_083FF8(struct AnimBank *, unsigned char, unsigned char,
                        unsigned char, int);
extern void func_084D18(struct AnimState *);

void func_0891D8(struct Animator *animator)
{
    int i;

    D_001E518C[0] = animator->bank_index;
    if ((animator->flags & 1) && animator->second) {
        func_025490(D_0022A5B0, animator->copy_source,
                    animator->second->groups[D_001E518C[0]]->frame_count * 3);
    } else if (animator->first) {
        func_083FF8(animator->first, 0, 0, 0, 0);
    }

    if (animator->second)
        func_083FF8(animator->second, 0, 0, 0, (animator->flags >> 8) & 1);
    if (!(animator->flags & 4)) {
        for (i = 0; i < animator->count; ++i) {
            struct AnimState *state = animator->states[i];
            if (!state->bank)
                continue;
            if (state->bank_index != D_001E518C[0])
                func_084D18(animator->states[i]);
            if (animator->states[i]->bank &&
                animator->states[i]->bank->active != 0.0f)
                func_083FF8(animator->states[i]->bank,
                            animator->states[i]->animation,
                            animator->states[i]->event,
                            animator->states[i]->frame_count, 0);
        }
    }
    animator->dirty = 0;
}
