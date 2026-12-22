/* RAC5 role
 * Symbol: func_10F6F0
 * Name: MEM_memalign
 * Kind: recovered
 * Subsystem: Memory / Level heap
 * Confidence: high
 * Behavior: Takes an aligned block from the level heap. When size plus
 *   alignment fit in the remaining bytes, it moves the cursor, counts the
 *   block, books the used bytes for the asset type and returns the address;
 *   otherwise it returns 0. The name and the last argument are not read.
 * Evidence: The boot program contains the same routine under the symbol
 *   MEM_memalign__FUiUi12MEMAssetTypePcUi. D_00331738 holds cursor, last
 *   block, remaining bytes and block count, and func_10F630 adds the used
 *   bytes to a table by asset type.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x10F6F0; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x10F6F0 */
/* USA LEVEL_01:10F6F0, 140-byte candidate; measured 26 November 2026.
 * Profile pinned, assembler gnu-ee-trial; options: default.
 * Compiled 140 bytes: 13 differing words; first difference +0x38. No matching credit.
 * Remaining issue: register allocation only: in-place start = cursor - 1; start += align; start
 * &= -align now gives the retail instruction sequence (14 -> 13 words); retail keeps cursor a1 /
 * -align v1 / count v0, ours cursor v0 / -align a1 / count v1; 90 statement orders x 3 remaining
 * forms, cursor/count/mask/used locals, all profiles and sched flags unchanged
 * Reopen with new caller/type evidence or a source hypothesis that resolves the recorded
 * difference without changing accepted callers.
 */

/* LEVEL_01:0x10F6F0 -- carves an aligned block of the given size out of the shared arena (when it fits), updates the arena bookkeeping, notifies the helper and returns the block address or 0. */
typedef struct Arena {
    char pad_00[8];
    unsigned int cursor;
    unsigned int last;
    unsigned int remaining;
    char pad_14[4];
    int count;
} Arena;

extern Arena D_00331738;
extern void func_10F630(int arg, int consumed);

unsigned int func_10F6F0(unsigned int align, unsigned int size, int arg, const char *name, unsigned int extra)
{
  Arena *a = &D_00331738;
  unsigned int remaining = a->remaining;
  unsigned int cursor;
  unsigned int start;
  unsigned int consumed;
  if ((size + align) < remaining)
  {
    cursor = a->cursor;
    start = cursor - 1;
    start += align;
    start &= -align;
    a->count = a->count + 1;
    a->cursor = start + size;
    a->last = start;
    consumed = (start - cursor) + size;
    a->remaining = remaining - consumed;
    func_10F630(arg, consumed);
    return start;
  }
  return 0;
}
