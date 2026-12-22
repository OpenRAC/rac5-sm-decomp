/* RAC5 role
 * Symbol: func_000520
 * Name: IsLevelRecordUnlocked
 * Kind: inferred
 * Subsystem: Save data / Unlock bits
 * Confidence: medium
 * Behavior: Copies one 20-byte record of a table and returns the unlock bit
 *   named by two of its words. func_0004F8 receives the fourth word as byte
 *   index and the second word as bit number.
 * Evidence: func_0004F8 returns 1 for index 0 and else one bit of the bytes
 *   at 0x859 of the save record. The slot menu shows another text when the
 *   result is 0. What the records of the table stand for is not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x000520; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x000520 */
typedef union {
    float f[5];
    int i[5];
} Element;

extern Element D_220200[];
extern int func_0004F8(int a, int b);

int func_000520(int index)
{
    Element element = D_220200[index];

    return func_0004F8(element.i[3], element.i[1]);
}
