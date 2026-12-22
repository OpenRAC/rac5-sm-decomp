/* RAC5 role
 * Symbol: func_060200
 * Name: TestSphereAgainstView
 * Kind: inferred
 * Subsystem: Graphics / Visibility
 * Confidence: medium
 * Behavior: Copies a three-word center into a four-word record, stores the
 *   given radius as its last word and returns the result of func_060238 for
 *   that record.
 * Evidence: func_060238 receives only the address of the record and its
 *   integer result is returned unchanged. The matched caller, in LEVEL_15,
 *   passes the center and the scaled radius of a drawn element and uses the
 *   result as a drawing parameter. The meaning of each result value belongs to
 *   func_060238.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x060200, LEVEL_21.REL + 0x060200; 17
 *   complete USA placements share this behavior
 */

/* LEVEL_15:0x060200 -- a sample is staged on the stack and handed over. */
typedef struct {
    float f[2];
} Vec2;

typedef struct {
    Vec2 v;
    int flag;
} Sample;

typedef struct {
    Sample s;
    float w;
} Staged;

int func_060238(Staged *staged);

int func_060200(Sample *src, float w)
{
    Staged staged;

    staged.s = *src;
    staged.w = w;

    return func_060238(&staged);
}
