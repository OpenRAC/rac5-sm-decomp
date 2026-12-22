/* RAC5 role
 * Symbol: func_000340
 * Name: IsLevelRecordUnlocked
 * Kind: inferred
 * Subsystem: Save data / Unlock bits
 * Confidence: medium
 * Behavior: Copies one 20-byte record of a table and returns the unlock bit
 *   named by two of its words. func_000318 receives the fourth word as byte
 *   index and the second word as bit number.
 * Evidence: func_000318 returns 1 for index 0 and else one bit of the bytes
 *   at 0x859 of the save record. The slot menu shows another text when the
 *   result is 0. What the records of the table stand for is not established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x000340; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x000340 */
typedef struct {
    int a;
    int b;
    int c;
    int d;
    int e;
} Entry;

extern Entry D_001B3900[];

extern int func_000318(int a, int b);

int func_000340(int index)
{
    Entry local = D_001B3900[index];

    return func_000318(local.d, local.b);
}
