/* USA boot. With the pinned GNU route, linked 180 of 188 bytes.
   First difference +0x0, 47 differing words.
   Match the two quadword stores and the shared save-buffer address setup. */
/* Prepare the memory-card save buffer, update slot metadata and select its request. */
typedef unsigned int SaveQuadword __attribute__((mode(TI)));
typedef struct {
    SaveQuadword first;
    SaveQuadword second;
} SavePair;

typedef struct {
    unsigned char prefix[0x1A];
    unsigned char request;
    unsigned char phase;
    unsigned char middle[0x44 - 0x1C];
    unsigned short selected;
    unsigned char gap[0x50 - 0x46];
    unsigned char slot_valid[4];
    unsigned int signature[4];
} CardState;

extern const struct {
    unsigned char header[0x3C0];
    SavePair profile[0x13F60 / sizeof(SavePair)];
} saved_profile_base;
extern SavePair memory_card_save_buffer[0x13F60 / sizeof(SavePair)];
extern CardState memcard_region;
extern unsigned int SIG_CalcSignature__FPCci(const char *buf, int size);
extern void memcard_select_slot_01E62780(int slot);
extern void MEMCARD_SetMultiplayerSave__Fb(int multiplayer);

void func_1E644E8(int slot) {
    const SavePair *src = saved_profile_base.profile;
    const SavePair *end = saved_profile_base.profile + 0x13F60 / sizeof(SavePair);
    SavePair *dst = memory_card_save_buffer;
    do {
        SaveQuadword first = src->first;
        SaveQuadword second = src->second;
        dst->first = first;
        dst->second = second;
        ++src;
        ++dst;
    } while (src != end);
    memcard_region.slot_valid[slot] = 1;
    memcard_region.signature[slot] = SIG_CalcSignature__FPCci((const char *)memory_card_save_buffer, 0x13F60);
    memcard_region.selected = slot;
    memcard_select_slot_01E62780(slot);
    memcard_region.phase = 2;
    memcard_region.request = 11;
    MEMCARD_SetMultiplayerSave__Fb(0);
}
