/* RAC5 role
 * Symbol: func_07D5A8
 * Name: TestSphereAgainstView
 * Kind: inferred
 * Subsystem: Graphics / Visibility
 * Confidence: medium
 * Behavior: Copies a three-word center into a four-word record, stores the
 *   given radius as its last word and returns the result of func_07D5E0 for
 *   that record.
 * Evidence: func_07D5E0 receives only the address of the record and its
 *   integer result is returned unchanged. The matched caller, in LEVEL_15,
 *   passes the center and the scaled radius of a drawn element and uses the
 *   result as a drawing parameter. The meaning of each result value belongs to
 *   func_07D5E0.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x07D5A8; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_07:0x07D5A8 -- a twelve-byte vector is copied onto the stack, the
   floating argument is stored next to it, and the whole twenty-byte record
   is handed to the next function. */
typedef struct {
    int i[3];
} V12;

typedef struct {
    V12 v;
    float f;
} V16;

int func_07D5E0(V16 *record);

int func_07D5A8(V12 *src, float f)
{
    V16 record;

    record.v = *src;
    record.f = f;
    return func_07D5E0(&record);
}
