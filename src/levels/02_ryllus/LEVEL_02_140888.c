/* RAC5 role
 * Symbol: func_140888
 * Name: CollectAgentTargets
 * Kind: descriptive
 * Subsystem: AI / Agents
 * Confidence: high
 * Behavior: Fills a list with the objects near an agent, sorted by distance,
 *   and returns their number. The search radius is one of the two floats at
 *   0xD8 and 0xDC of the agent state, the second one when the word at 0x6C is
 *   set. The other arguments are the list and its capacity.
 * Evidence: func_01CF88 collects objects of selected kinds within a radius
 *   around a point, which here is the position at 0x30 of the object. The
 *   agent controller asks for up to eight candidates. The meaning of the word
 *   at 0x6C and of the fixed filters is not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x140888; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x140888 */
typedef struct {
    char pad6C[0x6C];
    int f6C;
    char pad70[0x68];
    float fD8;
    float fDC;
} Inner;

typedef struct {
    char pad58[0x58];
    Inner *f58;
} Outer;

int func_01CF88(int a0, int a1, char *a2, int a3, int a4, int a5, int a6, float f12);

int func_140888(int a0, int a1, int a2)
{
    Inner *p = ((Outer *)a0)->f58;
    float f;

    if (p->f6C != 0)
        f = p->fDC;
    else
        f = p->fD8;
    return func_01CF88(a1, a2, (char *)a0 + 0x30, 0x529, 0x101, 2, 1, f);
}
