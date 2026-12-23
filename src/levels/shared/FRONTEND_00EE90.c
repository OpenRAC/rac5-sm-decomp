/* RAC5 role
 * Symbol: func_00EE90
 * Name: DrawSpriteStub
 * Kind: inferred
 * Subsystem: Graphics / Sprites
 * Confidence: medium
 * Behavior: Does nothing and returns 0. The parameters are the packet
 *   stream, the texture, a format, a vertex count, a position, two scales, a
 *   cosine, a sine and a blend amount.
 * Evidence: The two functions that draw an item of a sprite bank call two
 *   copies of this empty function with these eleven values for part types that
 *   need no drawing on this console. Only the first argument is stored, in a
 *   local that is never read.
 * Scope: SCUS_976.15, FRONTEND.REL + 0x00EE90, FRONTEND.REL + 0x00EEA8,
 *   LEVEL_01.REL + 0x0AD580 and 39 more placements of this source; 42 complete
 *   USA placements share this behavior
 */

/* FRONTEND.REL:0x00EE90 */
int func_00EE90(unsigned int *volatile stream /* FAKEMATCH: nothing else writes this argument; volatile only makes the compiler store it in the frame, where nobody reads it; without it the code is 12 bytes shorter */, unsigned int *texture, unsigned int format, unsigned int count, int x, int y, int scale_x, int scale_y, int cosine, int sine, int amount)
{
    return 0;
}
