/* RAC5 role
 * Symbol: func_0283F0
 * Name: ClearProgressForNewRun
 * Kind: inferred
 * Subsystem: Save data / Progress
 * Confidence: medium
 * Behavior: Clears the progress blocks of the save data while keeping 25
 *   selected flags and a 20-byte tag, and sets flag 0x9E. It clears further
 *   tables, seven single values and three slot modes, and then either sets the
 *   run counter to 1 or raises it by one, depending on the argument.
 * Evidence: func_026CE8 and func_026D60 read and write bytes of the flag
 *   table at 0x8C0 of D_001FCFAC. func_024A88 changes the mode of slots 0x11,
 *   0x12 and 0x14, func_027B88 sets the counter and func_027B70 raises it.
 *   That the counter numbers the play-throughs is not confirmed.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0283F0; one complete USA placement
 */

/* LEVEL_10.REL:0x0283F0 */
typedef struct {
    unsigned char bytes[20];
} __attribute__((packed)) SavedTag;

typedef struct {
    char pad_00000[0xE8];
    char block_000E8[0x514];
    char pad_005FC[0x8C0 - 0x5FC];
    union {
        unsigned char bytes[0x400];
        struct {
            char pad_00[0xA2];
            SavedTag tag;
        } fields;
    } flags;
    char block_00CC0[0xC80];
    char pad_01940[0x1B60 - 0x1940];
    char block_01B60[0x64];
    char pad_01BC4[0x1BE0 - 0x1BC4];
    char block_01BE0[0x64];
    char pad_01C44[0x1C60 - 0x1C44];
    unsigned char b_01C60;
    char pad_01C61[3];
    int w_01C64;
    char pad_01C68[0x10520 - 0x1C68];
    char block_10520[0x3200];
    char pad_13720[0x1372C - 0x13720];
    int w_1372C;
    int w_13730;
    int w_13734;
    int w_13738;
    int w_1373C;
    char block_13740[0x400];
    char block_13B40[0x400];
} SaveBlock;

extern struct {
    SaveBlock *block;
} D_001FCFAC;

extern void *memset(void *dest, int value, unsigned int size);
extern int func_026CE8(int index, unsigned char mask);
extern void func_026D60(int index, unsigned char set, unsigned char clear);
extern int func_024A88(unsigned int a, int b, int c, int d);
extern int func_026D10(int force);
extern void func_027B88(int value);
extern void func_027B70(void);

static __inline__ void Clear(void *block, unsigned int size)
{
    memset(block, 0, size);
}

void func_0283F0(int first)
{
    SavedTag tag;
    int flag77 = func_026CE8(0x77, 0xFF);
    int flag78 = func_026CE8(0x78, 0xFF);
    int flag79 = func_026CE8(0x79, 0xFF);
    int flag7A = func_026CE8(0x7A, 0xFF);
    int flag7B = func_026CE8(0x7B, 0xFF);
    int flag7C = func_026CE8(0x7C, 0xFF);
    int flag7D = func_026CE8(0x7D, 0xFF);
    int flag7E = func_026CE8(0x7E, 0xFF);
    int flag82 = func_026CE8(0x82, 0xFF);
    int flag83 = func_026CE8(0x83, 0xFF);
    int flag84 = func_026CE8(0x84, 0xFF);
    int flag85 = func_026CE8(0x85, 0xFF);
    int flag86 = func_026CE8(0x86, 0xFF);
    int flag87 = func_026CE8(0x87, 0xFF);
    int flag88 = func_026CE8(0x88, 0xFF);
    int flag89 = func_026CE8(0x89, 0xFF);
    int flag9A = func_026CE8(0x9A, 0xFF);
    int flag9B = func_026CE8(0x9B, 0xFF);
    int flag9C = func_026CE8(0x9C, 0xFF);
    int flag8C = func_026CE8(0x8C, 0xFF);
    int flag8D = func_026CE8(0x8D, 0xFF);
    int flag8E = func_026CE8(0x8E, 0xFF);
    int flag8F = func_026CE8(0x8F, 0xFF);
    int flagB6 = func_026CE8(0xB6, 0xFF);
    int flagA0 = func_026CE8(0xA0, 0xFF) != 0;

    tag = D_001FCFAC.block->flags.fields.tag;
    Clear(D_001FCFAC.block->flags.bytes, sizeof(D_001FCFAC.block->flags));
    D_001FCFAC.block->flags.fields.tag = tag;

    func_026D60(0x77, flag77, 0xFF);
    func_026D60(0x78, flag78, 0xFF);
    func_026D60(0x79, flag79, 0xFF);
    func_026D60(0x7A, flag7A, 0xFF);
    func_026D60(0x7B, flag7B, 0xFF);
    func_026D60(0x7C, flag7C, 0xFF);
    func_026D60(0x7D, flag7D, 0xFF);
    func_026D60(0x7E, flag7E, 0xFF);
    func_026D60(0x82, flag82, 0xFF);
    func_026D60(0x83, flag83, 0xFF);
    func_026D60(0x84, flag84, 0xFF);
    func_026D60(0x85, flag85, 0xFF);
    func_026D60(0x86, flag86, 0xFF);
    func_026D60(0x87, flag87, 0xFF);
    func_026D60(0x88, flag88, 0xFF);
    func_026D60(0x89, flag89, 0xFF);
    func_026D60(0x9A, flag9A, 0xFF);
    func_026D60(0x9B, flag9B, 0xFF);
    func_026D60(0x9C, flag9C, 0xFF);
    func_026D60(0x8C, flag8C, 0xFF);
    func_026D60(0x8D, flag8D, 0xFF);
    func_026D60(0x8E, flag8E, 0xFF);
    func_026D60(0x8F, flag8F, 0xFF);
    func_026D60(0x9E, 1, 0xFF);
    func_026D60(0xA0, flagA0, 0xFF);

    Clear(D_001FCFAC.block->block_00CC0, sizeof(D_001FCFAC.block->block_00CC0));
    Clear(D_001FCFAC.block->block_01B60, sizeof(D_001FCFAC.block->block_01B60));
    Clear(D_001FCFAC.block->block_01BE0, sizeof(D_001FCFAC.block->block_01BE0));
    D_001FCFAC.block->b_01C60 = 0;
    D_001FCFAC.block->w_01C64 = 0;
    D_001FCFAC.block->w_1372C = 0;
    D_001FCFAC.block->w_13730 = 0;
    D_001FCFAC.block->w_13734 = 0;
    D_001FCFAC.block->w_13738 = 0;
    D_001FCFAC.block->w_1373C = 0;
    Clear(D_001FCFAC.block->block_10520, sizeof(D_001FCFAC.block->block_10520));
    Clear(D_001FCFAC.block->block_13740, sizeof(D_001FCFAC.block->block_13740));
    Clear(D_001FCFAC.block->block_13B40, sizeof(D_001FCFAC.block->block_13B40));
    Clear(D_001FCFAC.block->block_000E8, sizeof(D_001FCFAC.block->block_000E8));

    func_024A88(0x11, 0, -1, 1);
    func_024A88(0x12, 0, -1, 1);
    func_024A88(0x14, 0, -1, 1);
    func_026D10(1);
    if (first)
        func_027B88(1);
    else
        func_027B70();
    func_026D60(0xB6, flagB6, 0xFF);
}
