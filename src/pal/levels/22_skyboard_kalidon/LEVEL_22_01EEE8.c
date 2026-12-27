/* RAC5 role
 * Symbol: func_01EEE8
 * Name: FormatItemText
 * Kind: inferred
 * Subsystem: Text
 * Confidence: medium
 * Behavior: Selects a format string by kind and writes the formatted item
 *   text to the supplied buffer.
 * Evidence: The entry fields feed func_109980 before sprintf. The precise
 *   item type is unknown.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x01EF48
 */

typedef struct {
    char pad0[0x10];
    int f10;
    char pad14[0x1C];
    int f30;
} Entry;

typedef struct {
    char pad0[0xF8];
    int table;
} Owner;

extern Entry *func_01F4A8(int key, int table);
extern void *func_01F508(int slot, int entry, int table);
extern char *func_109980(int id);
extern int sprintf(char *buf, const char *fmt, ...);

void func_01EEE8(Owner *o, char *buf, int key, unsigned int kind, int extra)
{
    Entry *e;
    char *s;

    if (kind < 4) {
        e = func_01F4A8(key, o->table);
        sprintf(buf, func_109980(e->f30));
    } else {
        e = func_01F508(key, 3, o->table);
        switch (kind) {
        case 4:
            s = func_109980(0x17F8);
            sprintf(buf, s, func_109980(e->f10));
            break;
        case 5:
            s = func_109980(0x17F9);
            sprintf(buf, s, func_109980(e->f10));
            break;
        case 6:
            s = func_109980(0x17FA);
            sprintf(buf, s, func_109980(e->f10));
            break;
        case 7:
            s = func_109980(0x17FB);
            sprintf(buf, s, func_109980(e->f10));
            break;
        }
    }
}
