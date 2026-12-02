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
    Quadword first;
    Quadword second;
} ImageBlock;

typedef struct {
    ImageBlock prefix[960 / sizeof(ImageBlock)];
    ImageBlock live_data[0x13f60 / sizeof(ImageBlock)];
} MemcardImage;

extern MemcardImage g_McpGlobals;
extern ImageBlock D_01F28300[];
extern MemcardState memcard_region;
extern unsigned int SIG_CalcSignature__FPCci(const unsigned char *, int);
extern void func_01E62780(int);
extern void MEMCARD_SetMultiplayerSave__Fb(int);

void func_01E644E8(unsigned int slot)
{
    ImageBlock *src = g_McpGlobals.live_data;
    ImageBlock *dst = D_01F28300;
    ImageBlock *end = src + 0x13f60 / sizeof(*src);

    do {
        *dst++ = *src++;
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
 * Uses a 32-byte structure assignment for the aligned two-quadword copy.
 * The compiler emits a larger loop, so the scalar-pair form is the stronger
 * measurement.
 * Isolated SN link with pinned -quiet -O2 -G0, pinned assembler produces a
 * 204-byte body against 188 retail bytes. First differing word +0x0, 50
 * differing words including excess or missing text.
 */
