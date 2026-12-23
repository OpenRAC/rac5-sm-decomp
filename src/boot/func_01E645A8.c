/* RAC5 role
 * Symbol: func_01E645A8
 * Name: StartMultiplayerSave
 * Kind: descriptive
 * Subsystem: Memory card / State
 * Confidence: high
 * Behavior: Copies the options word and two blocks of 84 bytes from the
 *   shared globals into the slot buffer and stores the status and the checksum
 *   of these 172 bytes. Then requests a write that starts with the header and
 *   switches the multiplayer save on.
 * Evidence: MEMCARD_Update__Fv copies the same three parts back after a load
 *   and checks the same checksum. MEMCARD_SetMultiplayerSave__Fb is called
 *   with 1. What the two blocks hold is only inferred from their use there.
 * Scope: SCUS_976.15, BOOT 0x01E645A8, one placement
 */

/* USA boot 0x01E645A8, 532 bytes. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad00[0x1A];
    u8 step;
    u8 operation;
    char pad1C[0x28];
    u16 slot;
    u16 extra_status;
    u32 extra_signature;
} tMemcardRegion;

typedef struct {
    int word[21];
} ExtraBlock;

typedef struct {
    u8 pad00000[0x14324];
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
extern u8 g_PS2_SlotBuffer[];
extern McpGlobals g_McpGlobals;

extern u32 SIG_CalcSignature__FPCci(const u8 *data, int size);
extern void MEMCARD_SetMultiplayerSave__Fb(int enabled);

void func_01E645A8(void)
{
    ExtraSave *extra = (ExtraSave *)g_PS2_SlotBuffer;

    extra->options = g_McpGlobals.options;
    extra->records = g_McpGlobals.records;
    extra->profile = g_McpGlobals.profile;
    memcard_region.extra_status = 1;
    memcard_region.extra_signature = SIG_CalcSignature__FPCci((const u8 *)extra, 0xAC);
    memcard_region.step = 11;
    memcard_region.operation = 2;
    MEMCARD_SetMultiplayerSave__Fb(1);
}
