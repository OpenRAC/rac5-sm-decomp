/* USA LEVEL_17.REL copy of the FRONTEND.REL source src/levels/frontend/FRONTEND_021730.c
   (FRONTEND.REL 0x021730, matched in PR #475), placed at 0x1100C0. Calls and data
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

extern Record D_002CD7B8[];
extern int D_002CD7A0[];

extern int SND_PauseAndSyncATRAC__Fi(int channel);
extern int snd_StreamSafeCheckCDIdle(int wait);
extern int func_110040(unsigned int index);
extern int func_091C58(int index, int value);
extern int func_10DFC0(Owner *owner, Entry *entry, unsigned int size, int key);

int func_021730(int index, const char *path, void *buffer)
{

    SND_PauseAndSyncATRAC__Fi(-1);
    snd_StreamSafeCheckCDIdle(1);
    if ((unsigned int)index >= 6)
        return 0;
    if (buffer == 0)
        return 0;

    if (D_002CD7B8[index].state == 6 || ((unsigned int)buffer & 15) != 0)
        return 0;

    func_110040(index);
    D_002CD7B8[index].buffer = buffer;
    D_002CD7B8[index].state = 0;
    D_002CD7B8[index].field810 = 0;
    D_002CD7B8[index].field814 = 0;
    func_091C58(D_002CD7A0[index], (int)buffer);
    if (!func_10DFC0(&D_002CD7B8[index].owner, &D_002CD7B8[index].entry,
                     0x800, (int)path))
        return 0;
    D_002CD7B8[index].state = 1;
    return 1;
}
