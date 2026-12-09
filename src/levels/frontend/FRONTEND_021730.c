/* USA FRONTEND.REL:0x021730, 272-byte body. Exact with gnu-ee-trial, flags -fexceptions -fno-builtin.
 * The stream idle check is declared as returning int; its ignored result in v0 moves the index check to v1 as in retail.
 */
/* FRONTEND:0x021730, 272 bytes. Validate and initialize a stream record. */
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

extern Record D_001EC1E8[];
extern int D_001EC1D0[];

extern int SND_PauseAndSyncATRAC__Fi(int channel);
extern int snd_StreamSafeCheckCDIdle(int wait);
extern int func_0216B0(unsigned int index);
extern int func_0083F8(int index, int value);
extern int func_01F390(Owner *owner, Entry *entry, unsigned int size, int key);

int func_021730(int index, const char *path, void *buffer)
{

    SND_PauseAndSyncATRAC__Fi(-1);
    snd_StreamSafeCheckCDIdle(1);
    if ((unsigned int)index >= 6)
        return 0;
    if (buffer == 0)
        return 0;

    if (D_001EC1E8[index].state == 6 || ((unsigned int)buffer & 15) != 0)
        return 0;

    func_0216B0(index);
    D_001EC1E8[index].buffer = buffer;
    D_001EC1E8[index].state = 0;
    D_001EC1E8[index].field810 = 0;
    D_001EC1E8[index].field814 = 0;
    func_0083F8(D_001EC1D0[index], (int)buffer);
    if (!func_01F390(&D_001EC1E8[index].owner, &D_001EC1E8[index].entry,
                     0x800, (int)path))
        return 0;
    D_001EC1E8[index].state = 1;
    return 1;
}
