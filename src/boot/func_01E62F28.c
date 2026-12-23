/* RAC5 role
 * Symbol: func_01E62F28
 * Name: EnterMemcardState
 * Kind: descriptive
 * Subsystem: Memory card / State
 * Confidence: high
 * Behavior: Enters a memory card state. States 1 to 20 start the matching
 *   card command: card info, open, close, seek, read, write, make directory,
 *   list, delete, format, unformat or free space, with the path, the data and
 *   the size chosen by the current step. State 0 sets the idle delay, state 21
 *   clears the card status, and state 22 reports an error to the client.
 *   Returns 0 when the command does not start, otherwise records the state and
 *   returns 1.
 * Evidence: Each state calls the card library function of that name, such as
 *   sceMcOpen or sceMcGetEntSpace. The path is built at D_01EDC730 from the
 *   save directory name at D_01EDC770, and the buffers are g_PS2_SlotBuffer
 *   and the three save, icon and icon description blocks. The meaning of the
 *   single bits in the flag word of the client is not established.
 * Scope: SCUS_976.15, BOOT 0x01E62F28, one placement
 */

/* USA boot 0x01E62F28, 1852 bytes. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int pad00;
    int request;
    char pad08[0x8C];
    int flags;
    char pad98[0x14];
    int result;
    int last_request;
    char padB4[0x28];
    int slot;
} tMEMCARD_CMD;

typedef struct {
    tMEMCARD_CMD *client;
} tMemcardClientRef;

typedef struct {
    int result;
    int retries;
    int error;
    int error_state;
    int file;
    int busy;
    u8 idle_ticks;
    u8 state;
    u8 step;
    u8 operation;
    u8 pending;
    u8 status;
    u8 save_status;
    u8 multiplayer;
    u8 header_only;
    u8 deleting;
    u8 pad22[2];
    int type;
    int free_clusters;
    int formatted;
    int last_type;
    int needed;
    int pad38;
    u32 header[2];
    u16 slot;
} tMemcardRegion;

typedef struct {
    u8 created[8];
    u8 modified[8];
    u32 size;
    u16 attributes;
    u16 pad16;
    u32 pad18[2];
    char name[32];
} CardEntry;

extern tMemcardRegion memcard_region;
extern tMemcardClientRef memcard_unk1EDC7B8;
extern u8 memcard_opFlowStarted;
extern char D_01EDC730[];
extern const char D_01EDC770[];
extern const char D_01EDC788[];
extern const char D_01EDC790[];
extern const char D_01EDC7A0[];
extern const char *D_01EDC7AC;
extern int D_01EDC7B0;
extern CardEntry D_01F28180[];
extern const char D_01F1BF98[]; /* "/" */
extern u8 g_PS2_SlotBuffer[];
extern u8 *MEMCARD_sg_SaveData;
extern u32 MEMCARD_sg_SaveDataSize;
extern u8 *MEMCARD_sg_SaveIconData;
extern u32 MEMCARD_sg_SaveIconDataSize;
extern u8 *MEMCARD_sg_SaveSysData;
extern u32 MEMCARD_sg_SaveSysDataSize;

extern char *strcpy(char *dst, const char *src);
extern char *strncpy(char *dst, const char *src, u32 size);
extern int sceMcGetInfo(int port, int slot, int *type, int *free_clusters, int *formatted);
extern int sceMcGetDir(int port, int slot, const char *path, int mode, int max_entries, CardEntry *entries);
extern int sceMcMkdir(int port, int slot, const char *path);
extern int sceMcDelete(int port, int slot, const char *path);
extern int sceMcOpen(int port, int slot, const char *path, int mode);
extern int sceMcSeek(int file, int offset, int origin);
extern int sceMcRead(int file, void *data, int size);
extern int sceMcWrite(int file, u8 *data, int size);
extern int sceMcClose(int file);
extern int sceMcFormat(int port, int slot);
extern int sceMcUnformat(int port, int slot);
extern int sceMcGetEntSpace(int port, int slot, const char *path);
extern void MEMCARD_SetHeaderCreationDateDetail__FUi(u32 slot);
extern void func_01E62780(int slot);
extern void func_01E636E0(void);

#define CLIENT memcard_unk1EDC7B8.client

