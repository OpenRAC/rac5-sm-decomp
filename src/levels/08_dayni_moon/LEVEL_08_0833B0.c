/* RAC5 role
 * Symbol: func_0833B0
 * Name: TestSphereAgainstView
 * Kind: inferred
 * Subsystem: Graphics / Visibility
 * Confidence: medium
 * Behavior: Copies a three-word center into a four-word record, stores the
 *   given radius as its last word and returns the result of func_0833E8 for
 *   that record.
 * Evidence: func_0833E8 receives only the address of the record and its
 *   integer result is returned unchanged. The matched caller, in LEVEL_15,
 *   passes the center and the scaled radius of a drawn element and uses the
 *   result as a drawing parameter. The meaning of each result value belongs to
 *   func_0833E8.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0833B0; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_08:0x0833B0 -- a 16-byte packet built on the stack and handed
   to func_0833E8.  The first 12 bytes come from the argument block,
   the last one is the float argument. */
typedef struct {
    float f[2];
    int x;
} F12;

typedef struct {
    F12 block;
    float v;
} Packet;

extern int func_0833E8(Packet *packet);

int func_0833B0(F12 *src, float v)
{
    Packet packet;

    packet.block = *src;
    packet.v = v;
    return func_0833E8(&packet);
}
