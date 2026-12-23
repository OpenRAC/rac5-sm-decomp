/* RAC5 role
 * Symbol: func_15EF78
 * Name: SetCrateHandle
 * Kind: inferred
 * Subsystem: Multiplayer / Crate controller
 * Confidence: medium
 * Behavior: Looks for the entry of the given object in the table of the
 *   crate controller and stores the given value in the entry's second word. It
 *   does nothing when the controller does not exist or the object has no
 *   entry.
 * Evidence: The function lies next to the MPCrateController class slots of
 *   LEVEL_16. The accepted neighbours at LEVEL_16:0x15D4E8 and
 *   LEVEL_16:0x15D590 append an entry for an object to the table of D_001BF098
 *   and clear the word that is written here. The crate functions call it with
 *   the object and a value taken from the pick-up; the meaning of the value is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x15EF78; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x15EF78 */
typedef struct {
    void *object;
    void *handle;
    char pad08[0x10];
} Entry;

typedef struct {
    Entry entries[64];
    unsigned int count;
} Table;

typedef struct {
    char pad00[0x58];
    Table *table;
} Manager;

extern Manager *D_001BF098;

void func_15EF78(void *object, void *handle)
{
    if (D_001BF098 != 0) {
        Table *table = D_001BF098->table;
        unsigned int i;

        for (i = 0; i < table->count; i++) {
            if (table->entries[i].object == object) {
                table->entries[i].handle = handle;
                break;
            }
        }
    }
}
