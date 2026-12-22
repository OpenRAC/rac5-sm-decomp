/* RAC5 role
 * Symbol: func_085638
 * Name: DrawQueuedModels
 * Kind: descriptive
 * Subsystem: Graphics / Model queue
 * Confidence: high
 * Behavior: Does nothing when the queue count is zero. Otherwise it sets a
 *   fixed render state, draws each queued entry with a scale of one over the
 *   length of the entry's projected vector times one hundredth of the asset's
 *   scale, and restores the render state. At the end it clears the queue count
 *   and sets the companion word D_0020B394 to all ones.
 * Evidence: D_0020B128 bounds the loop over the twelve-byte records at
 *   D_00252168, and func_08BEB0 receives each record's projection, asset,
 *   flags and computed factor. func_0A8A20 and func_0A8D78 are the bodies
 *   named SYSTEM_SetDepthTestMode and SYSTEM_SetDepthWrite. The meaning of
 *   D_0020B394 is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x085638; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x085638 */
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
extern unsigned int D_0020B128;
extern unsigned int D_0020B394;
extern struct DrawEntry D_00252168[];

extern void func_0A7390(int, int);
extern void func_0A7398(int, int);
extern void func_0A73A0(int, int);
extern void func_0A7220(int);
extern void func_0A74B8(int, int, int);
extern void func_0A74D8(int, int, int, int, int);
extern void func_0A8E68(int);
extern void func_0A8A20(int, int);
extern void func_0A8D78(int);
extern int func_0A7268(int);
extern void func_0A7240(int);
extern void func_08BEB0(struct Projection *, struct DrawAsset *, int, float);
extern void func_0A7320(int);
extern void func_0A74C8(void);
extern void func_0A74D0(int);
extern void func_0AC168(int);
extern void func_0A73A8(void);
extern float sqrtf(float);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(
    struct DisplayList *, unsigned long, unsigned long);
extern void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int);
extern void LoadIdentity__Q34scee3Psp3Gumv(void);

void func_085638(void)
{
    unsigned int i;
    struct DrawEntry *entry;
    int saved;

    if (D_0020B128 == 0)
        return;

    func_0A7390(1, 1);
    i = 0;
    func_0A7398(0, 1);
    func_0A73A0(0, 0);
    func_0A7220(9);
    func_0A7220(4);
    func_0A7220(0);
    func_0A74B8(6, 0, 255);
    func_0A74D8(0, 2, 3, 0, 0);
    func_0A7390(1, 1);
    func_0A7398(0, 1);
    func_0A73A0(0, 0);
    func_0A7220(9);
    func_0A7220(4);
    func_0A7220(0);
    func_0A74B8(6, 0, 255);
    func_0A74D8(0, 2, 3, 0, 0);
    func_0A8E68(0);
    func_0A8A20(1, 2);
    func_0A8D78(0);
    saved = func_0A7268(7) != 0;
    func_0A7240(7);

    for (entry = D_00252168; i < D_0020B128; ++i, ++entry) {
        struct Projection *p = entry->projection;
        float length = sqrtf(p->x * p->x + p->y * p->y + p->z * p->z);
        float factor = 1.0f / (entry->asset->size->scale * 0.01f * length);
        func_08BEB0(entry->projection, entry->asset, entry->flags, factor);
    }

    func_0A8D78(1);
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.current, 0, 0);
    if (saved)
        func_0A7220(7);
    func_0A7320(0xff7f7f7f);
    func_0A7240(4);
    func_0A7220(9);
    func_0A7240(10);
    ((void (*)(int))func_0A74C8)(6);
    func_0A74D0(0);
    func_0AC168(255);
    ((void (*)(int, int, int, int))func_0A73A8)(0, 0, 1, 0);
    MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(3);
    LoadIdentity__Q34scee3Psp3Gumv();
    ((void (*)(int))func_0A74C8)(6);
    D_0020B128 = 0;
    D_0020B394 = 0xffffffffu;
}
