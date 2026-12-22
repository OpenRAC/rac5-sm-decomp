/* RAC5 role
 * Symbol: func_138398
 * Name: CollectAgentTargets
 * Kind: descriptive
 * Subsystem: AI / Agents
 * Confidence: high
 * Behavior: Fills a list with the objects near an agent, sorted by distance,
 *   and returns their number. The search radius is one of the two floats at
 *   0xD8 and 0xDC of the agent state, the second one when the word at 0x6C is
 *   set. The other arguments are the list and its capacity.
 * Evidence: func_01BCA8 collects objects of selected kinds within a radius
 *   around a point, which here is the position at 0x30 of the object. The
 *   agent controller asks for up to eight candidates. The meaning of the word
 *   at 0x6C and of the fixed filters is not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x138398; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x138398 */
typedef struct {
    unsigned char pad0[0x6C];
    int flag_6C;
    unsigned char pad1[0x68];
    float v_D8;
    float v_DC;
} Inner;

typedef struct {
    unsigned char pad0[0x58];
    Inner *p_58;
} Rec;

extern int func_01BCA8(void *a0, void *a1, void *a2, int a3, int a4, int a5, int a6, float f);

int func_138398(Rec *a0, void *a1, void *a2)
{
    Inner *p = a0->p_58;
    float alpha = p->flag_6C ? p->v_DC : p->v_D8;

    return func_01BCA8(a1, a2, (unsigned char *)a0 + 0x30, 0x529, 0x101, 2, 1, alpha);
}
