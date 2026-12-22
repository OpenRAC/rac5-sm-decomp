/* RAC5 role
 * Symbol: func_07F398
 * Name: DrawQueuedModels
 * Kind: descriptive
 * Subsystem: Graphics / Model queue
 * Confidence: high
 * Behavior: Does nothing when the queue count is zero. Otherwise it sets a
 *   fixed render state, draws each queued entry with a scale of one over the
 *   length of the entry's projected vector times one hundredth of the asset's
 *   scale, and restores the render state. At the end it clears the queue count
 *   and sets the companion word D_001FF3D4 to all ones.
 * Evidence: D_001FF168 bounds the loop over the twelve-byte records at
 *   D_00244058, and func_0858E8 receives each record's projection, asset,
 *   flags and computed factor. func_0A3228 and func_0A3580 are the bodies
 *   named SYSTEM_SetDepthTestMode and SYSTEM_SetDepthWrite. The meaning of
 *   D_001FF3D4 is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x07F398; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x07F398 */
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
extern unsigned int D_001FF168;
extern unsigned int D_001FF3D4;
extern struct DrawEntry D_00244058[];

extern void func_0A1B98(int, int);
extern void func_0A1BA0(int, int);
extern void func_0A1BA8(int, int);
extern void func_0A1A28(int);
extern void func_0A1CC0(int, int, int);
extern void func_0A1CE0(int, int, int, int, int);
extern void func_0A3670(int);
extern void func_0A3228(int, int);
extern void func_0A3580(int);
extern int func_0A1A70(int);
extern void func_0A1A48(int);
extern void func_0858E8(struct Projection *, struct DrawAsset *, int, float);
extern void func_0A1B28(int);
extern void func_0A1CD0(void);
extern void func_0A1CD8(int);
extern void func_0A6970(int);
extern void func_0A1BB0(void);
extern float sqrtf(float);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(
    struct DisplayList *, unsigned long, unsigned long);
extern void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int);
extern void LoadIdentity__Q34scee3Psp3Gumv(void);

void func_07F398(void)
{
    unsigned int i;
    struct DrawEntry *entry;
    int saved;

    if (D_001FF168 == 0)
        return;

    func_0A1B98(1, 1);
    i = 0;
    func_0A1BA0(0, 1);
    func_0A1BA8(0, 0);
    func_0A1A28(9);
    func_0A1A28(4);
    func_0A1A28(0);
    func_0A1CC0(6, 0, 255);
    func_0A1CE0(0, 2, 3, 0, 0);
    func_0A1B98(1, 1);
    func_0A1BA0(0, 1);
    func_0A1BA8(0, 0);
    func_0A1A28(9);
    func_0A1A28(4);
    func_0A1A28(0);
    func_0A1CC0(6, 0, 255);
    func_0A1CE0(0, 2, 3, 0, 0);
    func_0A3670(0);
    func_0A3228(1, 2);
    func_0A3580(0);
    saved = func_0A1A70(7) != 0;
    func_0A1A48(7);

    for (entry = D_00244058; i < D_001FF168; ++i, ++entry) {
        struct Projection *p = entry->projection;
        float length = sqrtf(p->x * p->x + p->y * p->y + p->z * p->z);
        float factor = 1.0f / (entry->asset->size->scale * 0.01f * length);
        func_0858E8(entry->projection, entry->asset, entry->flags, factor);
    }

    func_0A3580(1);
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.current, 0, 0);
    if (saved)
        func_0A1A28(7);
    func_0A1B28(0xff7f7f7f);
    func_0A1A48(4);
    func_0A1A28(9);
    func_0A1A48(10);
    ((void (*)(int))func_0A1CD0)(6);
    func_0A1CD8(0);
    func_0A6970(255);
    ((void (*)(int, int, int, int))func_0A1BB0)(0, 0, 1, 0);
    MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(3);
    LoadIdentity__Q34scee3Psp3Gumv();
    ((void (*)(int))func_0A1CD0)(6);
    D_001FF168 = 0;
    D_001FF3D4 = 0xffffffffu;
}
