/* RAC5 role
 * Symbol: func_0FD0E0
 * Name: WriteNeutralTransform
 * Kind: descriptive
 * Subsystem: Giant Clank / Motion queue
 * Confidence: high
 * Behavior: Motion handler without a motion: it writes the neutral transform
 *   to the output, with no turn, no offset and scale 1. The queue entry and
 *   the weight are not read.
 * Evidence: func_0E98E8 fills a record with zeros and three values of 1.
 *   LEVEL_15:0x10B8F8, LEVEL_15:0x10C598, LEVEL_15:0x1122B8 and
 *   LEVEL_15:0x112A30 add this function to a motion queue, whose handlers all
 *   receive the output, the entry and a weight.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0FD0E0, LEVEL_21.REL + 0x0FD0E0; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0FD0E0 */
typedef struct Transform Transform;

extern void func_0E98E8(Transform *transform);

void func_0FD0E0(Transform *out, void *entry, float weight)
{
    func_0E98E8(out);
}
