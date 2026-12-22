/* RAC5 role
 * Symbol: func_12FCE0
 * Name: GetLevelNameEntry
 * Kind: inferred
 * Subsystem: Text / Level names
 * Confidence: medium
 * Behavior: Returns the text entry of a level number. With the second
 *   argument set, the numbers 15, 21 and 22 are replaced by 4, 7 and 3, and 23
 *   and 24 use two keys of their own. Returns the default entry when the
 *   number is 0, above 11 or has no text.
 * Evidence: func_130310 looks up a text by its key, D_0020FBB8 holds one key
 *   for each number below 12 and D_0020FC50 is the entry for a missing text.
 *   The replaced numbers belong to the Giant Clank and skyboard modules of
 *   those levels. That the texts are level names is an inference from the save
 *   slot code that shows them.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x12FCE0; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x12FCE0 */
typedef struct Entry Entry;
extern Entry *D_0020FBB4;
extern int D_0020FBB8[];
extern Entry D_0020FC50;
extern Entry *func_130310(int);

Entry *func_12FCE0(unsigned int type, int special)
{
    Entry *result;

    if (type != 0) {
        if (special != 0) {
            switch (type) {
            case 15: type = 4; break;
            case 21: type = 7; break;
            case 22: type = 3; break;
            case 23: return func_130310(0xc4);
            case 24: return func_130310(0xc5);
            }
        }
        if (type < 12) {
            result = func_130310(D_0020FBB8[type]);
            if (result != &D_0020FC50) {
                return result;
            }
        }
    }
    return D_0020FBB4;
}
