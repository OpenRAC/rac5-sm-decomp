/* RAC5 role
 * Symbol: func_10F3A0
 * Name: GetLevelNameEntry
 * Kind: inferred
 * Subsystem: Text / Level names
 * Confidence: medium
 * Behavior: Returns the text entry of a level number. With the second
 *   argument set, the numbers 15, 21 and 22 are replaced by 4, 7 and 3, and 23
 *   and 24 use two keys of their own. Returns the default entry when the
 *   number is 0, above 11 or has no text.
 * Evidence: func_10F9D0 looks up a text by its key, D_001B5BE8 holds one key
 *   for each number below 12 and D_001B5C80 is the entry for a missing text.
 *   The replaced numbers belong to the Giant Clank and skyboard modules of
 *   those levels. That the texts are level names is an inference from the save
 *   slot code that shows them.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x10F3A0; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x10F3A0 */
typedef struct Entry Entry;
extern Entry *D_001B5BE4;
extern int D_001B5BE8[];
extern Entry D_001B5C80;
extern Entry *func_10F9D0(int);

Entry *func_10F3A0(unsigned int type, int special)
{
    Entry *result;

    if (type != 0) {
        if (special != 0) {
            switch (type) {
            case 15: type = 4; break;
            case 21: type = 7; break;
            case 22: type = 3; break;
            case 23: return func_10F9D0(0xc4);
            case 24: return func_10F9D0(0xc5);
            }
        }
        if (type < 12) {
            result = func_10F9D0(D_001B5BE8[type]);
            if (result != &D_001B5C80) {
                return result;
            }
        }
    }
    return D_001B5BE4;
}
