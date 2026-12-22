/* RAC5 role
 * Symbol: func_220288
 * Name: StartSparkForOwnerClass
 * Kind: inferred
 * Subsystem: Objects / Timed state
 * Confidence: medium
 * Behavior: Sets the first float of a spark record to 1 when the owner has
 *   the class 0xCF5F16FF or 0x5A59F5CB and, when the sound is loaded, starts
 *   it at the actor. Does nothing without an owner or for another class. The
 *   last argument is not read.
 * Evidence: The class id is the word at 0x24 of the class record of the
 *   owner, and func_088940 starts a positional sound with the four floats of
 *   the record. The callers pass 0 or 1 as the last argument. The two classes
 *   are not named.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x220288; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x220288 */
extern char D_00252A54[];
extern void func_088940(void *a0, void *a1, int a2, int a3, int t0, int t1, int t2, int t3, float f12, float f13, float f14, float f15);

struct Gx {
    char pad0[0x14];
    float f14;
    float f18;
    float f1C;
    float f20;
};

void func_220288(float *a0, void *a1, unsigned char *a2, int unused)
{
    unsigned int key;
    struct Gx *g;

    if (a2 == 0) {
        return;
    }
    key = *(unsigned int *)(*(char **)(a2 + 0x40) + 0x24);
    if (key != 0xCF5F16FF) {
        if (key != 0x5A59F5CB) {
            return;
        }
    }
    *a0 = 1.0f;
    g = *(struct Gx **)D_00252A54;
    if (g == 0) {
        return;
    }
    func_088940(a1, g, 0, 0, 0, 0, 0, 1, g->f14, g->f18, g->f1C, g->f20);
}
