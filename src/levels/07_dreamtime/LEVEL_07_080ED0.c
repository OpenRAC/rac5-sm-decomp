/* RAC5 role
 * Symbol: func_080ED0
 * Name: DrawQueuedModels
 * Kind: descriptive
 * Subsystem: Graphics / Model queue
 * Confidence: high
 * Behavior: Does nothing when the queue count is zero. Otherwise it sets a
 *   fixed render state, draws each queued entry with a scale of one over the
 *   length of the entry's projected vector times one hundredth of the asset's
 *   scale, and restores the render state. At the end it clears the queue count
 *   and sets the companion word D_0020A6D4 to all ones.
 * Evidence: D_0020A468 bounds the loop over the twelve-byte records at
 *   D_00250558, and func_087650 receives each record's projection, asset,
 *   flags and computed factor. func_0A4110 and func_0A4468 are the bodies
 *   named SYSTEM_SetDepthTestMode and SYSTEM_SetDepthWrite. The meaning of
 *   D_0020A6D4 is not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x080ED0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x080ED0 */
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
extern unsigned int D_0020A468;
extern unsigned int D_0020A6D4;
extern struct DrawEntry D_00250558[];

extern void func_0A2A80(int, int);
extern void func_0A2A88(int, int);
extern void func_0A2A90(int, int);
extern void func_0A2910(int);
extern void func_0A2BA8(int, int, int);
extern void func_0A2BC8(int, int, int, int, int);
extern void func_0A4558(int);
extern void func_0A4110(int, int);
extern void func_0A4468(int);
extern int func_0A2958(int);
extern void func_0A2930(int);
extern void func_087650(struct Projection *, struct DrawAsset *, int, float);
extern void func_0A2A10(int);
extern void func_0A2BB8(void);
extern void func_0A2BC0(int);
extern void func_0A7858(int);
extern void func_0A2A98(void);
extern float sqrtf(float);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(
    struct DisplayList *, unsigned long, unsigned long);
extern void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int);
extern void LoadIdentity__Q34scee3Psp3Gumv(void);

void func_080ED0(void)
{
    unsigned int i;
    struct DrawEntry *entry;
    int saved;

    if (D_0020A468 == 0)
        return;

    func_0A2A80(1, 1);
    i = 0;
    func_0A2A88(0, 1);
    func_0A2A90(0, 0);
    func_0A2910(9);
    func_0A2910(4);
    func_0A2910(0);
    func_0A2BA8(6, 0, 255);
    func_0A2BC8(0, 2, 3, 0, 0);
    func_0A2A80(1, 1);
    func_0A2A88(0, 1);
    func_0A2A90(0, 0);
    func_0A2910(9);
    func_0A2910(4);
    func_0A2910(0);
    func_0A2BA8(6, 0, 255);
    func_0A2BC8(0, 2, 3, 0, 0);
    func_0A4558(0);
    func_0A4110(1, 2);
    func_0A4468(0);
    saved = func_0A2958(7) != 0;
    func_0A2930(7);

    for (entry = D_00250558; i < D_0020A468; ++i, ++entry) {
        struct Projection *p = entry->projection;
        float length = sqrtf(p->x * p->x + p->y * p->y + p->z * p->z);
        float factor = 1.0f / (entry->asset->size->scale * 0.01f * length);
        func_087650(entry->projection, entry->asset, entry->flags, factor);
    }

    func_0A4468(1);
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.current, 0, 0);
    if (saved)
        func_0A2910(7);
    func_0A2A10(0xff7f7f7f);
    func_0A2930(4);
    func_0A2910(9);
    func_0A2930(10);
    ((void (*)(int))func_0A2BB8)(6);
    func_0A2BC0(0);
    func_0A7858(255);
    ((void (*)(int, int, int, int))func_0A2A98)(0, 0, 1, 0);
    MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(3);
    LoadIdentity__Q34scee3Psp3Gumv();
    ((void (*)(int))func_0A2BB8)(6);
    D_0020A468 = 0;
    D_0020A6D4 = 0xffffffffu;
}
