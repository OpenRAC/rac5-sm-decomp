/* RAC5 role
 * Symbol: func_07B220
 * Name: TestSphereAgainstView
 * Kind: inferred
 * Subsystem: Graphics / Visibility
 * Confidence: medium
 * Behavior: Copies a three-word center into a four-word record, stores the
 *   given radius as its last word and returns the result of func_07B258 for
 *   that record.
 * Evidence: func_07B258 receives only the address of the record and its
 *   integer result is returned unchanged. The matched caller, in LEVEL_15,
 *   passes the center and the scaled radius of a drawn element and uses the
 *   result as a drawing parameter. The meaning of each result value belongs to
 *   func_07B258.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x07B220; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_03:0x07B220 -- builds the call record on the stack and hands it
   over to the shared player code. */
typedef struct {
    float x;
    float y;
} Vec2;

typedef struct {
    Vec2 v;
    int i;
} Small;

typedef struct {
    Small s;
    float w;
} Big;

int func_07B258(Big *b);

int func_07B220(Small *src, float w)
{
    Big b;

    b.s = *src;
    b.w = w;
    return func_07B258(&b);
}
