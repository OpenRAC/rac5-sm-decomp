/* RAC5 role
 * Symbol: func_071740
 * Name: DrawQueuedModels
 * Kind: descriptive
 * Subsystem: Graphics / Model queue
 * Confidence: high
 * Behavior: Does nothing when the queue count is zero. Otherwise it sets a
 *   fixed render state, draws each queued entry with a scale of one over the
 *   length of the entry's projected vector times one hundredth of the asset's
 *   scale, and restores the render state. At the end it clears the queue count
 *   and sets the companion word D_00155754 to all ones.
 * Evidence: D_001554E8 bounds the loop over the twelve-byte records at
 *   D_00190850, and func_076998 receives each record's projection, asset,
 *   flags and computed factor. func_090720 and func_090A78 are the bodies
 *   named SYSTEM_SetDepthTestMode and SYSTEM_SetDepthWrite. The meaning of
 *   D_00155754 is not established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x071740; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x071740 */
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
extern unsigned int D_001554E8;
extern unsigned int D_00155754;
extern struct DrawEntry D_00190850[];

extern void func_08F0F8(int, int);
extern void func_08F100(int, int);
extern void func_08F108(int, int);
extern void func_08EF88(int);
extern void func_08F220(int, int, int);
extern void func_08F240(int, int, int, int, int);
extern void func_090B68(int);
extern void func_090720(int, int);
extern void func_090A78(int);
extern int func_08EFD0(int);
extern void func_08EFA8(int);
extern void func_076998(struct Projection *, struct DrawAsset *, int, float);
extern void func_08F088(int);
extern void func_08F230(void);
extern void func_08F238(int);
extern void func_093E68(int);
extern void func_08F110(void);
extern float sqrtf(float);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(
    struct DisplayList *, unsigned long, unsigned long);
extern void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int);
extern void LoadIdentity__Q34scee3Psp3Gumv(void);

void func_071740(void)
{
    unsigned int i;
    struct DrawEntry *entry;
    int saved;

    if (D_001554E8 == 0)
        return;

    func_08F0F8(1, 1);
    i = 0;
    func_08F100(0, 1);
    func_08F108(0, 0);
    func_08EF88(9);
    func_08EF88(4);
    func_08EF88(0);
    func_08F220(6, 0, 255);
    func_08F240(0, 2, 3, 0, 0);
    func_08F0F8(1, 1);
    func_08F100(0, 1);
    func_08F108(0, 0);
    func_08EF88(9);
    func_08EF88(4);
    func_08EF88(0);
    func_08F220(6, 0, 255);
    func_08F240(0, 2, 3, 0, 0);
    func_090B68(0);
    func_090720(1, 2);
    func_090A78(0);
    saved = func_08EFD0(7) != 0;
    func_08EFA8(7);

    for (entry = D_00190850; i < D_001554E8; ++i, ++entry) {
        struct Projection *p = entry->projection;
        float length = sqrtf(p->x * p->x + p->y * p->y + p->z * p->z);
        float factor = 1.0f / (entry->asset->size->scale * 0.01f * length);
        func_076998(entry->projection, entry->asset, entry->flags, factor);
    }

    func_090A78(1);
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.current, 0, 0);
    if (saved)
        func_08EF88(7);
    func_08F088(0xff7f7f7f);
    func_08EFA8(4);
    func_08EF88(9);
    func_08EFA8(10);
    ((void (*)(int))func_08F230)(6);
    func_08F238(0);
    func_093E68(255);
    ((void (*)(int, int, int, int))func_08F110)(0, 0, 1, 0);
    MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(3);
    LoadIdentity__Q34scee3Psp3Gumv();
    ((void (*)(int))func_08F230)(6);
    D_001554E8 = 0;
    D_00155754 = 0xffffffffu;
}
