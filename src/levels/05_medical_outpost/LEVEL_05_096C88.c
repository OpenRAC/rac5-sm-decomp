/* RAC5 role
 * Symbol: func_096C88
 * Name: SortDrawLayer
 * Kind: descriptive
 * Subsystem: Graphics / Draw list
 * Confidence: medium
 * Behavior: Closes the draw list of one layer. It calls func_096BA0, stores
 *   the number of 20-byte entries that were added, sorts them with qsort and
 *   func_096A58, and fills a table of 33 start indices, one for each value of
 *   the top five key bits and one end mark. Two flags record whether an entry
 *   of the kinds 20 to 23 has a mode, and whether one of them uses a pair of
 *   D_001FF938 outside the two plain settings.
 * Evidence: DRAW_BeginUpdate resets the same D_00286DB8 record and sets
 *   D_002884D8, the entry pointer from which the count is computed. The
 *   callers run this once per frame for layer 0. The meaning of the key bits 6
 *   to 11 and of the two flags is not established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x096C88; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x096C88 */
typedef struct {
    unsigned int key;
    char pad04[0x10];
} Entry;

typedef struct {
    int a;
    int b;
} Pair;

typedef struct {
    char pad0000[0x28];
    Entry *entries;
    int count;
    char pad0030[4];
    short starts[33];
    char pad0076[0x1704 - 0x76];
    unsigned char hasOther;
    unsigned char hasMode;
    char pad1706[6];
} Layer;

extern Layer D_00286DB8[];
extern Entry *D_002884D8[];
extern Pair D_001FF938[];

extern void func_096BA0(int layer);
extern int func_096A58(const void *a, const void *b);
extern void qsort(void *base, int count, int size, int (*compare)(const void *, const void *));

void func_096C88(int layer)
{
    int index;
    int first;
    int slot;
    int kind;
    int mode;
    unsigned int other;
    unsigned int modes;
    unsigned int key;
    unsigned int pair;
    int count;

    func_096BA0(layer);
    D_00286DB8[layer].count = (D_002884D8[layer] - D_00286DB8[layer].entries) + 1;
    qsort(D_00286DB8[layer].entries, D_00286DB8[layer].count, sizeof(Entry), func_096A58);
    count = D_00286DB8[layer].count;
    first = 0;
    other = 0;
    modes = 0;
    slot = 0;
    for (index = 0; first < count; index = first) {
        key = D_00286DB8[layer].entries[index].key;
        kind = key >> 27;
        if ((unsigned int)(kind - 20) < 4) {
            mode = (key >> 10) & 3;
            if (mode != 2) {
                pair = (key >> 6) & 0xF;
                other |= ((unsigned int)(D_001FF938[pair].a - 1) >= 2) | ((unsigned int)D_001FF938[pair].b >= 2);
            }
            modes |= mode;
        }
        while (slot <= kind) {
            D_00286DB8[layer].starts[slot] = first;
            slot++;
        }
        first = index + 1;
    }
    D_00286DB8[layer].hasOther = other != 0;
    D_00286DB8[layer].hasMode = modes != 0;
    while (slot < 33) {
        D_00286DB8[layer].starts[slot] = first;
        slot++;
    }
}
