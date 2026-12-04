/*
 * Pinned route: 1452/1452 bytes, 87 differing words, first difference at +0x40.
 * Revisit the lifetimes of the saved flag values and the final clear stores.
 */
/* Resets the save state while preserving selected flags and the saved tag. */
typedef struct __attribute__((packed)) {
    unsigned char bytes[20];
} SavedTag;

extern unsigned char *D_001FCFAC;

extern void *memset(void *dest, int value, unsigned int size);
extern unsigned int func_026CE8(int index, int mask);
extern void func_026D60(int index, unsigned char set, unsigned char clear);
extern int func_024A88(unsigned int, int, int, int);
extern int func_026D10(int force);
extern void func_027B88(int value);
extern void func_027B70(void);

void func_0283F0(int resetCounter)
{
    SavedTag tag;
    unsigned int flag77 = func_026CE8(0x77, 0xFF);
    unsigned int flag78 = func_026CE8(0x78, 0xFF);
    unsigned int flag79 = func_026CE8(0x79, 0xFF);
    unsigned int flag7A = func_026CE8(0x7A, 0xFF);
    unsigned int flag7B = func_026CE8(0x7B, 0xFF);
    unsigned int flag7C = func_026CE8(0x7C, 0xFF);
    unsigned int flag7D = func_026CE8(0x7D, 0xFF);
    unsigned int flag7E = func_026CE8(0x7E, 0xFF);
    unsigned int flag82 = func_026CE8(0x82, 0xFF);
    unsigned int flag83 = func_026CE8(0x83, 0xFF);
    unsigned int flag84 = func_026CE8(0x84, 0xFF);
    unsigned int flag85 = func_026CE8(0x85, 0xFF);
    unsigned int flag86 = func_026CE8(0x86, 0xFF);
    unsigned int flag87 = func_026CE8(0x87, 0xFF);
    unsigned int flag88 = func_026CE8(0x88, 0xFF);
    unsigned int flag89 = func_026CE8(0x89, 0xFF);
    unsigned int flag9A = func_026CE8(0x9A, 0xFF);
    unsigned int flag9B = func_026CE8(0x9B, 0xFF);
    unsigned int flag9C = func_026CE8(0x9C, 0xFF);
    unsigned int flag8C = func_026CE8(0x8C, 0xFF);
    unsigned int flag8D = func_026CE8(0x8D, 0xFF);
    unsigned int flag8E = func_026CE8(0x8E, 0xFF);
    unsigned int flag8F = func_026CE8(0x8F, 0xFF);
    unsigned int flagB6 = func_026CE8(0xB6, 0xFF);
    int hardMode = func_026CE8(0xA0, 0xFF) != 0;

    tag = *(SavedTag *)(D_001FCFAC + 0x962);
    memset(D_001FCFAC + 0x8C0, 0, 0x400);
    *(SavedTag *)(D_001FCFAC + 0x962) = tag;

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
    func_026D60(0xA0, hardMode, 0xFF);
    memset(D_001FCFAC + 0xCC0, 0, 0xC80);
    memset(D_001FCFAC + 0x1B60, 0, 0x64);
    memset(D_001FCFAC + 0x1BE0, 0, 0x64);

    D_001FCFAC[0x1C60] = 0;
    *(unsigned int *)(D_001FCFAC + 0x1C64) = 0;
    *(unsigned int *)(D_001FCFAC + 0x1372C) = 0;
    *(unsigned int *)(D_001FCFAC + 0x13730) = 0;
    *(unsigned int *)(D_001FCFAC + 0x13734) = 0;
    *(unsigned int *)(D_001FCFAC + 0x13738) = 0;
    *(unsigned int *)(D_001FCFAC + 0x1373C) = 0;
    memset(D_001FCFAC + 0x10520, 0, 0x3200);
    memset(D_001FCFAC + 0x13740, 0, 0x400);
    memset(D_001FCFAC + 0x13B40, 0, 0x400);
    memset(D_001FCFAC + 0xE8, 0, 0x514);

    func_024A88(0x11, 0, -1, 1);
    func_024A88(0x12, 0, -1, 1);
    func_024A88(0x14, 0, -1, 1);
    func_026D10(1);
    if (resetCounter)
        func_027B88(1);
    else
        func_027B70();
    func_026D60(0xB6, flagB6, 0xFF);
}
