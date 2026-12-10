/* USA LEVEL_01.REL copy of the FRONTEND.REL source src/levels/frontend/FRONTEND_021730.c
   (FRONTEND.REL 0x021730, matched in PR #475), placed at 0x133DD8. Calls and data
   use this module's local addresses. */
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

extern Record D_0038E618[];
extern int D_0038E600[];

extern int SND_PauseAndSyncATRAC__Fi(int channel);
extern int snd_StreamSafeCheckCDIdle(int wait);
extern int func_133D58(unsigned int index);
extern int func_0A35F0(int index, int value);
extern int func_131BC8(Owner *owner, Entry *entry, unsigned int size, int key);

int func_021730(int index, const char *path, void *buffer)
{

    SND_PauseAndSyncATRAC__Fi(-1);
    snd_StreamSafeCheckCDIdle(1);
    if ((unsigned int)index >= 6)
        return 0;
    if (buffer == 0)
        return 0;

    if (D_0038E618[index].state == 6 || ((unsigned int)buffer & 15) != 0)
        return 0;

    func_133D58(index);
    D_0038E618[index].buffer = buffer;
    D_0038E618[index].state = 0;
    D_0038E618[index].field810 = 0;
    D_0038E618[index].field814 = 0;
    func_0A35F0(D_0038E600[index], (int)buffer);
    if (!func_131BC8(&D_0038E618[index].owner, &D_0038E618[index].entry,
                     0x800, (int)path))
        return 0;
    D_0038E618[index].state = 1;
    return 1;
}
