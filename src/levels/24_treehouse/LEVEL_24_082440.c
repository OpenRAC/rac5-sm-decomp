/* RAC5 role
 * Symbol: func_082440
 * Name: EvaluateAnimatorPose
 * Kind: descriptive
 * Subsystem: Animation / Pose evaluation
 * Confidence: medium
 * Behavior: Selects the animator's data variant and builds its pose. Starts
 *   from the saved component rows when flag 1 is set and a second animation is
 *   attached, otherwise from the first animation, then evaluates the second
 *   animation when there is one. Unless flag 4 is set, also evaluates each
 *   attached layer whose value at +0x0C is not zero, refreshing layers made
 *   for another variant first. Clears the byte at +0x2C.
 * Evidence: func_024910 is FastMemCopy and fills D_00209730, the component
 *   buffer that ANIM_SetAllComponentsDefault also writes, with three 16-byte
 *   rows per item. D_001C6F0C receives the variant index. The callers run it
 *   between ANIM_Begin and ANIM_End or save the buffer afterwards. func_084420
 *   and func_085108 are not documented yet, so their exact effect is inferred
 *   from this use.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x082440; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x082440 */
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

extern int D_001C6F0C[];
extern unsigned char D_00209730[];

extern void func_024910(void *, const void *, unsigned int);
extern void func_084420(struct AnimBank *, unsigned char, unsigned char,
                        unsigned char, int);
extern void func_085108(struct AnimState *);

void func_082440(struct Animator *animator)
{
    int i;

    D_001C6F0C[0] = animator->bank_index;
    if ((animator->flags & 1) && animator->second) {
        func_024910(D_00209730, animator->copy_source,
                    animator->second->groups[D_001C6F0C[0]]->frame_count * 3);
    } else if (animator->first) {
        func_084420(animator->first, 0, 0, 0, 0);
    }

    if (animator->second)
        func_084420(animator->second, 0, 0, 0, (animator->flags >> 8) & 1);
    if (!(animator->flags & 4)) {
        for (i = 0; i < animator->count; ++i) {
            struct AnimState *state = animator->states[i];
            if (!state->bank)
                continue;
            if (state->bank_index != D_001C6F0C[0])
                func_085108(animator->states[i]);
            if (animator->states[i]->bank &&
                animator->states[i]->bank->active != 0.0f)
                func_084420(animator->states[i]->bank,
                            animator->states[i]->animation,
                            animator->states[i]->event,
                            animator->states[i]->frame_count, 0);
        }
    }
    animator->dirty = 0;
}
