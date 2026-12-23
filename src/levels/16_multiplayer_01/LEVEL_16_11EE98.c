/* RAC5 role
 * Symbol: func_11EE98
 * Name: Menu_FillEffectLabels
 * Kind: descriptive
 * Subsystem: Multiplayer / Menu
 * Confidence: medium
 * Behavior: Fills one menu effect from the slot table at D_002E1654. It
 *   returns 0 when the slot's effect id is zero or 0x9F2. Otherwise it starts
 *   the effect with that id and, when the slot has a first value, sets the
 *   effect's first label and then, when a second value exists, its second
 *   label. Slot 0 looks its texts up by key; every other slot formats the
 *   number its value points to into the slot's own text buffers. Returns 1.
 * Evidence: The body at LEVEL_16:0x11F210 passes this function on as a
 *   callback. func_10F330 is the module's text lookup and sprintf writes the
 *   two 16-byte buffers of a slot. The label kinds 0x102 and 0x103 are not
 *   identified.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x11EE98; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x11EE98 */
typedef struct {
    int effect_id;
    union {
        int key;
        const int *number;
    } value[2];
    char text[2][16];
} Slot;

typedef struct {
    char *text;
    char pad04[4];
    int kind;
    unsigned char enabled;
    char pad0D[0x23];
} Label;

typedef struct {
    char pad00[0x30];
    Label labels[2];
} Entry;

typedef struct {
    char pad00[0x2C];
    Entry *entry;
} Effect;

typedef struct {
    Slot *slots;
} SlotTable;

extern SlotTable D_002E1654;
extern const char D_001D00D8[];

extern int func_0A9290(Effect *effect, unsigned int id, int c, int d, int e, int f, int g, int h, unsigned int color);
extern char *func_10F330(int key);
extern int sprintf(char *out, const char *format, ...);

int func_11EE98(int slot, Effect *effect)
{
    Entry *entry;

    if (D_002E1654.slots[slot].effect_id == 0)
        return 0;
    if (D_002E1654.slots[slot].effect_id == 0x9F2)
        return 0;

    entry = effect->entry;
    func_0A9290(effect, D_002E1654.slots[slot].effect_id, 0, 0, 0, 0, (unsigned int)D_002E1654.slots[slot].effect_id > 0xFFFF, 0, 0xFFFFFFFF);

    if (D_002E1654.slots[slot].value[0].key != 0) {
        entry->labels[0].kind = 0x102;
        if (slot == 0) {
            entry->labels[0].text = func_10F330(D_002E1654.slots[0].value[0].key);
        } else {
            sprintf(D_002E1654.slots[slot].text[0], D_001D00D8, *D_002E1654.slots[slot].value[0].number);
            entry->labels[0].text = D_002E1654.slots[slot].text[0];
        }
        entry->labels[0].enabled = 1;
        if (D_002E1654.slots[slot].value[1].key != 0) {
            entry->labels[1].kind = 0x103;
            if (slot == 0) {
                entry->labels[1].text = func_10F330(D_002E1654.slots[0].value[1].key);
            } else {
                sprintf(D_002E1654.slots[slot].text[1], D_001D00D8, *D_002E1654.slots[slot].value[1].number);
                entry->labels[1].text = D_002E1654.slots[slot].text[1];
            }
            entry->labels[1].enabled = 1;
        }
    }
    return 1;
}
