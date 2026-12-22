/* RAC5 role
 * Symbol: func_158498
 * Name: InitDelayedHandler
 * Kind: inferred
 * Subsystem: Objects / Setup
 * Confidence: medium
 * Behavior: Clears the first halfword of an object, sets up the record at
 *   0x48 with two fixed tables and the four remaining arguments through
 *   func_02ED98, and sets the float at 0x80 to 60. Returns nothing.
 * Evidence: func_02ED98 receives the record, the tables D_003A92FC and
 *   D_003A9058, two values and two floats. That the 60 is a delay is inferred
 *   from its size; the object is not identified.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x158498; 11 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x158498 */
typedef struct {
    short w_00;
    char pad0[0x46];
    char f_48[1];
    char pad1[0x80 - 0x49];
    float f_80;
} Obj;

extern char D_003A92FC[];
extern char D_003A9058[];

void func_02ED98(void *a0, void *a1, void *a2, int a3, int a4, float first, float second);

void func_158498(Obj *a0, int a1, int a2, float first, float second)
{
    a0->w_00 = 0;
    func_02ED98(a0->f_48, D_003A92FC, D_003A9058, a1, a2, first, second);
    a0->f_80 = 60.0f;
}
