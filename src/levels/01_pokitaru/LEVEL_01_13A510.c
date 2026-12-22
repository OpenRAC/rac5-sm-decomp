/* RAC5 role
 * Symbol: f
 * Name: CollectAgentTargets
 * Kind: descriptive
 * Subsystem: AI / Agents
 * Confidence: high
 * Behavior: Fills a list with the objects near an agent, sorted by distance,
 *   and returns their number. The search radius is one of the two floats at
 *   0xD8 and 0xDC of the agent state, the second one when the word at 0x6C is
 *   set. The other arguments are the list and its capacity.
 * Evidence: func_01C628 collects objects of selected kinds within a radius
 *   around a point, which here is the position at 0x30 of the object. The
 *   agent controller asks for up to eight candidates. The meaning of the word
 *   at 0x6C and of the fixed filters is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x13A510; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x13A510 */
typedef struct {
    char pad[0x58];
    char *p58;
} Obj;

typedef struct {
    char pad[0x6C];
    int flag;
    char pad2[0xD8 - 0x70];
    float lo;
    float hi;
} Inner;

extern int func_01C628(int a, int b, char *c, int d, int e, int f, int g, float h);

int f(Obj *a0, int b, int c)
{
    Inner *p = (Inner *)a0->p58;
    float v;

    if (p->flag)
        v = p->hi;
    else
        v = p->lo;
    return func_01C628(b, c, (char *)a0 + 0x30, 0x529, 0x101, 0x2, 0x1, v);
}
