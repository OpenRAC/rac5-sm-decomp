/* RAC5 role
 * Symbol: func_063A10
 * Name: DrawQueuedModels
 * Kind: descriptive
 * Subsystem: Graphics / Model queue
 * Confidence: high
 * Behavior: Does nothing when the queue count is zero. Otherwise it sets a
 *   fixed render state, draws each queued entry with a scale of one over the
 *   length of the entry's projected vector times one hundredth of the asset's
 *   scale, and restores the render state. At the end it clears the queue count
 *   and sets the companion word D_0014B054 to all ones.
 * Evidence: D_0014ADE8 bounds the loop over the twelve-byte records at
 *   D_00182CC0, and func_069C60 receives each record's projection, asset,
 *   flags and computed factor. func_082A08 and func_082D60 are the bodies
 *   named SYSTEM_SetDepthTestMode and SYSTEM_SetDepthWrite. The meaning of
 *   D_0014B054 is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x063A10; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_15.REL:0x063A10 */
struct DisplayList;
struct DisplayListDoubleBuffer {
    char pad_00[0x54];
    struct DisplayList *current;
};

struct Projection {
    char pad_00[0x20];
    float x, y, z;
};

struct DrawScale {
    char pad_00[0xc];
    float scale;
};

struct DrawAsset {
    char pad_00[0x1c];
    struct DrawScale *size;
};

struct DrawEntry {
    struct Projection *projection;
    struct DrawAsset *asset;
    int flags;
};

extern struct DisplayListDoubleBuffer db_dlist;
extern unsigned int D_0014ADE8;
extern unsigned int D_0014B054;
extern struct DrawEntry D_00182CC0[];

extern void func_0813E0(int, int);
extern void func_0813E8(int, int);
extern void func_0813F0(int, int);
extern void func_081270(int);
extern void func_081508(int, int, int);
extern void func_081528(int, int, int, int, int);
extern void func_082E50(int);
extern void func_082A08(int, int);
extern void func_082D60(int);
extern int func_0812B8(int);
extern void func_081290(int);
extern void func_069C60(struct Projection *, struct DrawAsset *, int, float);
extern void func_081370(int);
extern void func_081518(void);
extern void func_081520(int);
extern void func_086150(int);
extern void func_0813F8(void);
extern float sqrtf(float);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(
    struct DisplayList *, unsigned long, unsigned long);
extern void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int);
extern void LoadIdentity__Q34scee3Psp3Gumv(void);

void func_063A10(void)
{
    unsigned int i;
    struct DrawEntry *entry;
    int saved;

    if (D_0014ADE8 == 0)
        return;

    func_0813E0(1, 1);
    i = 0;
    func_0813E8(0, 1);
    func_0813F0(0, 0);
    func_081270(9);
    func_081270(4);
    func_081270(0);
    func_081508(6, 0, 255);
    func_081528(0, 2, 3, 0, 0);
    func_0813E0(1, 1);
    func_0813E8(0, 1);
    func_0813F0(0, 0);
    func_081270(9);
    func_081270(4);
    func_081270(0);
    func_081508(6, 0, 255);
    func_081528(0, 2, 3, 0, 0);
    func_082E50(0);
    func_082A08(1, 2);
    func_082D60(0);
    saved = func_0812B8(7) != 0;
    func_081290(7);

    for (entry = D_00182CC0; i < D_0014ADE8; ++i, ++entry) {
        struct Projection *p = entry->projection;
        float length = sqrtf(p->x * p->x + p->y * p->y + p->z * p->z);
        float factor = 1.0f / (entry->asset->size->scale * 0.01f * length);
        func_069C60(entry->projection, entry->asset, entry->flags, factor);
    }

    func_082D60(1);
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.current, 0, 0);
    if (saved)
        func_081270(7);
    func_081370(0xff7f7f7f);
    func_081290(4);
    func_081270(9);
    func_081290(10);
    ((void (*)(int))func_081518)(6);
    func_081520(0);
    func_086150(255);
    ((void (*)(int, int, int, int))func_0813F8)(0, 0, 1, 0);
    MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(3);
    LoadIdentity__Q34scee3Psp3Gumv();
    ((void (*)(int))func_081518)(6);
    D_0014ADE8 = 0;
    D_0014B054 = 0xffffffffu;
}
