/* RAC5 role
 * Symbol: func_138920
 * Name: CollectAgentTargets
 * Kind: descriptive
 * Subsystem: AI / Agents
 * Confidence: high
 * Behavior: Fills a list with the objects near an agent, sorted by distance,
 *   and returns their number. The search radius is one of the two floats at
 *   0xD8 and 0xDC of the agent state, the second one when the word at 0x6C is
 *   set. The other arguments are the list and its capacity.
 * Evidence: func_01C390 collects objects of selected kinds within a radius
 *   around a point, which here is the position at 0x30 of the object. The
 *   agent controller asks for up to eight candidates. The meaning of the word
 *   at 0x6C and of the fixed filters is not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x138920; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x138920 */
typedef struct {
    char pad_00[0x6C];
    int f_6C;
    char pad_70[0x68];
    float f_D8;
    float f_DC;
} Sub;

typedef struct {
    char pad_00[0x30];
    char buf[0x10];
    char pad_40[0x18];
    Sub *sub;
} Obj;

extern int func_01C390(void *a, void *b, void *c, int d, int e, int f, int g, float h);

int func_138920(Obj *a0, void *a1, void *a2)
{
    Sub *s = a0->sub;
    float f;

    if (s->f_6C)
        f = s->f_DC;
    else
        f = s->f_D8;
    return func_01C390(a1, a2, a0->buf, 0x529, 0x101, 2, 1, f);
}
