/* RAC5 role
 * Symbol: func_0747F0
 * Name: SetupTrackRequest
 * Kind: descriptive
 * Subsystem: Animation / Track requests
 * Confidence: medium
 * Behavior: Clears the request's state fields and fills it for one of five
 *   modes. Modes 0 to 3 select a fixed track table and pack one or two fixed
 *   track keys; mode 4 takes the table and the key indices from the arguments
 *   and fails when the table is null. Returns 0 for a mode above 4 or a
 *   missing table, otherwise 1.
 * Evidence: The keys combine entries of D_00283C80 in the upper half with
 *   constant bits in the lower half, and the tables are D_001FE4E8, D_001FE508
 *   and D_001FE528. The meaning of the constant bits is not known, and the
 *   animation subject is inferred from the callers that initialize object
 *   state blocks.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0747F0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0747F0 */
typedef struct {
    const void *table;
    int f_04;
    int f_08;
    int f_0C;
    int f_10;
    int f_14;
    int f_18;
    unsigned int key_1C;
    unsigned int key_20;
    unsigned char b_24;
} Request;

extern unsigned int D_00283C80[];
extern const char D_001FE4E8[];
extern const char D_001FE508[];
extern const char D_001FE528[];

int func_0747F0(Request *r, int mode, int first, int second, const void *table)
{
    if (mode >= 5) {
        return 0;
    }
    r->f_14 = 0;
    r->f_0C = 0;
    r->b_24 = 0;
    r->f_04 = 0;
    r->f_08 = 0;
    r->f_18 = 0;
    switch (mode) {
    case 0:
        r->table = D_001FE4E8;
        r->key_1C = (D_00283C80[0x42] << 16) | 0xC00070C5;
        r->key_20 = (D_00283C80[0x43] << 16) | 0xC00070C5;
        break;
    case 1:
        r->table = D_001FE508;
        r->key_1C = (D_00283C80[0x44] << 16) | 0xC00070C5;
        r->key_20 = (D_00283C80[0x45] << 16) | 0xC00070C5;
        break;
    case 2:
    case 3:
        r->table = D_001FE528;
        r->key_1C = (D_00283C80[0x13] << 16) | 0x500030C5;
        r->key_20 = 0;
        break;
    case 4:
        if (table == 0) {
            return 0;
        }
        r->table = table;
        r->key_1C = (D_00283C80[first] << 16) | 0xC00030C5;
        if (second != 0) {
            r->key_20 = (D_00283C80[second] << 16) | 0xC00030C5;
        } else {
            r->key_20 = 0;
        }
        break;
    }
    return 1;
}
