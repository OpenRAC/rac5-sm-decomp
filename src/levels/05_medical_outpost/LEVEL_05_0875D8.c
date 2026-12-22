/* RAC5 role
 * Symbol: func_0875D8
 * Name: ResetInstanceRecords
 * Kind: descriptive
 * Subsystem: Models / Instance buffers
 * Confidence: medium
 * Behavior: Clears two words in every 0x70-byte record of the buffer of a
 *   model instance; the number of records is the count byte of its model. When
 *   the instance has no buffer yet, func_089D00 is called first to give it
 *   one. A null instance is ignored.
 * Evidence: func_089D00 takes the oldest buffer that is large enough, links
 *   it with the same object and calls this function back. The instance stays
 *   in the first argument register at the call. What the two words of a record
 *   hold is not established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0875D8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0875D8 */
struct Rec { int a; char pad[0x08]; int b; char pad2[0x60]; };
struct Tab { char pad[8]; char *recs; };
struct Own { char pad[4]; struct Hdr *hdr; char pad2[8]; struct Tab *tab; };
struct Hdr { char pad[0x2f]; unsigned char count; };
extern void func_089D00(struct Own *state);

void func_0875D8(struct Own *state)
{
    int index;
    if (state != 0) {
        if (state->tab == 0)
            func_089D00(state);
        for (index = 0; index < state->hdr->count; index++) {
            *(int *)(state->tab->recs + index * 0x70 + 12) = 0;
            *(int *)(state->tab->recs + index * 0x70) = 0;
        }
    }
}
