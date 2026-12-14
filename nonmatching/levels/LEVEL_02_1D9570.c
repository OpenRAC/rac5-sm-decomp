/* RAC5 role
 * Symbol: func_1D9570
 * Name: FindNextOccupiedSlotValue
 * Kind: descriptive
 * Subsystem: Table traversal
 * Confidence: high
 * Behavior: Scans up to seven slots from the saved cursor. Records each
 *   visited index and advances with wraparound before returning the first
 *   non-null value. Returns null if all seven slots are empty.
 * Evidence: The loop updates previous and next before the result test.
 *   The type of object stored in each slot still needs caller evidence.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1D9570, one isolated link
 */

/* USA LEVEL_02.REL:0x1D9570, 96 bytes. Isolated SN link exact with
 * pinned GNU EE and GNU as, -O2 -G0. A bounded scan advances the cursor
 * and records the previous slot before testing the result.
 * Recheck the slot and object types at the callers before promotion.
 * Provisional witness only. No matching credit.
 */
typedef struct {
    void *value;
    unsigned char pad04[12];
} Entry;

typedef struct {
    Entry entries[7];
    unsigned char next;
    unsigned char previous;
} Table;

typedef struct {
    unsigned char pad00[0x54];
    Table *table;
} Object;

void *func_1D9570(Object *object)
{
    Table *table = object->table;
    void *result = 0;
    unsigned int i;

    for (i = 0; i < 7; i++) {
        result = table->entries[table->next].value;
        table->previous = table->next;
        table->next++;
        table->next = table->next < 7 ? table->next : 0;
        if (result)
            break;
    }
    return result;
}
