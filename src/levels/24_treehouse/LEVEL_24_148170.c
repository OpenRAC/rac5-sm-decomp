/* RAC5 role
 * Symbol: func_148170
 * Name: InitDelayedHandler
 * Kind: inferred
 * Subsystem: Objects / Setup
 * Confidence: medium
 * Behavior: Clears the first halfword of an object, sets up the record at
 *   0x48 with two fixed tables and the four remaining arguments through
 *   func_02BB18, and sets the float at 0x80 to 60. Returns nothing.
 * Evidence: func_02BB18 receives the record, the tables D_0035DC6C and
 *   D_0035D9C8, two values and two floats. That the 60 is a delay is inferred
 *   from its size; the object is not identified.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x148170; 11 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x148170 */
extern char D_0035DC6C[];
extern char D_0035D9C8[];

void func_02BB18(char *a0, char *a1, char *a2, int a3, int a4, float first, float second);

void func_148170(int a0, int a1, int a2, float first, float second)
{
    *(short *)a0 = 0;
    func_02BB18((char *)a0 + 0x48, D_0035DC6C, D_0035D9C8, a1, a2, first, second);
    *(float *)(a0 + 0x80) = 60.0f;
}
