/* RAC5 role
 * Symbol: MEMCARD_Update__Fv
 * Name: MEMCARD_Update
 * Kind: recovered
 * Subsystem: Memory card / State
 * Confidence: high
 * Behavior: Runs once per frame for the memory card layer. First handles new
 *   client requests; while a card command is running it only polls for its
 *   completion. Otherwise it acts on the current state: idle countdown, card
 *   check, format check, open, read, write, close, format, delete and
 *   free-space results. It updates the status byte and the client's flag word,
 *   verifies the checksum of each loaded save block before copying it into the
 *   game globals, chooses the next state, and turns a negative card result
 *   into an error state.
 * Evidence: The boot symbol table names this address. sceMcSync and
 *   sceMcConvertError are the card library calls,
 *   MEMCARD_ProcessClientRequests__Fv and MC_SetError__Fi belong to the same
 *   layer, func_01E62F28 starts a state, and SIG_CalcSignature__FPCci checks
 *   g_PS2_SlotBuffer. The meaning of the single bits in the client's flag word
 *   was read from their use only.
 * Scope: SCUS_976.15, BOOT 0x01E63728, one placement
 */

/* USA boot 0x01E63728, 3456 bytes. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    int pad00;
    int request;
    char pad08[0x8C];
    int flags;
    char pad98[0x0C];
    int free_space;
    int needed_space;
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
    u8 operation_started;
    u8 pad22[2];
    int type;
    int free_clusters;
    int formatted;
    int last_type;
    int needed;
    int pad38;
    int version;
    int size;
    u16 slot;
    u16 extra_status;
    u32 extra_signature;
    int pad4C;
    u8 slot_status[4];
    u32 slot_signature[4];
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

typedef struct {
    u128 quad[0x13F60 / 16];
} SaveSlot;

typedef struct {
    int word[21];
} ExtraBlock;

typedef struct {
    u8 pad00000[0x3C0];
    SaveSlot save;
    int pad14320;
    ExtraBlock records;
    u8 pad14378[0x5A4];
    ExtraBlock profile;
    u8 pad14970[0x630];
    int options;
} McpGlobals;

typedef struct {
    ExtraBlock records;
    ExtraBlock profile;
    int options;
} ExtraSave;

extern tMemcardRegion memcard_region;
extern tMemcardClientRef memcard_unk1EDC7B8;
extern int D_01EDC7B0;
extern CardEntry D_01F28180[];
extern u32 MEMCARD_sg_SaveDataSize;
extern u32 MEMCARD_sg_SaveIconDataSize;
extern u32 MEMCARD_sg_SaveSysDataSize;
extern u8 g_PS2_SlotBuffer[];
extern McpGlobals g_McpGlobals;

extern void MEMCARD_ProcessClientRequests__Fv(void);
extern int MEMCARD_SetErrorIfWeStartedOperationFlow__Fv(void);
extern u8 MEMCARD_GetWriteHeaderOnlyModeStatus__Fv(void);
extern int func_01E62F28(int state);
extern int MC_SetError__Fi(int error);
extern int sceMcSync(int mode, int *command, int *result);
extern int sceMcConvertError(int command, int result);
extern u32 SIG_CalcSignature__FPCci(const u8 *data, int size);
extern void func_01E62780(int slot);
extern void func_01E636E0(void);
extern void func_01E644A8(void);

#define CLIENT memcard_unk1EDC7B8.client

static inline void SetFlag(tMEMCARD_CMD *client, int mask, int on)
{
    client->flags = on ? client->flags | mask : client->flags & ~mask;
}

static inline void SetFormatted(void)
{
    SetFlag(CLIENT, 0x8000, memcard_region.formatted == 0);
}

void MEMCARD_Update__Fv(void)
{
    int command;

    MEMCARD_ProcessClientRequests__Fv();
    if (memcard_region.pending) {
        if (sceMcSync(1, &command, &memcard_region.result) != 0)
            memcard_region.pending = 0;
    } else {
        switch (memcard_region.state) {
        case 22:
            memcard_region.busy = 0;
            if (((CLIENT->flags >> 4) & 1) == 0) {
                memcard_region.status = 0;
                if (func_01E62F28(0))
                    memcard_region.error = 0;
            }
            break;
        case 21:
            memcard_region.busy = 0;
            memcard_region.status = 0;
            func_01E62F28(0);
            break;
        case 0:
            if (memcard_region.operation != 0 || ++memcard_region.idle_ticks >= 15) {
                if (func_01E62F28(1))
                    memcard_region.idle_ticks = 0;
            } else {
                memcard_region.busy = 0;
            }
            break;
        case 1:
            if (memcard_region.result == 0) {
                memcard_region.retries = 0;
                SetFormatted();
                if (memcard_region.type == 2 || memcard_region.operation == 0) {
                    if (memcard_region.status == 0) {
                        memcard_region.busy = 1;
                        func_01E62F28(13);
                    } else {
                        func_01E62F28(memcard_region.operation);
                    }
                } else {
                    MC_SetError__Fi(1);
                }
            } else if (memcard_region.result == -1) {
                memcard_region.retries = 0;
                SetFormatted();
                CLIENT->flags &= ~4;
                CLIENT->flags |= 0x2000;
                CLIENT->flags &= ~0x40;
                CLIENT->flags &= ~0x4000;
                CLIENT->flags &= ~2;
                CLIENT->free_space = memcard_region.free_clusters << 10;
                memcard_region.status = 0;
                if (memcard_region.last_type == 2) {
                    func_01E62F28(21);
                } else {
                    memcard_region.busy = 1;
                    func_01E62F28(13);
                }
                memcard_region.last_type = memcard_region.type;
            } else if (memcard_region.result == -2) {
                memcard_region.retries = 0;
                SetFormatted();
                CLIENT->flags &= ~4;
                CLIENT->flags |= 0x2000;
                CLIENT->flags |= 0x40;
                CLIENT->flags &= ~0x4000;
                CLIENT->flags &= ~2;
                CLIENT->free_space = memcard_region.free_clusters << 10;
                memcard_region.status = 5;
                if (memcard_region.last_type == 2)
                    func_01E62F28(21);
                else if (memcard_region.operation == 0)
                    func_01E62F28(0);
                else
                    MC_SetError__Fi(1);
                memcard_region.last_type = memcard_region.type;
            } else if (memcard_region.result == -5) {
                memcard_region.retries = 0;
                CLIENT->flags &= ~0x8000;
                CLIENT->flags |= 4;
                CLIENT->flags |= 0x40;
                CLIENT->flags &= ~0x4000;
                CLIENT->flags &= ~2;
                CLIENT->free_space = 0;
                memcard_region.status = 0;
                if (MEMCARD_SetErrorIfWeStartedOperationFlow__Fv() == 0) {
                    if (memcard_region.last_type != 0)
                        func_01E62F28(21);
                    else if (memcard_region.operation == 0)
                        func_01E62F28(0);
                    else
                        MC_SetError__Fi(1);
                }
                memcard_region.last_type = memcard_region.type;
            } else if (memcard_region.result < -10) {
                memcard_region.retries = 0;
                CLIENT->flags &= ~0x8000;
                CLIENT->flags |= 4;
                CLIENT->flags &= ~0x40;
                CLIENT->flags &= ~0x4000;
                CLIENT->flags &= ~2;
                CLIENT->free_space = 0;
                memcard_region.status = 0;
                if (MEMCARD_SetErrorIfWeStartedOperationFlow__Fv() == 0) {
                    if (memcard_region.last_type != 0) {
                        memcard_region.last_type = 0;
                        func_01E62F28(21);
                    } else if (memcard_region.operation == 0) {
                        func_01E62F28(0);
                    } else {
                        MC_SetError__Fi(1);
                    }
                }
            } else {
                if (++memcard_region.retries < 6)
                    func_01E62F28(1);
                else
                    MC_SetError__Fi(sceMcConvertError(1, memcard_region.result));
            }
            break;
        case 13:
            if (memcard_region.result == D_01EDC7B0 && D_01F28180[2].size == 0x4FEC0
                && D_01F28180[3].size == MEMCARD_sg_SaveIconDataSize
                && D_01F28180[4].size == MEMCARD_sg_SaveSysDataSize) {
                memcard_region.step = 2;
                memcard_region.save_status = memcard_region.result;
                func_01E62F28(2);
            } else {
                if (memcard_region.result == -4) {
                    memcard_region.save_status = 0;
                    func_01E62F28(18);
                } else if (memcard_region.result >= 0) {
                    CLIENT->flags |= 0x40;
                    CLIENT->flags |= 2;
                    func_01E62780(-1);
                    memcard_region.status = 2;
                    memcard_region.save_status = memcard_region.result;
                    if (memcard_region.operation == 0)
                        func_01E62F28(0);
                    else if (memcard_region.operation == 15)
                        func_01E62F28(memcard_region.operation);
                    else
                        MC_SetError__Fi(1);
                } else {
                    memcard_region.status = 2;
                    memcard_region.save_status = 0xFF;
                    MC_SetError__Fi(sceMcConvertError(13, memcard_region.result));
                }
            }
            break;
        case 11:
            if (memcard_region.result == 0) {
                memcard_region.step = 20;
                func_01E62F28(2);
            } else {
                MC_SetError__Fi(sceMcConvertError(11, memcard_region.result));
            }
            break;
        case 2:
            if (memcard_region.result >= 0) {
                memcard_region.file = memcard_region.result;
                if (memcard_region.step == 11 || (memcard_region.step >= 20 && memcard_region.step <= 22))
                    func_01E62F28(6);
                else if (memcard_region.step == 2)
                    func_01E62F28(5);
                else
                    func_01E62F28(4);
            } else {
                memcard_region.file = -1;
                MC_SetError__Fi(sceMcConvertError(2, memcard_region.result));
            }
            break;
        case 4:
            if (memcard_region.step >= 12 && memcard_region.step <= 17)
                func_01E62F28(6);
            else if (memcard_region.step >= 3 && memcard_region.step <= 8)
                func_01E62F28(5);
            break;
        case 6:
            if (memcard_region.result >= 0) {
                if (memcard_region.step == 11 && MEMCARD_GetWriteHeaderOnlyModeStatus__Fv() == 0) {
                    if (memcard_region.multiplayer)
                        memcard_region.step = 17;
                    else
                        memcard_region.step = memcard_region.slot + 12;
                    func_01E62F28(4);
                } else {
                    func_01E62F28(3);
                }
            } else {
                memcard_region.file = -1;
                MC_SetError__Fi(sceMcConvertError(6, memcard_region.result));
            }
            break;
        case 5:
            if (memcard_region.result >= 0) {
                func_01E62F28(3);
            } else {
                memcard_region.file = -1;
                MC_SetError__Fi(sceMcConvertError(5, memcard_region.result));
            }
            break;
        case 3:
            if (memcard_region.result == 0) {
                memcard_region.file = -1;
                if (memcard_region.step >= 20 && memcard_region.step <= 21) {
                    memcard_region.step++;
                    func_01E62F28(2);
                } else if (memcard_region.step == 2) {
                    CLIENT->flags |= 0x40;
                    if (memcard_region.version == 1 && memcard_region.size == 0x13F60) {
                        int damaged;
                        int i;

                        memcard_region.status = 1;
                        memcard_region.step = 0;
                        func_01E62F28(memcard_region.operation);
                        damaged = 0;
                        for (i = 0; i < 4; i++) {
                            if (memcard_region.slot_status[i] == 0xFF)
                                damaged = 1;
                        }
                        if (damaged) {
                            CLIENT->flags |= 2;
                            func_01E62780(-1);
                            memcard_region.status = 2;
                        }
                        CLIENT->flags |= 0x4000;
                    } else {
                        CLIENT->flags |= 2;
                        func_01E62780(-1);
                        memcard_region.status = 2;
                        if (memcard_region.operation == 0 || memcard_region.operation == 15)
                            func_01E62F28(memcard_region.operation);
                        else
                            MC_SetError__Fi(1);
                    }
                } else {
                    if (memcard_region.step >= 3 && memcard_region.step <= 6) {
                        int slot = memcard_region.step - 3;

                        if (memcard_region.slot_signature[slot] != SIG_CalcSignature__FPCci(g_PS2_SlotBuffer, 0x13F60)) {
                            memcard_region.slot_status[slot] = 0xFF;
                            CLIENT->flags |= 2;
                            func_01E62780(-1);
                            memcard_region.status = 2;
                        } else {
                            memcard_region.slot = slot;
                            func_01E62780(slot);
                            g_McpGlobals.save = *(SaveSlot *)g_PS2_SlotBuffer;
                        }
                    } else if (memcard_region.step == 8) {
                        ExtraSave *extra = (ExtraSave *)g_PS2_SlotBuffer;

                        if (memcard_region.extra_signature != SIG_CalcSignature__FPCci((const u8 *)extra, 0xAC)) {
                            memcard_region.extra_status = 0xFF;
                        } else {
                            g_McpGlobals.options = extra->options;
                            g_McpGlobals.records = extra->records;
                            g_McpGlobals.profile = extra->profile;
                        }
                    }
                    memcard_region.step = 0;
                    func_01E62F28(0);
                }
            } else {
                memcard_region.file = -1;
                MC_SetError__Fi(sceMcConvertError(3, memcard_region.result));
            }
            break;
        case 15:
            if (memcard_region.result == 0) {
                memcard_region.status = 0;
                CLIENT->flags &= ~2;
                CLIENT->flags &= ~0x4000;
                CLIENT->flags &= ~0x40;
                func_01E62F28(0);
            } else {
                MC_SetError__Fi(sceMcConvertError(15, memcard_region.result));
            }
            break;
        case 16:
            if (memcard_region.result == 0) {
                memcard_region.status = 0;
                func_01E636E0();
                func_01E62F28(0);
            } else {
                MC_SetError__Fi(sceMcConvertError(16, memcard_region.result));
            }
            break;
        case 17:
            if (memcard_region.result == 0) {
                memcard_region.status = 0;
                func_01E636E0();
                func_01E62F28(0);
            } else {
                MC_SetError__Fi(sceMcConvertError(17, memcard_region.result));
            }
            break;
        case 18:
            if (memcard_region.result >= 0) {
                int needed = memcard_region.result == 0;

                needed += 3;
                needed += (MEMCARD_sg_SaveDataSize + 0x3FF) >> 10;
                needed += (MEMCARD_sg_SaveIconDataSize + 0x3FF) >> 10;
                needed += (MEMCARD_sg_SaveSysDataSize + 0x3FF) >> 10;
                memcard_region.needed = needed;
                CLIENT->needed_space = memcard_region.needed;
                CLIENT->free_space = memcard_region.free_clusters;
                CLIENT->flags |= 0x40;
                if (memcard_region.needed > memcard_region.free_clusters)
                    memcard_region.status = 4;
                else
                    memcard_region.status = 3;
                if (memcard_region.operation == 0)
                    func_01E62F28(0);
                else if (memcard_region.operation == 11)
                    func_01E62F28(memcard_region.operation);
                else
                    MC_SetError__Fi(1);
            } else {
                MC_SetError__Fi(sceMcConvertError(18, memcard_region.result));
            }
            break;
        }
    }
    func_01E644A8();
}
