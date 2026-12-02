/* USA FRONTEND.REL:0x021730, retained C.
 * Representative link under pinned/gnu-ee-trial -O2 -G0, 236/272 bytes, 62 differing words, first difference +0x0.
 * Isolated links reproduced the complete body at 0/21 placements.
 * Reopen: Recover the record-address and base lifetimes through the three local helper calls, then recheck named imports at their original sites and local bindings.
 * No matching credit.
 */
typedef struct {
    int pad00;
    unsigned int flags;
    unsigned int size;
} Entry;

typedef struct {
    int pad00[2];
    int key;
} Owner;

typedef struct {
    Owner owner;
    Entry entry;
    unsigned char pad18[0x80c - 0x18];
    unsigned int size;
    int field810;
    int field814;
    int state;
    unsigned char pad81c[8];
} Record;

extern Record D_001EC1E8[];
extern int D_001EC1D0[];

extern int SND_PauseAndSyncATRAC__Fi(int channel);
extern void snd_StreamSafeCheckCDIdle(int wait);
extern int func_0216B0(unsigned int index);
extern int func_0083F8(int index, int value);
extern int func_01F390(Owner *owner, Entry *entry, unsigned int size, int key);

int func_021730(unsigned int index, int key, unsigned int size)
{
    Record *record;

    SND_PauseAndSyncATRAC__Fi(-1);
    snd_StreamSafeCheckCDIdle(1);
    if (index >= 6 || size == 0)
        return 0;

    record = &D_001EC1E8[index];
    if (record->state == 6 || (size & 15) != 0)
        return 0;

    func_0216B0(index);
    record->size = size;
    record->state = 0;
    record->field810 = 0;
    record->field814 = 0;
    func_0083F8(D_001EC1D0[index], size);
    if (func_01F390(&record->owner, &record->entry, 0x800, key)) {
        record->state = 1;
        return 1;
    }
    return 0;
}
