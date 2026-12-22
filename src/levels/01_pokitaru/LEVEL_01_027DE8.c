/* RAC5 role
 * Symbol: func_027DE8
 * Name: SetRowSlotValue
 * Kind: descriptive
 * Subsystem: Progress / Keyed slots
 * Confidence: medium
 * Behavior: Works on one of 100 rows of four slots in the global state
 *   record. It writes the value byte of the slot that holds the given key, or
 *   else puts key and value into the last free slot seen, where a key of 0
 *   means free. Returns 1 when a slot was written and 0 when the row number is
 *   too large or the row is full.
 * Evidence: LEVEL_01 0x027EB8 reads the same slots at offset 0xCC0 of the
 *   record behind D_001F3FAC and returns the value byte of a key. The callers
 *   pass a global number as row and a field of a finished object as key, so
 *   the rows are probably levels; this is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x027DE8; 11 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x027DE8 */
typedef struct {
    int key;
    unsigned char value;
} Slot;

typedef struct {
    Slot slots[4];
} Row;

typedef struct {
    char pad_000[0xCC0];
    Row rows[100];
} State;

typedef struct {
    State *state;
} StateRef;

extern StateRef D_001F3FAC;

int func_027DE8(unsigned int index, int key, int value)
{
    int ok = 0;

    if (index < 100) {
        int found = -1;
        int empty = -1;
        unsigned int i;

        for (i = 0; i < 4; i++) {
            if (D_001F3FAC.state->rows[index].slots[i].key == key) {
                found = i;
                break;
            }
            if (D_001F3FAC.state->rows[index].slots[i].key == 0)
                empty = i;
        }
        if (found >= 0) {
            D_001F3FAC.state->rows[index].slots[found].value = value;
            ok = 1;
        } else if (empty >= 0) {
            D_001F3FAC.state->rows[index].slots[empty].key = key;
            D_001F3FAC.state->rows[index].slots[empty].value = value;
            ok = 1;
        }
    }
    return ok;
}
