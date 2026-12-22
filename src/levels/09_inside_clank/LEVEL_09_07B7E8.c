/* RAC5 role
 * Symbol: func_07B7E8
 * Name: DrawQueuedModels
 * Kind: descriptive
 * Subsystem: Graphics / Model queue
 * Confidence: high
 * Behavior: Does nothing when the queue count is zero. Otherwise it sets a
 *   fixed render state, draws each queued entry with a scale of one over the
 *   length of the entry's projected vector times one hundredth of the asset's
 *   scale, and restores the render state. At the end it clears the queue count
 *   and sets the companion word D_001E01D4 to all ones.
 * Evidence: D_001DFF68 bounds the loop over the twelve-byte records at
 *   D_002223D8, and func_081F38 receives each record's projection, asset,
 *   flags and computed factor. func_09F3C0 and func_09F718 are the bodies
 *   named SYSTEM_SetDepthTestMode and SYSTEM_SetDepthWrite. The meaning of
 *   D_001E01D4 is not established.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x07B7E8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x07B7E8 */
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
extern unsigned int D_001DFF68;
extern unsigned int D_001E01D4;
extern struct DrawEntry D_002223D8[];

extern void func_09DD30(int, int);
extern void func_09DD38(int, int);
extern void func_09DD40(int, int);
extern void func_09DBC0(int);
extern void func_09DE58(int, int, int);
extern void func_09DE78(int, int, int, int, int);
extern void func_09F808(int);
extern void func_09F3C0(int, int);
extern void func_09F718(int);
extern int func_09DC08(int);
extern void func_09DBE0(int);
extern void func_081F38(struct Projection *, struct DrawAsset *, int, float);
extern void func_09DCC0(int);
extern void func_09DE68(void);
extern void func_09DE70(int);
extern void func_0A2B08(int);
extern void func_09DD48(void);
extern float sqrtf(float);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(
    struct DisplayList *, unsigned long, unsigned long);
extern void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int);
extern void LoadIdentity__Q34scee3Psp3Gumv(void);

void func_07B7E8(void)
{
    unsigned int i;
    struct DrawEntry *entry;
    int saved;

    if (D_001DFF68 == 0)
        return;

    func_09DD30(1, 1);
    i = 0;
    func_09DD38(0, 1);
    func_09DD40(0, 0);
    func_09DBC0(9);
    func_09DBC0(4);
    func_09DBC0(0);
    func_09DE58(6, 0, 255);
    func_09DE78(0, 2, 3, 0, 0);
    func_09DD30(1, 1);
    func_09DD38(0, 1);
    func_09DD40(0, 0);
    func_09DBC0(9);
    func_09DBC0(4);
    func_09DBC0(0);
    func_09DE58(6, 0, 255);
    func_09DE78(0, 2, 3, 0, 0);
    func_09F808(0);
    func_09F3C0(1, 2);
    func_09F718(0);
    saved = func_09DC08(7) != 0;
    func_09DBE0(7);

    for (entry = D_002223D8; i < D_001DFF68; ++i, ++entry) {
        struct Projection *p = entry->projection;
        float length = sqrtf(p->x * p->x + p->y * p->y + p->z * p->z);
        float factor = 1.0f / (entry->asset->size->scale * 0.01f * length);
        func_081F38(entry->projection, entry->asset, entry->flags, factor);
    }

    func_09F718(1);
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.current, 0, 0);
    if (saved)
        func_09DBC0(7);
    func_09DCC0(0xff7f7f7f);
    func_09DBE0(4);
    func_09DBC0(9);
    func_09DBE0(10);
    ((void (*)(int))func_09DE68)(6);
    func_09DE70(0);
    func_0A2B08(255);
    ((void (*)(int, int, int, int))func_09DD48)(0, 0, 1, 0);
    MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(3);
    LoadIdentity__Q34scee3Psp3Gumv();
    ((void (*)(int))func_09DE68)(6);
    D_001DFF68 = 0;
    D_001E01D4 = 0xffffffffu;
}
