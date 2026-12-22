/* RAC5 role
 * Symbol: func_081D10
 * Name: TestSphereAgainstView
 * Kind: inferred
 * Subsystem: Graphics / Visibility
 * Confidence: medium
 * Behavior: Copies a three-word center into a four-word record, stores the
 *   given radius as its last word and returns the result of func_081D48 for
 *   that record.
 * Evidence: func_081D48 receives only the address of the record and its
 *   integer result is returned unchanged. The matched caller, in LEVEL_15,
 *   passes the center and the scaled radius of a drawn element and uses the
 *   result as a drawing parameter. The meaning of each result value belongs to
 *   func_081D48.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x081D10; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_02:0x081D10 -- the twelve-byte vector is packed on the stack with
   the extra float, then handed to the next routine. */
typedef struct {
    float f[2];
    int flag;
} Vec12;

typedef struct {
    Vec12 vec;
    float extra;
} Vec16;

extern int func_081D48(Vec16 *p);

int func_081D10(Vec12 *src, float extra)
{
    Vec16 v;

    v.vec = *src;
    v.extra = extra;
    return func_081D48(&v);
}
