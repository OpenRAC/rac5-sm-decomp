/* RAC5 role
 * Symbol: func_07BA58
 * Name: TestSphereAgainstView
 * Kind: inferred
 * Subsystem: Graphics / Visibility
 * Confidence: medium
 * Behavior: Copies a three-word center into a four-word record, stores the
 *   given radius as its last word and returns the result of func_07BA90 for
 *   that record.
 * Evidence: func_07BA90 receives only the address of the record and its
 *   integer result is returned unchanged. The matched caller, in LEVEL_15,
 *   passes the center and the scaled radius of a drawn element and uses the
 *   result as a drawing parameter. The meaning of each result value belongs to
 *   func_07BA90.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x07BA58; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x07BA58 -- the game builds a 16-byte local block: a 12-byte
   record (two floats and an int) copied from the argument, and a float
   stored after it; the block is then handed to the shared code.

   The record copy is one unaligned quadword move (ldl/ldr on the read side,
   sdl/sdr on the write side) plus a word at +8: that is the shape of a
   12-byte aggregate made of two floats and an int. */
typedef struct {
    float f[2];
    int   w;
} Record;

typedef struct {
    Record rec;
    float  v;
} Local;

extern int func_07BA90(Local *block);

int func_07BA58(Record *src, float v)
{
    Local block;

    block.rec = *src;
    block.v = v;
    return func_07BA90(&block);
}
