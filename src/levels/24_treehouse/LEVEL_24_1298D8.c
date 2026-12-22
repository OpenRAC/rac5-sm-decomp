/* RAC5 role
 * Symbol: func_1298D8
 * Name: OpenPackedResourceSlot
 * Kind: descriptive
 * Subsystem: Resource loading / Packed files
 * Confidence: medium
 * Behavior: Prepares one of six slots to load a packed resource file into a
 *   buffer. Pauses ATRAC playback and waits for the disc, then rejects an
 *   invalid slot, a null or unaligned buffer and a slot in state 6. Clears the
 *   slot, stores the buffer, reads and checks the first 0x800 bytes of the
 *   named file, and sets the slot to state 1. Returns 1 on success and 0
 *   otherwise.
 * Evidence: func_1276C8 opens the path, reads the header into the slot's
 *   record and validates it. func_129858 clears the 0x824-byte record and
 *   func_09CE68 binds the buffer to the handle in D_0035A4C0. The buffer must
 *   be aligned to 16 bytes. The transfer of the remaining data happens
 *   elsewhere, and the meaning of state 6 is not established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x1298D8; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x1298D8 */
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
    unsigned char *buffer;
    int field810;
    int field814;
    int state;
    int field81c;
    int field820;
} Record;

typedef char RecordSizeCheck[sizeof(Record) == 0x824 ? 1 : -1];

extern Record D_0035A4D8[];
extern int D_0035A4C0[];

extern int SND_PauseAndSyncATRAC__Fi(int channel);
extern int snd_StreamSafeCheckCDIdle(int wait);
extern int func_129858(unsigned int index);
extern int func_09CE68(int index, int value);
extern int func_1276C8(Owner *owner, Entry *entry, unsigned int size, int key);

int func_1298D8(int index, const char *path, void *buffer)
{

    SND_PauseAndSyncATRAC__Fi(-1);
    snd_StreamSafeCheckCDIdle(1);
    if ((unsigned int)index >= 6)
        return 0;
    if (buffer == 0)
        return 0;

    if (D_0035A4D8[index].state == 6 || ((unsigned int)buffer & 15) != 0)
        return 0;

    func_129858(index);
    D_0035A4D8[index].buffer = buffer;
    D_0035A4D8[index].state = 0;
    D_0035A4D8[index].field810 = 0;
    D_0035A4D8[index].field814 = 0;
    func_09CE68(D_0035A4C0[index], (int)buffer);
    if (!func_1276C8(&D_0035A4D8[index].owner, &D_0035A4D8[index].entry,
                     0x800, (int)path))
        return 0;
    D_0035A4D8[index].state = 1;
    return 1;
}
