/* RAC5 role
 * Symbol: func_13D548
 * Name: CollectAgentTargets
 * Kind: descriptive
 * Subsystem: AI / Agents
 * Confidence: high
 * Behavior: Fills a list with the objects near an agent, sorted by distance,
 *   and returns their number. The search radius is one of the two floats at
 *   0xD8 and 0xDC of the agent state, the second one when the word at 0x6C is
 *   set. The other arguments are the list and its capacity.
 * Evidence: func_01CCE8 collects objects of selected kinds within a radius
 *   around a point, which here is the position at 0x30 of the object. The
 *   agent controller asks for up to eight candidates. The meaning of the word
 *   at 0x6C and of the fixed filters is not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x13D548; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x13D548 */
typedef struct {
    char pad[0x6C];
    int f6C;
    char pad2[0x68];
    float fD8;
    float fDC;
} V;

extern int func_01CCE8(int a0, int a1, void *a2, int a3, int a4, int a5, int a6, float f);

int func_13D548(char *a0, int a1, int a2)
{
    V *v1 = *(V **)(a0 + 0x58);
    float f = v1->f6C ? v1->fDC : v1->fD8;

    return func_01CCE8(a1, a2, a0 + 0x30, 0x529, 0x101, 2, 1, f);
}