int func_01E62F28(int state)
{
    if (state >= 1 && state <= 20) {
        int result = -1;

        switch (state) {
        case 1:
            result = sceMcGetInfo(0, 0, &memcard_region.type, &memcard_region.free_clusters, &memcard_region.formatted);
            break;
        case 13:
            D_01EDC730[0] = '/';
            strncpy(D_01EDC730 + 1, D_01EDC770, 18);
            D_01EDC730[18] = '/';
            strncpy(D_01EDC730 + 19, D_01EDC788, 2);
            result = sceMcGetDir(0, 0, D_01EDC730, 0, D_01EDC7B0 + 1, D_01F28180);
            break;
        case 11:
            strncpy(D_01EDC730, D_01EDC770, 18);
            result = sceMcMkdir(0, 0, D_01EDC730);
            break;
        case 15:
            D_01EDC730[0] = '/';
            strncpy(D_01EDC730 + 1, D_01EDC770, 18);
            if (memcard_region.save_status > 2) {
                D_01EDC730[18] = '/';
                strncpy(D_01EDC730 + 19, D_01F28180[memcard_region.save_status - 1].name, 32);
                memcard_region.deleting = 1;
            } else {
                memcard_region.deleting = 0;
                func_01E636E0();
            }
            result = sceMcDelete(0, 0, D_01EDC730);
            break;
        case 2:
            if (memcard_region.step >= 10)
                memcard_region.status = 0;
            D_01EDC730[0] = '/';
            strncpy(D_01EDC730 + 1, D_01EDC770, 18);
            D_01EDC730[18] = '/';
            if (memcard_region.step >= 1 && memcard_region.step <= 9) {
                strncpy(D_01EDC730 + 19, D_01EDC770, 18);
                result = sceMcOpen(0, 0, D_01EDC730, 1);
            } else if (memcard_region.step >= 10 && memcard_region.step <= 18) {
                strncpy(D_01EDC730 + 19, D_01EDC770, 18);
                result = sceMcOpen(0, 0, D_01EDC730, 2);
            } else {
                switch (memcard_region.step) {
                case 20:
                    strcpy(D_01EDC730 + 19, D_01EDC7AC);
                    break;
                case 21:
                    strncpy(D_01EDC730 + 19, D_01EDC7A0, 9);
                    break;
                case 22:
                    strncpy(D_01EDC730 + 19, D_01EDC790, 9);
                    break;
                }
                result = sceMcOpen(0, 0, D_01EDC730, 0x202);
            }
            break;
        case 4: {
            int offset;

            if (memcard_region.step == 8 || memcard_region.step == 17) {
                offset = 0x4FE00;
            } else {
                int slot = 0;

                if (memcard_region.step >= 3 && memcard_region.step <= 6)
                    slot = memcard_region.step - 3;
                else if (memcard_region.step >= 12 && memcard_region.step <= 15)
                    slot = memcard_region.step - 12;
                offset = slot * 0x13F60 + 0x80;
            }
            result = sceMcSeek(memcard_region.file, offset, 0);
            break;
        }
        case 6: {
            u8 *data = 0;
            int size = 0;

            if (memcard_region.step == 11) {
                MEMCARD_SetHeaderCreationDateDetail__FUi(memcard_region.slot);
                data = (u8 *)memcard_region.header;
                size = 0x7C;
            } else if (memcard_region.step >= 12 && memcard_region.step <= 15) {
                data = g_PS2_SlotBuffer;
                size = 0x13F60;
            } else if (memcard_region.step == 17) {
                data = g_PS2_SlotBuffer;
                size = 0xAC;
            } else {
                switch (memcard_region.step) {
                case 20:
                    data = MEMCARD_sg_SaveData;
                    size = MEMCARD_sg_SaveDataSize;
                    break;
                case 21:
                    data = MEMCARD_sg_SaveIconData;
                    size = MEMCARD_sg_SaveIconDataSize;
                    break;
                case 22:
                    data = MEMCARD_sg_SaveSysData;
                    size = MEMCARD_sg_SaveSysDataSize;
                    break;
                }
            }
            result = sceMcWrite(memcard_region.file, data, size);
            break;
        }
        case 5: {
            u8 *data = 0;
            int size = 0;

            if (memcard_region.step == 2) {
                data = (u8 *)memcard_region.header;
                size = 0x7C;
            } else if (memcard_region.step >= 3 && memcard_region.step <= 6) {
                data = g_PS2_SlotBuffer;
                size = 0x13F60;
            } else if (memcard_region.step == 8) {
                data = g_PS2_SlotBuffer;
                size = 0xAC;
            }
            result = sceMcRead(memcard_region.file, data, size);
            break;
        }
        case 3:
            result = sceMcClose(memcard_region.file);
            if (memcard_region.step == 22 || (memcard_region.step >= 1 && memcard_region.step <= 9))
                func_01E636E0();
            break;
        case 16:
            result = sceMcFormat(0, 0);
            break;
        case 17:
            result = sceMcUnformat(0, 0);
            break;
        case 18:
            result = sceMcGetEntSpace(0, 0, D_01F1BF98);
            break;
        }
        if (result != 0)
            return 0;
        memcard_region.pending = 1;
    } else {
        switch (state) {
        case 0:
            memcard_opFlowStarted = 0;
            if (memcard_region.state == 1)
                memcard_region.idle_ticks = 0;
            else
                memcard_region.idle_ticks = 15;
            break;
        case 22:
            memcard_opFlowStarted = 0;
            func_01E636E0();
            CLIENT->flags |= 0x10;
            CLIENT->result = -1;
            if (CLIENT->last_request == 1 && CLIENT->slot != -1) {
                CLIENT->flags |= 0x20000;
                func_01E62780(-1);
            } else {
                CLIENT->flags |= 0x40000;
                func_01E62780(-1);
            }
            break;
        case 21:
            func_01E636E0();
            memcard_region.save_status = 0;
            memcard_region.status = 0;
            CLIENT->flags |= 8;
            if (CLIENT->slot != -1) {
                CLIENT->flags |= 0x10000;
                func_01E62780(-1);
            }
            break;
        }
    }
    if (memcard_region.state != state)
        memcard_region.state = state;
    return 1;
}
