/*
 * USA LEVEL_16:0x11EE98. Populates a menu effect slot from the selected entry's list.
 * Pinned GNU EE -O2 -G0 produces a 356-byte body against 384 retail bytes.
 * The first difference is the callee-save store at +0x08. Reopen when the table loads across the two
 * label writes and the entry register lifetimes can be reproduced.
 */

/* Slot zero uses lookup keys. Later slots point to signed numbers. */
typedef union {
    int string_key;
    const int *number;
} SlotLabel;

typedef struct {
    unsigned int effect_id;
    SlotLabel left;
    SlotLabel right;
    char left_text[16];
    char right_text[16];
} EffectSlot;

typedef struct {
    char *text;
    unsigned char pad_04[4];
    int kind;
    unsigned char has_text;
    unsigned char pad_0D[0x23];
} EffectLabel;

typedef struct {
    unsigned char pad_00[0x30];
    EffectLabel left;
    EffectLabel right;
} EffectEntry;

typedef struct {
    unsigned char pad_00[0x2C];
    EffectEntry *next_entry;
} EffectRecord;

/* The selection producer and writer carry the table address as a word. */
extern int D_002E1654;
extern const char D_001D00D8[];

extern int func_0A9290(int effect, int id, int c, int d, int e, int f, int g, int h, int i);
extern char *func_10F330(int key);
extern int sprintf(char *dest, const char *format, ...);

int func_11EE98(int slot, void *effect)
{
    EffectEntry *entry;
    EffectSlot *slots = (EffectSlot *)D_002E1654;
    unsigned int id = slots[slot].effect_id;

    if (id == 0)
        return 0;
    if (id == 0x9F2)
        return 0;

    entry = ((EffectRecord *)effect)->next_entry;
    func_0A9290((int)effect, slots[slot].effect_id, 0, 0, 0, 0, id > 0xFFFF, 0, -1);

    if (((EffectSlot *)D_002E1654)[slot].left.string_key != 0) {
        entry->left.kind = 0x102;
        if (slot == 0) {
            entry->left.text = func_10F330(((EffectSlot *)D_002E1654)[0].left.string_key);
        } else {
            slots = (EffectSlot *)D_002E1654;
            sprintf(slots[slot].left_text, D_001D00D8, *slots[slot].left.number);
            entry->left.text = ((EffectSlot *)D_002E1654)[slot].left_text;
        }
        entry->left.has_text = 1;
    }

    if (((EffectSlot *)D_002E1654)[slot].right.string_key != 0) {
        entry->right.kind = 0x103;
        if (slot == 0) {
            entry->right.text = func_10F330(((EffectSlot *)D_002E1654)[0].right.string_key);
        } else {
            slots = (EffectSlot *)D_002E1654;
            sprintf(slots[slot].right_text, D_001D00D8, *slots[slot].right.number);
            entry->right.text = ((EffectSlot *)D_002E1654)[slot].right_text;
        }
        entry->right.has_text = 1;
    }

    return 1;
}
