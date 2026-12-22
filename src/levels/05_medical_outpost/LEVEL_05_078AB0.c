/* RAC5 role
 * Symbol: func
 * Name: TestSphereAgainstView
 * Kind: inferred
 * Subsystem: Graphics / Visibility
 * Confidence: medium
 * Behavior: Copies a three-word center into a four-word record, stores the
 *   given radius as its last word and returns the result of func_078AE8 for
 *   that record.
 * Evidence: func_078AE8 receives only the address of the record and its
 *   integer result is returned unchanged. The matched caller, in LEVEL_15,
 *   passes the center and the scaled radius of a drawn element and uses the
 *   result as a drawing parameter. The meaning of each result value belongs to
 *   func_078AE8.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x078AB0; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_05:0x078AB0 -- a 12-byte head copied on the stack, a float added,
   and the whole sample handed to the shared code. */
typedef struct {
    float x;
    float y;
    int i;
} Head;

typedef struct {
    Head h;
    float w;
} Sample;

extern int func_078AE8(Sample *s);

int func(Head *src, float w)
{
    Sample local;

    local.h = *src;
    local.w = w;
    return func_078AE8(&local);
}
