/* RAC5 role
 * Symbol: func_10E278
 * Name: GetLevelNameEntry
 * Kind: inferred
 * Subsystem: Text / Level names
 * Confidence: medium
 * Behavior: Returns the text entry of a level number. With the second
 *   argument set, the numbers 15, 21 and 22 are replaced by 4, 7 and 3, and 23
 *   and 24 use two keys of their own. Returns the default entry when the
 *   number is 0, above 11 or has no text.
 * Evidence: func_10E8A8 looks up a text by its key, D_001A8068 holds one key
 *   for each number below 12 and D_001A8100 is the entry for a missing text.
 *   The replaced numbers belong to the Giant Clank and skyboard modules of
 *   those levels. That the texts are level names is an inference from the save
 *   slot code that shows them.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x10E278; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x10E278 */
typedef struct Entry Entry;
extern Entry *D_001A8064;
extern int D_001A8068[];
extern Entry D_001A8100;
extern Entry *func_10E8A8(int);

Entry *func_10E278(unsigned int type, int special)
{
    Entry *result;

    if (type != 0) {
        if (special != 0) {
            switch (type) {
            case 15: type = 4; break;
            case 21: type = 7; break;
            case 22: type = 3; break;
            case 23: return func_10E8A8(0xc4);
            case 24: return func_10E8A8(0xc5);
            }
        }
        if (type < 12) {
            result = func_10E8A8(D_001A8068[type]);
            if (result != &D_001A8100) {
                return result;
            }
        }
    }
    return D_001A8064;
}
