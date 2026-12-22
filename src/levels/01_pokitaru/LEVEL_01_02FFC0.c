/* RAC5 role
 * Symbol: func_02FFC0
 * Name: FollowPathWithReactions
 * Kind: descriptive
 * Subsystem: Movement / Path following
 * Confidence: medium
 * Behavior: Moves an actor one step along its path unless it plays the
 *   animation given by the third byte of the animation set. While that
 *   animation runs it returns 5 and, once it has ended, clears the speed
 *   values and starts the animation of the first byte. Otherwise it runs
 *   func_02FE68 with 0.2, reports every result except 0 and 2 to func_031A70
 *   and returns the result.
 * Evidence: func_07CE40 returns the current animation, func_07CAB8 tests its
 *   end and func_07CD28 starts one. func_02FE68 returns the result code of the
 *   path step, and func_031A70 receives it with the animation set. The flags
 *   are only passed on.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x02FFC0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x02FFC0 */
typedef struct {
    unsigned char b0, b1, b2, b3;
} Bytes_t;

typedef struct {
    char pad00[0x1C];
    float f1C;
    int f20;
    int f24;
} Motion;

extern int func_07CE40(void *actor);
extern int func_07CAB8(void *actor, int a);
extern void func_07CD28(void *actor, int id, int a, int b, float f, float g);
extern int func_02FE68(float amount, Motion *out, void *actor, float *other,
                       unsigned int flags);
extern void func_031A70(void *obj, int sel, Bytes_t s, int cur);

int func_02FFC0(Motion *m, void *actor, float *other, Bytes_t s,
                unsigned int flags)
{
    int cur;
    int r;
    Bytes_t t;

    cur = func_07CE40(actor);
    if (cur == s.b2) {
        if (func_07CAB8(actor, 0) != 0) {
            m->f1C = 0.0f;
            m->f24 = 0;
            m->f20 = 0;
            func_07CD28(actor, s.b0, 0, 1, 0.15f, m->f1C);
        }
        return 5;
    }
    r = func_02FE68(0.2f, m, actor, other, flags);
    if (r != 2 && r != 0) {
        t = s;
        func_031A70(actor, r, t, cur);
    }
    return r;
}
