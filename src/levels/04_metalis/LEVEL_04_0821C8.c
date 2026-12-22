/* RAC5 role
 * Symbol: func_0821C8
 * Name: DrawQueuedModels
 * Kind: descriptive
 * Subsystem: Graphics / Model queue
 * Confidence: high
 * Behavior: Does nothing when the queue count is zero. Otherwise it sets a
 *   fixed render state, draws each queued entry with a scale of one over the
 *   length of the entry's projected vector times one hundredth of the asset's
 *   scale, and restores the render state. At the end it clears the queue count
 *   and sets the companion word D_0020F894 to all ones.
 * Evidence: D_0020F628 bounds the loop over the twelve-byte records at
 *   D_00255468, and func_088818 receives each record's projection, asset,
 *   flags and computed factor. func_0A7320 and func_0A7678 are the bodies
 *   named SYSTEM_SetDepthTestMode and SYSTEM_SetDepthWrite. The meaning of
 *   D_0020F894 is not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0821C8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0821C8 */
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
extern unsigned int D_0020F628;
extern unsigned int D_0020F894;
extern struct DrawEntry D_00255468[];

extern void func_0A5C90(int, int);
extern void func_0A5C98(int, int);
extern void func_0A5CA0(int, int);
extern void func_0A5B20(int);
extern void func_0A5DB8(int, int, int);
extern void func_0A5DD8(int, int, int, int, int);
extern void func_0A7768(int);
extern void func_0A7320(int, int);
extern void func_0A7678(int);
extern int func_0A5B68(int);
extern void func_0A5B40(int);
extern void func_088818(struct Projection *, struct DrawAsset *, int, float);
extern void func_0A5C20(int);
extern void func_0A5DC8(void);
extern void func_0A5DD0(int);
extern void func_0AAA68(int);
extern void func_0A5CA8(void);
extern float sqrtf(float);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(
    struct DisplayList *, unsigned long, unsigned long);
extern void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int);
extern void LoadIdentity__Q34scee3Psp3Gumv(void);

void func_0821C8(void)
{
    unsigned int i;
    struct DrawEntry *entry;
    int saved;

    if (D_0020F628 == 0)
        return;

    func_0A5C90(1, 1);
    i = 0;
    func_0A5C98(0, 1);
    func_0A5CA0(0, 0);
    func_0A5B20(9);
    func_0A5B20(4);
    func_0A5B20(0);
    func_0A5DB8(6, 0, 255);
    func_0A5DD8(0, 2, 3, 0, 0);
    func_0A5C90(1, 1);
    func_0A5C98(0, 1);
    func_0A5CA0(0, 0);
    func_0A5B20(9);
    func_0A5B20(4);
    func_0A5B20(0);
    func_0A5DB8(6, 0, 255);
    func_0A5DD8(0, 2, 3, 0, 0);
    func_0A7768(0);
    func_0A7320(1, 2);
    func_0A7678(0);
    saved = func_0A5B68(7) != 0;
    func_0A5B40(7);

    for (entry = D_00255468; i < D_0020F628; ++i, ++entry) {
        struct Projection *p = entry->projection;
        float length = sqrtf(p->x * p->x + p->y * p->y + p->z * p->z);
        float factor = 1.0f / (entry->asset->size->scale * 0.01f * length);
        func_088818(entry->projection, entry->asset, entry->flags, factor);
    }

    func_0A7678(1);
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.current, 0, 0);
    if (saved)
        func_0A5B20(7);
    func_0A5C20(0xff7f7f7f);
    func_0A5B40(4);
    func_0A5B20(9);
    func_0A5B40(10);
    ((void (*)(int))func_0A5DC8)(6);
    func_0A5DD0(0);
    func_0AAA68(255);
    ((void (*)(int, int, int, int))func_0A5CA8)(0, 0, 1, 0);
    MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(3);
    LoadIdentity__Q34scee3Psp3Gumv();
    ((void (*)(int))func_0A5DC8)(6);
    D_0020F628 = 0;
    D_0020F894 = 0xffffffffu;
}
