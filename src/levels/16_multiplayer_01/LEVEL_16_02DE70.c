/* RAC5 role
 * Symbol: func_02DE70
 * Name: FollowPathWithReactions
 * Kind: descriptive
 * Subsystem: Movement / Path following
 * Confidence: medium
 * Behavior: Moves an actor one step along its path unless it plays the
 *   animation given by the third byte of the animation set. While that
 *   animation runs it returns 5 and, once it has ended, clears the speed
 *   values and starts the animation of the first byte. Otherwise it runs
 *   func_02DD18 with 0.2, reports every result except 0 and 2 to func_02F620
 *   and returns the result.
 * Evidence: This is the multiplayer copy of the single-player function.
 *   func_02DD18 returns the result code of the path step. The flags are only
 *   passed on.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x02DE70; one complete USA placement
 */

/* LEVEL_16.REL:0x02DE70 */
typedef struct {
    unsigned char b0, b1, b2, b3;
} Bytes_t;

typedef struct {
    char pad00[0x1C];
    float f1C;
    int f20;
    int f24;
} Motion;

extern int func_06FDC0(void *actor);
extern int func_06FB50(void *actor, int a);
extern void func_06FCA8(void *actor, int id, int a, int b, float f, float g);
extern int func_02DD18(float amount, Motion *out, void *actor, float *other,
                       unsigned int flags);
extern void func_02F620(void *obj, int sel, Bytes_t s, int cur);

int func_02DE70(Motion *m, void *actor, float *other, Bytes_t s,
                unsigned int flags)
{
    int cur;
    int r;
    Bytes_t t;

    cur = func_06FDC0(actor);
    if (cur == s.b2) {
        if (func_06FB50(actor, 0) != 0) {
            m->f1C = 0.0f;
            m->f24 = 0;
            m->f20 = 0;
            func_06FCA8(actor, s.b0, 0, 1, 0.15f, m->f1C);
        }
        return 5;
    }
    r = func_02DD18(0.2f, m, actor, other, flags);
    if (r != 2 && r != 0) {
        t = s;
        func_02F620(actor, r, t, cur);
    }
    return r;
}
