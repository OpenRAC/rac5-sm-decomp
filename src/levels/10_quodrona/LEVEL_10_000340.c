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
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x000340; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x000340 */
typedef struct {
    float weight;
    int a;
    int b;
    int c;
    int d;
} Row;

extern Row D_00214480[];

int func_000318(int first, int second);

int func_000340(int index)
{
    Row row = D_00214480[index];

    return func_000318(row.c, row.a);
}
