/* RAC5 role
 * Symbol: func_032848
 * Name: IsPointInsideCorridor
 * Kind: descriptive
 * Subsystem: Movement / Path corridors
 * Confidence: medium
 * Behavior: Tests whether a point lies between the two side lines of a path
 *   corridor. Finds the segment of the point with func_032AD0, starting from
 *   the segment index stored in the record, and returns the result of
 *   func_033330 for it. The third argument, the same index, is not read.
 * Evidence: func_032AD0 walks along the corridor to the segment of a point
 *   and func_033330 tests a point against the two edges of one entry. The
 *   caller moves the walk target of an actor aside and uses the result to stay
 *   inside the corridor.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x032848; one complete USA placement
 */

/* LEVEL_01.REL:0x032848 */
typedef struct {
    char pad[0x2C];
    unsigned char kind;
} Obj;

extern int func_032AD0(Obj *obj, void *arg, int kind);
extern int func_033330(Obj *obj, void *arg, int value);

int func_032848(Obj *obj, void *arg, int unused)
{
    return func_033330(obj, arg, func_032AD0(obj, arg, obj->kind));
}
