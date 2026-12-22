/* RAC5 role
 * Symbol: func_109350
 * Name: GetLevelNameEntry
 * Kind: inferred
 * Subsystem: Text / Level names
 * Confidence: medium
 * Behavior: Returns the text entry of a level number. With the second
 *   argument set, the numbers 15, 21 and 22 are replaced by 4, 7 and 3, and 23
 *   and 24 use two keys of their own. Returns the default entry when the
 *   number is 0, above 11 or has no text.
 * Evidence: func_109980 looks up a text by its key, D_00165F38 holds one key
 *   for each number below 12 and D_00165FD0 is the entry for a missing text.
 *   The replaced numbers belong to the Giant Clank and skyboard modules of
 *   those levels. That the texts are level names is an inference from the save
 *   slot code that shows them.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x109350; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x109350 */
typedef struct Entry Entry;
extern Entry *D_00165F34;
extern int D_00165F38[];
extern Entry D_00165FD0;
extern Entry *func_109980(int);

Entry *func_109350(unsigned int type, int special)
{
    Entry *result;

    if (type != 0) {
        if (special != 0) {
            switch (type) {
            case 15: type = 4; break;
            case 21: type = 7; break;
            case 22: type = 3; break;
            case 23: return func_109980(0xc4);
            case 24: return func_109980(0xc5);
            }
        }
        if (type < 12) {
            result = func_109980(D_00165F38[type]);
            if (result != &D_00165FD0) {
                return result;
            }
        }
    }
    return D_00165F34;
}
