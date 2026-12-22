/* RAC5 role
 * Symbol: func_07E8A0
 * Name: TestSphereAgainstView
 * Kind: inferred
 * Subsystem: Graphics / Visibility
 * Confidence: medium
 * Behavior: Copies a three-word center into a four-word record, stores the
 *   given radius as its last word and returns the result of func_07E8D8 for
 *   that record.
 * Evidence: func_07E8D8 receives only the address of the record and its
 *   integer result is returned unchanged. The matched caller, in LEVEL_15,
 *   passes the center and the scaled radius of a drawn element and uses the
 *   result as a drawing parameter. The meaning of each result value belongs to
 *   func_07E8D8.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x07E8A0; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_04:0x07E8A0 -- copies the caller's vector into the payload the
   level keeps on the stack and hands it to the shared update routine
   (0x07E8D8), together with the caller's float. */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 v;
    float w;
} Payload;

extern int func_07E8D8(Payload *p);

int func_07E8A0(Vec3 *src, float t)
{
    Payload p;

    p.v = *src;
    p.w = t;
    return func_07E8D8(&p);
}
