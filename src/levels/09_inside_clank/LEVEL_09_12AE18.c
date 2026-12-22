/* RAC5 role
 * Symbol: func_12AE18
 * Name: GetLevelNameEntry
 * Kind: inferred
 * Subsystem: Text / Level names
 * Confidence: medium
 * Behavior: Returns the text entry of a level number. With the second
 *   argument set, the numbers 15, 21 and 22 are replaced by 4, 7 and 3, and 23
 *   and 24 use two keys of their own. Returns the default entry when the
 *   number is 0, above 11 or has no text.
 * Evidence: func_12B448 looks up a text by its key, D_001F0A58 holds one key
 *   for each number below 12 and D_001F0AF0 is the entry for a missing text.
 *   The replaced numbers belong to the Giant Clank and skyboard modules of
 *   those levels. That the texts are level names is an inference from the save
 *   slot code that shows them.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x12AE18; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x12AE18 */
typedef struct Entry Entry;
extern Entry *D_001F0A54;
extern int D_001F0A58[];
extern Entry D_001F0AF0;
extern Entry *func_12B448(int);

Entry *func_12AE18(unsigned int type, int special)
{
    Entry *result;

    if (type != 0) {
        if (special != 0) {
            switch (type) {
            case 15: type = 4; break;
            case 21: type = 7; break;
            case 22: type = 3; break;
            case 23: return func_12B448(0xc4);
            case 24: return func_12B448(0xc5);
            }
        }
        if (type < 12) {
            result = func_12B448(D_001F0A58[type]);
            if (result != &D_001F0AF0) {
                return result;
            }
        }
    }
    return D_001F0A54;
}
