/* RAC5 role
 * Symbol: func_12FFF0
 * Name: CollectAgentTargets
 * Kind: descriptive
 * Subsystem: AI / Agents
 * Confidence: high
 * Behavior: Fills a list with the objects near an agent, sorted by distance,
 *   and returns their number. The search radius is one of the two floats at
 *   0xD8 and 0xDC of the agent state, the second one when the word at 0x6C is
 *   set. The other arguments are the list and its capacity.
 * Evidence: func_01AC18 collects objects of selected kinds within a radius
 *   around a point, which here is the position at 0x30 of the object. The
 *   agent controller asks for up to eight candidates. The meaning of the word
 *   at 0x6C and of the fixed filters is not known.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x12FFF0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x12FFF0 */
typedef struct {
    char pad[0x6C];
    int f_6C;
    char pad2[0xD8 - 0x70];
    float f_D8;
    float f_DC;
} Rec;

typedef struct {
    char pad[0x58];
    Rec *f_58;
} Obj;

extern int func_01AC18(void *a0, void *a1, void *a2, int a3, int t0, int t1, int t2, float f12);

int func_12FFF0(Obj *a0, void *a1, void *a2)
{
    Rec *v = a0->f_58;
    float f;

    if (v->f_6C)
        f = v->f_DC;
    else
        f = v->f_D8;
    return func_01AC18(a1, a2, (char *)a0 + 0x30, 0x529, 0x101, 2, 1, f);
}
