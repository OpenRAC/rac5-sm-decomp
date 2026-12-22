/* RAC5 role
 * Symbol: func_150728
 * Name: InitDelayedHandler
 * Kind: inferred
 * Subsystem: Objects / Setup
 * Confidence: medium
 * Behavior: Clears the first halfword of an object, sets up the record at
 *   0x48 with two fixed tables and the four remaining arguments through
 *   func_02E460, and sets the float at 0x80 to 60. Returns nothing.
 * Evidence: func_02E460 receives the record, the tables D_0039AF38 and
 *   D_0039B1DC, two values and two floats. That the 60 is a delay is inferred
 *   from its size; the object is not identified.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x150728; 11 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x150728 */
extern char D_0039AF38[];
extern char D_0039B1DC[];

void func_02E460(void *a, void *b, void *c, void *d, void *e, float first, float second);

void func_150728(void *a0, void *a1, void *a2, float first, float second)
{
    *(short *)a0 = 0;
    func_02E460((char *)a0 + 0x48, D_0039B1DC, D_0039AF38, a1, a2, first, second);
    *(float *)((char *)a0 + 0x80) = 60.0f;
}
