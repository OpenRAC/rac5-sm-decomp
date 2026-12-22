/* RAC5 role
 * Symbol: func_000A80
 * Name: FindEquippedSet
 * Kind: inferred
 * Subsystem: Player / Equipment sets
 * Confidence: medium
 * Behavior: Returns the common value of the six equipment slots when
 *   func_0006B0 reports one. Otherwise it reads slots 1, 0, 3 and 5 and
 *   returns the index, 8 to 13, of the first record of D_001DE990 whose four
 *   values equal them. It returns 0 when nothing matches.
 * Evidence: func_0002D8 reads one of six slot bytes and func_0006B0 returns
 *   slot 0 only when all six slots agree. The 20-byte records hold four slot
 *   values and one more number that is not used here. That the slots hold
 *   armour pieces is an inference.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x000A80; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x000A80 */
typedef struct {
    unsigned int slots[4];
    float value;
} Rec;

extern Rec D_001DE990[];
extern int func_0006B0(void);
extern unsigned int func_0002D8(int index);

static __inline__ int FindMatchingRecord(int fallback)
{
    unsigned int a = func_0002D8(1);
    unsigned int b = func_0002D8(0);
    unsigned int c = func_0002D8(3);
    unsigned int d = func_0002D8(5);
    unsigned int i;

    for (i = 8; i < 14; i++) {
        if (D_001DE990[i].slots[0] == a && D_001DE990[i].slots[1] == b
            && D_001DE990[i].slots[2] == c && D_001DE990[i].slots[3] == d)
            return i;
    }
    return fallback;
}

int func_000A80(void)
{
    int id = func_0006B0();

    if (id == 0)
        return FindMatchingRecord(id);
    return id;
}
