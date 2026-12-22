/* RAC5 role
 * Symbol: func_06EBF0
 * Name: TestSphereAgainstView
 * Kind: inferred
 * Subsystem: Graphics / Visibility
 * Confidence: medium
 * Behavior: Copies a three-word center into a four-word record, stores the
 *   given radius as its last word and returns the result of func_06EC28 for
 *   that record.
 * Evidence: func_06EC28 receives only the address of the record and its
 *   integer result is returned unchanged. The matched caller, in LEVEL_15,
 *   passes the center and the scaled radius of a drawn element and uses the
 *   result as a drawing parameter. The meaning of each result value belongs to
 *   func_06EC28.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x06EBF0; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_17:0x06EBF0 -- build a record on the stack and hand it over. */

typedef struct {
    float x;
    float y;
    float z;
} V3;

typedef struct {
    V3 v;
    float f;
} Record;

extern int func_06EC28(void *);

int func_06EBF0(V3 *src, float f)
{
    Record rec;

    rec.v = *src;
    rec.f = f;
    return func_06EC28(&rec);
}
