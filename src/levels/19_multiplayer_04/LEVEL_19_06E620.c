/* RAC5 role
 * Symbol: func_06E620
 * Name: TestSphereAgainstView
 * Kind: inferred
 * Subsystem: Graphics / Visibility
 * Confidence: medium
 * Behavior: Copies a three-word center into a four-word record, stores the
 *   given radius as its last word and returns the result of func_06E658 for
 *   that record.
 * Evidence: func_06E658 receives only the address of the record and its
 *   integer result is returned unchanged. The matched caller, in LEVEL_15,
 *   passes the center and the scaled radius of a drawn element and uses the
 *   result as a drawing parameter. The meaning of each result value belongs to
 *   func_06E658.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x06E620; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_19:0x06E620 -- packs a position and a float into a stack block. */
struct Vec {
    float x;
    float y;
    float z;
};

struct Block {
    struct Vec pos;
    float weight;
};

extern int func_06E658(struct Block *block);

int func_06E620(struct Vec *src, float weight)
{
    struct Block block;

    block.pos = *src;
    block.weight = weight;
    return func_06E658(&block);
}
