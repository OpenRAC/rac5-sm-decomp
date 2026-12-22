/* RAC5 role
 * Symbol: func_06E5B8
 * Name: TestSphereAgainstView
 * Kind: inferred
 * Subsystem: Graphics / Visibility
 * Confidence: medium
 * Behavior: Copies a three-word center into a four-word record, stores the
 *   given radius as its last word and returns the result of func_06E5F0 for
 *   that record.
 * Evidence: func_06E5F0 receives only the address of the record and its
 *   integer result is returned unchanged. The matched caller, in LEVEL_15,
 *   passes the center and the scaled radius of a drawn element and uses the
 *   result as a drawing parameter. The meaning of each result value belongs to
 *   func_06E5F0.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x06E5B8; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_16:0x06E5B8 -- un message prepare sur la pile puis envoye. */
typedef struct {
    float f[2];
    int   n;
} Sample;

typedef struct {
    Sample s;
    float  v;
} Message;

int func_06E5F0(Message *msg);

int func_06E5B8(Sample *src, float v)
{
    Message msg;

    msg.s = *src;
    msg.v = v;

    return func_06E5F0(&msg);
}
