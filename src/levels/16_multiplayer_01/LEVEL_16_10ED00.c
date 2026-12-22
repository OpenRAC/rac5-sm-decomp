/* RAC5 role
 * Symbol: func_10ED00
 * Name: GetLevelNameEntry
 * Kind: inferred
 * Subsystem: Text / Level names
 * Confidence: medium
 * Behavior: Returns the text entry of a level number. With the second
 *   argument set, the numbers 15, 21 and 22 are replaced by 4, 7 and 3, and 23
 *   and 24 use two keys of their own. Returns the default entry when the
 *   number is 0, above 11 or has no text.
 * Evidence: func_10F330 looks up a text by its key, D_001B4A68 holds one key
 *   for each number below 12 and D_001B4B00 is the entry for a missing text.
 *   The replaced numbers belong to the Giant Clank and skyboard modules of
 *   those levels. That the texts are level names is an inference from the save
 *   slot code that shows them.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x10ED00; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x10ED00 */
typedef struct Entry Entry;
extern Entry *D_001B4A64;
extern int D_001B4A68[];
extern Entry D_001B4B00;
extern Entry *func_10F330(int);

Entry *func_10ED00(unsigned int type, int special)
{
    Entry *result;

    if (type != 0) {
        if (special != 0) {
            switch (type) {
            case 15: type = 4; break;
            case 21: type = 7; break;
            case 22: type = 3; break;
            case 23: return func_10F330(0xc4);
            case 24: return func_10F330(0xc5);
            }
        }
        if (type < 12) {
            result = func_10F330(D_001B4A68[type]);
            if (result != &D_001B4B00) {
                return result;
            }
        }
    }
    return D_001B4A64;
}
