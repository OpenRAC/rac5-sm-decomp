/* RAC5 role
 * Symbol: func_07EB48
 * Name: DrawQueuedModels
 * Kind: descriptive
 * Subsystem: Graphics / Model queue
 * Confidence: high
 * Behavior: Does nothing when the queue count is zero. Otherwise it sets a
 *   fixed render state, draws each queued entry with a scale of one over the
 *   length of the entry's projected vector times one hundredth of the asset's
 *   scale, and restores the render state. At the end it clears the queue count
 *   and sets the companion word D_0020EA54 to all ones.
 * Evidence: D_0020E7E8 bounds the loop over the twelve-byte records at
 *   D_00255AD8, and func_0853D8 receives each record's projection, asset,
 *   flags and computed factor. func_0A1E90 and func_0A21E8 are the bodies
 *   named SYSTEM_SetDepthTestMode and SYSTEM_SetDepthWrite. The meaning of
 *   D_0020EA54 is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x07EB48; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x07EB48 */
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
extern unsigned int D_0020E7E8;
extern unsigned int D_0020EA54;
extern struct DrawEntry D_00255AD8[];

extern void func_0A0800(int, int);
extern void func_0A0808(int, int);
extern void func_0A0810(int, int);
extern void func_0A0690(int);
extern void func_0A0928(int, int, int);
extern void func_0A0948(int, int, int, int, int);
extern void func_0A22D8(int);
extern void func_0A1E90(int, int);
extern void func_0A21E8(int);
extern int func_0A06D8(int);
extern void func_0A06B0(int);
extern void func_0853D8(struct Projection *, struct DrawAsset *, int, float);
extern void func_0A0790(int);
extern void func_0A0938(void);
extern void func_0A0940(int);
extern void func_0A55D8(int);
extern void func_0A0818(void);
extern float sqrtf(float);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(
    struct DisplayList *, unsigned long, unsigned long);
extern void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int);
extern void LoadIdentity__Q34scee3Psp3Gumv(void);

void func_07EB48(void)
{
    unsigned int i;
    struct DrawEntry *entry;
    int saved;

    if (D_0020E7E8 == 0)
        return;

    func_0A0800(1, 1);
    i = 0;
    func_0A0808(0, 1);
    func_0A0810(0, 0);
    func_0A0690(9);
    func_0A0690(4);
    func_0A0690(0);
    func_0A0928(6, 0, 255);
    func_0A0948(0, 2, 3, 0, 0);
    func_0A0800(1, 1);
    func_0A0808(0, 1);
    func_0A0810(0, 0);
    func_0A0690(9);
    func_0A0690(4);
    func_0A0690(0);
    func_0A0928(6, 0, 255);
    func_0A0948(0, 2, 3, 0, 0);
    func_0A22D8(0);
    func_0A1E90(1, 2);
    func_0A21E8(0);
    saved = func_0A06D8(7) != 0;
    func_0A06B0(7);

    for (entry = D_00255AD8; i < D_0020E7E8; ++i, ++entry) {
        struct Projection *p = entry->projection;
        float length = sqrtf(p->x * p->x + p->y * p->y + p->z * p->z);
        float factor = 1.0f / (entry->asset->size->scale * 0.01f * length);
        func_0853D8(entry->projection, entry->asset, entry->flags, factor);
    }

    func_0A21E8(1);
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.current, 0, 0);
    if (saved)
        func_0A0690(7);
    func_0A0790(0xff7f7f7f);
    func_0A06B0(4);
    func_0A0690(9);
    func_0A06B0(10);
    ((void (*)(int))func_0A0938)(6);
    func_0A0940(0);
    func_0A55D8(255);
    ((void (*)(int, int, int, int))func_0A0818)(0, 0, 1, 0);
    MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(3);
    LoadIdentity__Q34scee3Psp3Gumv();
    ((void (*)(int))func_0A0938)(6);
    D_0020E7E8 = 0;
    D_0020EA54 = 0xffffffffu;
}
