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
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x000520; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x000520 */
typedef struct {
    float f[4];
    int tag;
} Sample;

typedef union {
    Sample sample;
    int words[5];
} Elem;

extern Elem D_001F5100[1];
extern int func_0004F8(int a0, int a1);

int func_000520(int a0)
{
    Elem e = D_001F5100[a0];

    return func_0004F8(e.words[3], e.words[1]);
}
