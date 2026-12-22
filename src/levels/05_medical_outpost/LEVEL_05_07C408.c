/* RAC5 role
 * Symbol: func_07C408
 * Name: DrawQueuedModels
 * Kind: descriptive
 * Subsystem: Graphics / Model queue
 * Confidence: high
 * Behavior: Does nothing when the queue count is zero. Otherwise it sets a
 *   fixed render state, draws each queued entry with a scale of one over the
 *   length of the entry's projected vector times one hundredth of the asset's
 *   scale, and restores the render state. At the end it clears the queue count
 *   and sets the companion word D_001E5754 to all ones.
 * Evidence: D_001E54E8 bounds the loop over the twelve-byte records at
 *   D_00226B18, and func_082ED8 receives each record's projection, asset,
 *   flags and computed factor. func_0A06D0 and func_0A0A28 are the bodies
 *   named SYSTEM_SetDepthTestMode and SYSTEM_SetDepthWrite. The meaning of
 *   D_001E5754 is not established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x07C408; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x07C408 */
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
extern unsigned int D_001E54E8;
extern unsigned int D_001E5754;
extern struct DrawEntry D_00226B18[];

extern void func_09F038(int, int);
extern void func_09F040(int, int);
extern void func_09F048(int, int);
extern void func_09EEC0(int);
extern void func_09F160(int, int, int);
extern void func_09F188(int, int, int, int, int);
extern void func_0A0B18(int);
extern void func_0A06D0(int, int);
extern void func_0A0A28(int);
extern int func_09EF08(int);
extern void func_09EEE0(int);
extern void func_082ED8(struct Projection *, struct DrawAsset *, int, float);
extern void func_09EFC0(int);
extern void func_09F178(int);
extern void func_09F180(int);
extern void func_0A3E18(int);
extern void func_09F050(int, int, int, int);
extern float sqrtf(float);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(
    struct DisplayList *, unsigned long, unsigned long);
extern void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int);
extern void LoadIdentity__Q34scee3Psp3Gumv(void);

void func_07C408(void)
{
    unsigned int i;
    struct DrawEntry *entry;
    int saved;

    if (D_001E54E8 == 0)
        return;

    func_09F038(1, 1);
    i = 0;
    func_09F040(0, 1);
    func_09F048(0, 0);
    func_09EEC0(9);
    func_09EEC0(4);
    func_09EEC0(0);
    func_09F160(6, 0, 255);
    func_09F188(0, 2, 3, 0, 0);
    func_09F038(1, 1);
    func_09F040(0, 1);
    func_09F048(0, 0);
    func_09EEC0(9);
    func_09EEC0(4);
    func_09EEC0(0);
    func_09F160(6, 0, 255);
    func_09F188(0, 2, 3, 0, 0);
    func_0A0B18(0);
    func_0A06D0(1, 2);
    func_0A0A28(0);
    saved = func_09EF08(7) != 0;
    func_09EEE0(7);

    for (entry = D_00226B18; i < D_001E54E8; ++i, ++entry) {
        struct Projection *p = entry->projection;
        float length = sqrtf(p->x * p->x + p->y * p->y + p->z * p->z);
        float factor = 1.0f / (entry->asset->size->scale * 0.01f * length);
        func_082ED8(entry->projection, entry->asset, entry->flags, factor);
    }

    func_0A0A28(1);
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.current, 0, 0);
    if (saved)
        func_09EEC0(7);
    func_09EFC0(0xff7f7f7f);
    func_09EEE0(4);
    func_09EEC0(9);
    func_09EEE0(10);
    func_09F178(6);
    func_09F180(0);
    func_0A3E18(255);
    func_09F050(0, 0, 1, 0);
    MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(3);
    LoadIdentity__Q34scee3Psp3Gumv();
    func_09F178(6);
    D_001E54E8 = 0;
    D_001E5754 = 0xffffffffu;
}
