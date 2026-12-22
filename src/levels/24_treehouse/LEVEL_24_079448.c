/* RAC5 role
 * Symbol: func_079448
 * Name: DrawQueuedModels
 * Kind: descriptive
 * Subsystem: Graphics / Model queue
 * Confidence: high
 * Behavior: Does nothing when the queue count is zero. Otherwise it sets a
 *   fixed render state, draws each queued entry with a scale of one over the
 *   length of the entry's projected vector times one hundredth of the asset's
 *   scale, and restores the render state. At the end it clears the queue count
 *   and sets the companion word D_001C7054 to all ones.
 * Evidence: D_001C6DE8 bounds the loop over the twelve-byte records at
 *   D_00206B58, and func_07E820 receives each record's projection, asset,
 *   flags and computed factor. func_09B988 and func_09BCE0 are the bodies
 *   named SYSTEM_SetDepthTestMode and SYSTEM_SetDepthWrite. The meaning of
 *   D_001C7054 is not established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x079448; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x079448 */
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
extern unsigned int D_001C6DE8;
extern unsigned int D_001C7054;
extern struct DrawEntry D_00206B58[];

extern void func_09A2F8(int, int);
extern void func_09A300(int, int);
extern void func_09A308(int, int);
extern void func_09A188(int);
extern void func_09A420(int, int, int);
extern void func_09A440(int, int, int, int, int);
extern void func_09BDD0(int);
extern void func_09B988(int, int);
extern void func_09BCE0(int);
extern int func_09A1D0(int);
extern void func_09A1A8(int);
extern void func_07E820(struct Projection *, struct DrawAsset *, int, float);
extern void func_09A288(int);
extern void func_09A430(void);
extern void func_09A438(int);
extern void func_09F0D0(int);
extern void func_09A310(void);
extern float sqrtf(float);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(
    struct DisplayList *, unsigned long, unsigned long);
extern void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int);
extern void LoadIdentity__Q34scee3Psp3Gumv(void);

void func_079448(void)
{
    unsigned int i;
    struct DrawEntry *entry;
    int saved;

    if (D_001C6DE8 == 0)
        return;

    func_09A2F8(1, 1);
    i = 0;
    func_09A300(0, 1);
    func_09A308(0, 0);
    func_09A188(9);
    func_09A188(4);
    func_09A188(0);
    func_09A420(6, 0, 255);
    func_09A440(0, 2, 3, 0, 0);
    func_09A2F8(1, 1);
    func_09A300(0, 1);
    func_09A308(0, 0);
    func_09A188(9);
    func_09A188(4);
    func_09A188(0);
    func_09A420(6, 0, 255);
    func_09A440(0, 2, 3, 0, 0);
    func_09BDD0(0);
    func_09B988(1, 2);
    func_09BCE0(0);
    saved = func_09A1D0(7) != 0;
    func_09A1A8(7);

    for (entry = D_00206B58; i < D_001C6DE8; ++i, ++entry) {
        struct Projection *p = entry->projection;
        float length = sqrtf(p->x * p->x + p->y * p->y + p->z * p->z);
        float factor = 1.0f / (entry->asset->size->scale * 0.01f * length);
        func_07E820(entry->projection, entry->asset, entry->flags, factor);
    }

    func_09BCE0(1);
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.current, 0, 0);
    if (saved)
        func_09A188(7);
    func_09A288(0xff7f7f7f);
    func_09A1A8(4);
    func_09A188(9);
    func_09A1A8(10);
    ((void (*)(int))func_09A430)(6);
    func_09A438(0);
    func_09F0D0(255);
    ((void (*)(int, int, int, int))func_09A310)(0, 0, 1, 0);
    MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(3);
    LoadIdentity__Q34scee3Psp3Gumv();
    ((void (*)(int))func_09A430)(6);
    D_001C6DE8 = 0;
    D_001C7054 = 0xffffffffu;
}
