typedef unsigned int Quadword __attribute__((mode(TI)));

typedef struct {
    unsigned char prefix[26];
    unsigned char substate;
    unsigned char state;
    unsigned char unknown[40];
    unsigned short slot;
    unsigned char slot_metadata[10];
    unsigned char slot_ready[4];
    unsigned int signatures[4];
} MemcardState;

typedef struct {
    Quadword prefix[960 / sizeof(Quadword)];
    Quadword live_data[0x13f60 / sizeof(Quadword)];
} MemcardImage;

extern MemcardImage D_01F4A740;
extern Quadword D_01F28300[];
extern MemcardState memcard_region;
extern unsigned int SIG_CalcSignature__FPCci(const unsigned char *, int);
extern void func_01E62780(int);
extern void MEMCARD_SetMultiplayerSave__Fb(int);

void func_01E644E8(unsigned int slot)
{
    Quadword *src = D_01F4A740.live_data;
    Quadword *dst = D_01F28300;
    Quadword *end = src + 0x13f60 / sizeof(*src);

    do {
        Quadword first = src[0];
        Quadword second = src[1];
        dst[0] = first;
        dst[1] = second;
        src += 2;
        dst += 2;
    } while (src != end);

    memcard_region.slot_ready[slot] = 1;
    memcard_region.signatures[slot] =
        SIG_CalcSignature__FPCci((const unsigned char *)D_01F28300, 0x13f60);
    memcard_region.slot = slot;
    func_01E62780(slot);
    memcard_region.state = 2;
    memcard_region.substate = 11;
    MEMCARD_SetMultiplayerSave__Fb(0);
}

/*
 * USA boot func_01E644E8, 0x01E644E8..0x01E645A4.
 * Copies 0x13F60 bytes from the MCP global image at +960 to the aligned
 * save buffer, signs the copied data, and updates the selected slot and
 * memcard state. The caller bounds the slot below four.
 * Isolated SN link with pinned -quiet -O2 -G0, pinned assembler produces a
 * 188-byte body against 188 retail bytes. First differing word +0x0, 24
 * differing words including excess or missing text.
 * The full-size candidate differs at entry. It uses a folded source
 * displacement and a different quadword scheduling and final state-store
 * order. Retry on evidence for the source image base and the original two-
 * quadword copy idiom.
 */
