/* RAC5 role
 * Symbol: func_01E644E8
 * Name: StartSaveToSlot
 * Kind: descriptive
 * Subsystem: Memory card / State
 * Confidence: high
 * Behavior: Copies the current save image from the shared globals into the
 *   slot buffer, marks the slot as used, stores the checksum of the copy, and
 *   selects the slot. Then requests a write that starts with the header and
 *   switches the multiplayer save off.
 * Evidence: SIG_CalcSignature__FPCci signs the 0x13F60 bytes at
 *   g_PS2_SlotBuffer, func_01E62780 selects the slot, and the operation and
 *   step bytes of memcard_region are the ones MEMCARD_Update__Fv acts on.
 *   MEMCARD_ProcessClientRequests__Fv calls it with a slot below 4.
 * Scope: SCUS_976.15, BOOT 0x01E644E8, one placement
 */

/* USA boot 0x01E644E8, 188 bytes. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    char pad00[0x1A];
    u8 step;
    u8 operation;
    char pad1C[0x28];
    u16 slot;
    u16 extra_status;
    u32 extra_signature;
    int pad4C;
    u8 slot_status[4];
    u32 slot_signature[4];
} tMemcardRegion;

typedef struct {
    u128 quad[0x13F60 / 16];
} SaveSlot;

typedef struct {
    u8 pad00000[0x3C0];
    SaveSlot save;
} McpGlobals;

extern tMemcardRegion memcard_region;
extern u8 g_PS2_SlotBuffer[];
extern McpGlobals g_McpGlobals;

extern u32 SIG_CalcSignature__FPCci(const u8 *data, int size);
extern void func_01E62780(int slot);
extern void MEMCARD_SetMultiplayerSave__Fb(int enabled);

void func_01E644E8(unsigned int slot)
{
    *(SaveSlot *)g_PS2_SlotBuffer = g_McpGlobals.save;
    memcard_region.slot_status[slot] = 1;
    memcard_region.slot_signature[slot] = SIG_CalcSignature__FPCci(g_PS2_SlotBuffer, 0x13F60);
    memcard_region.slot = slot;
    func_01E62780(slot);
    memcard_region.step = 11;
    memcard_region.operation = 2;
    MEMCARD_SetMultiplayerSave__Fb(0);
}
