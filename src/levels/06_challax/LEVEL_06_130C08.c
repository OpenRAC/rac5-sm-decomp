/* RAC5 role
 * Symbol: func_130C08
 * Name: CollectAgentTargets
 * Kind: descriptive
 * Subsystem: AI / Agents
 * Confidence: high
 * Behavior: Fills a list with the objects near an agent, sorted by distance,
 *   and returns their number. The search radius is one of the two floats at
 *   0xD8 and 0xDC of the agent state, the second one when the word at 0x6C is
 *   set. The other arguments are the list and its capacity.
 * Evidence: func_01AE28 collects objects of selected kinds within a radius
 *   around a point, which here is the position at 0x30 of the object. The
 *   agent controller asks for up to eight candidates. The meaning of the word
 *   at 0x6C and of the fixed filters is not known.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x130C08; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x130C08 */
typedef struct {
    char pad0[0x6C];
    int f6C;
    char pad1[0xD8 - 0x70];
    float fD8;
    float fDC;
} Inner;

typedef struct {
    char pad0[0x58];
    Inner *p58;
} Obj;

extern int func_01AE28(int, int, void *, int, int, int, int, float);

int func_130C08(Obj *a0, int a1, int a2)
{
    Inner *p = a0->p58;
    float v = p->f6C ? p->fDC : p->fD8;

    return func_01AE28(a1, a2, (char *)a0 + 0x30, 0x529, 0x101, 2, 1, v);
}
