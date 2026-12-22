/* RAC5 role
 * Symbol: func_14B9B8
 * Name: CollectAgentTargets
 * Kind: descriptive
 * Subsystem: AI / Agents
 * Confidence: high
 * Behavior: Fills a list with the objects near an agent, sorted by distance,
 *   and returns their number. The search radius is one of the two floats at
 *   0xD8 and 0xDC of the agent state, the second one when the word at 0x6C is
 *   set. The other arguments are the list and its capacity.
 * Evidence: func_01CFA0 collects objects of selected kinds within a radius
 *   around a point, which here is the position at 0x30 of the object. The
 *   agent controller asks for up to eight candidates. The meaning of the word
 *   at 0x6C and of the fixed filters is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x14B9B8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x14B9B8 */
typedef struct {
    char pad_00[0x6C];
    int f_6C;
    char pad_70[0x68];
    float f_D8;
    float f_DC;
} Rec;

typedef struct {
    char pad_00[0x58];
    Rec *f_58;
} Obj;

extern int func_01CFA0(int a0, int a1, void *a2, int a3, int a4, int a5, int a6, float f12);

int func_14B9B8(Obj *a0, int a1, int a2)
{
    Rec *p = a0->f_58;
    float f = p->f_6C ? p->f_DC : p->f_D8;

    return func_01CFA0(a1, a2, (char *)a0 + 0x30, 0x529, 0x101, 2, 1, f);
}
