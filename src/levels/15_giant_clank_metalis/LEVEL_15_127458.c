/* RAC5 role
 * Symbol: func_127458
 * Name: RefreshTableRecords
 * Kind: inferred
 * Subsystem: Effects / Record setup
 * Confidence: medium
 * Behavior: For each of three records of the table D_0015D3F8, prepares the
 *   first of its two 48-byte blocks and passes the second one with a shared
 *   key to another setup function.
 * Evidence: func_1268E8 stores an inverse and three scaled differences in
 *   the first block. The key combines the value D_001AFEC0 in its upper half
 *   with the constant 0xA0001044, as the accepted caller also does. What the
 *   records describe is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x127458, LEVEL_21.REL + 0x127458; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x127458 */
typedef struct {
    int key;
    unsigned int flags;
    char pad_08[0x14];
    char block_1C[0x30];
    char block_4C[0x30];
} Record;

extern Record D_0015D3F8[];
extern int D_001AFEC0;

extern void func_1268E8(void *block);
extern void func_13D7D8(void *block, unsigned int key);

void func_127458(void)
{
    int i;
    unsigned int key = (D_001AFEC0 << 16) | 0xA0001044;

    for (i = 0; i < 3; i++) {
        func_1268E8(D_0015D3F8[i].block_1C);
        func_13D7D8(D_0015D3F8[i].block_4C, key);
    }
}
