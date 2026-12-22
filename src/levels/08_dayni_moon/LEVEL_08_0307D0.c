/* RAC5 role
 * Symbol: func_0307D0
 * Name: FollowPathWithReactions
 * Kind: descriptive
 * Subsystem: Movement / Path following
 * Confidence: medium
 * Behavior: Moves an actor one step along its path unless it plays the
 *   animation given by the third byte of the animation set. While that
 *   animation runs it returns 5 and, once it has ended, clears the speed
 *   values and starts the animation of the first byte. Otherwise it runs
 *   func_030678 with 0.2, reports every result except 0 and 2 to func_031C20
 *   and returns the result.
 * Evidence: func_084DB0 returns the current animation, func_084A40 tests its
 *   end and func_084C98 starts one. func_030678 returns the result code of the
 *   path step, and func_031C20 receives it with the animation set. The flags
 *   are only passed on.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0307D0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0307D0 */
typedef struct {
    unsigned char b0, b1, b2, b3;
} Bytes_t;

typedef struct {
    char pad00[0x1C];
    float f1C;
    int f20;
    int f24;
} Motion;

extern int func_084DB0(void *actor);
extern int func_084A40(void *actor, int a);
extern void func_084C98(void *actor, int id, int a, int b, float f, float g);
extern int func_030678(float amount, Motion *out, void *actor, float *other,
                       unsigned int flags);
extern void func_031C20(void *obj, int sel, Bytes_t s, int cur);

int func_0307D0(Motion *m, void *actor, float *other, Bytes_t s,
                unsigned int flags)
{
    int cur;
    int r;
    Bytes_t t;

    cur = func_084DB0(actor);
    if (cur == s.b2) {
        if (func_084A40(actor, 0) != 0) {
            m->f1C = 0.0f;
            m->f24 = 0;
            m->f20 = 0;
            func_084C98(actor, s.b0, 0, 1, 0.15f, m->f1C);
        }
        return 5;
    }
    r = func_030678(0.2f, m, actor, other, flags);
    if (r != 2 && r != 0) {
        t = s;
        func_031C20(actor, r, t, cur);
    }
    return r;
}
