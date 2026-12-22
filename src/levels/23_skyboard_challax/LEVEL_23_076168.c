/* RAC5 role
 * Symbol: func_076168
 * Name: DrawQueuedModels
 * Kind: descriptive
 * Subsystem: Graphics / Model queue
 * Confidence: high
 * Behavior: Does nothing when the queue count is zero. Otherwise it sets a
 *   fixed render state, draws each queued entry with a scale of one over the
 *   length of the entry's projected vector times one hundredth of the asset's
 *   scale, and restores the render state. At the end it clears the queue count
 *   and sets the companion word D_001C97D4 to all ones.
 * Evidence: D_001C9568 bounds the loop over the twelve-byte records at
 *   D_0020C0D8, and func_07B440 receives each record's projection, asset,
 *   flags and computed factor. func_098E50 and func_0991A8 are the bodies
 *   named SYSTEM_SetDepthTestMode and SYSTEM_SetDepthWrite. The meaning of
 *   D_001C97D4 is not established.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x076168; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x076168 */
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
extern unsigned int D_001C9568;
extern unsigned int D_001C97D4;
extern struct DrawEntry D_0020C0D8[];

extern void func_0977C0(int, int);
extern void func_0977C8(int, int);
extern void func_0977D0(int, int);
extern void func_097650(int);
extern void func_0978E8(int, int, int);
extern void func_097908(int, int, int, int, int);
extern void func_099298(int);
extern void func_098E50(int, int);
extern void func_0991A8(int);
extern int func_097698(int);
extern void func_097670(int);
extern void func_07B440(struct Projection *, struct DrawAsset *, int, float);
extern void func_097750(int);
extern void func_0978F8(void);
extern void func_097900(int);
extern void func_09C598(int);
extern void func_0977D8(void);
extern float sqrtf(float);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(
    struct DisplayList *, unsigned long, unsigned long);
extern void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int);
extern void LoadIdentity__Q34scee3Psp3Gumv(void);

void func_076168(void)
{
    unsigned int i;
    struct DrawEntry *entry;
    int saved;

    if (D_001C9568 == 0)
        return;

    func_0977C0(1, 1);
    i = 0;
    func_0977C8(0, 1);
    func_0977D0(0, 0);
    func_097650(9);
    func_097650(4);
    func_097650(0);
    func_0978E8(6, 0, 255);
    func_097908(0, 2, 3, 0, 0);
    func_0977C0(1, 1);
    func_0977C8(0, 1);
    func_0977D0(0, 0);
    func_097650(9);
    func_097650(4);
    func_097650(0);
    func_0978E8(6, 0, 255);
    func_097908(0, 2, 3, 0, 0);
    func_099298(0);
    func_098E50(1, 2);
    func_0991A8(0);
    saved = func_097698(7) != 0;
    func_097670(7);

    for (entry = D_0020C0D8; i < D_001C9568; ++i, ++entry) {
        struct Projection *p = entry->projection;
        float length = sqrtf(p->x * p->x + p->y * p->y + p->z * p->z);
        float factor = 1.0f / (entry->asset->size->scale * 0.01f * length);
        func_07B440(entry->projection, entry->asset, entry->flags, factor);
    }

    func_0991A8(1);
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.current, 0, 0);
    if (saved)
        func_097650(7);
    func_097750(0xff7f7f7f);
    func_097670(4);
    func_097650(9);
    func_097670(10);
    ((void (*)(int))func_0978F8)(6);
    func_097900(0);
    func_09C598(255);
    ((void (*)(int, int, int, int))func_0977D8)(0, 0, 1, 0);
    MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(3);
    LoadIdentity__Q34scee3Psp3Gumv();
    ((void (*)(int))func_0978F8)(6);
    D_001C9568 = 0;
    D_001C97D4 = 0xffffffffu;
}
