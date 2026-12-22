/* RAC5 role
 * Symbol: func_086CD8
 * Name: DrawQueuedModels
 * Kind: descriptive
 * Subsystem: Graphics / Model queue
 * Confidence: high
 * Behavior: Does nothing when the queue count is zero. Otherwise it sets a
 *   fixed render state, draws each queued entry with a scale of one over the
 *   length of the entry's projected vector times one hundredth of the asset's
 *   scale, and restores the render state. At the end it clears the queue count
 *   and sets the companion word D_0023F294 to all ones.
 * Evidence: D_0023F028 bounds the loop over the twelve-byte records at
 *   D_00289EE8, and func_08D5D0 receives each record's projection, asset,
 *   flags and computed factor. func_0ACA08 and func_0ACD60 are the bodies
 *   named SYSTEM_SetDepthTestMode and SYSTEM_SetDepthWrite. The meaning of
 *   D_0023F294 is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x086CD8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x086CD8 */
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
extern unsigned int D_0023F028;
extern unsigned int D_0023F294;
extern struct DrawEntry D_00289EE8[];

extern void func_0AB378(int, int);
extern void func_0AB380(int, int);
extern void func_0AB388(int, int);
extern void func_0AB208(int);
extern void func_0AB4A0(int, int, int);
extern void func_0AB4C0(int, int, int, int, int);
extern void func_0ACE50(int);
extern void func_0ACA08(int, int);
extern void func_0ACD60(int);
extern int func_0AB250(int);
extern void func_0AB228(int);
extern void func_08D5D0(struct Projection *, struct DrawAsset *, int, float);
extern void func_0AB308(int);
extern void func_0AB4B0(void);
extern void func_0AB4B8(int);
extern void func_0B0150(int);
extern void func_0AB390(void);
extern float sqrtf(float);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(
    struct DisplayList *, unsigned long, unsigned long);
extern void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int);
extern void LoadIdentity__Q34scee3Psp3Gumv(void);

void func_086CD8(void)
{
    unsigned int i;
    struct DrawEntry *entry;
    int saved;

    if (D_0023F028 == 0)
        return;

    func_0AB378(1, 1);
    i = 0;
    func_0AB380(0, 1);
    func_0AB388(0, 0);
    func_0AB208(9);
    func_0AB208(4);
    func_0AB208(0);
    func_0AB4A0(6, 0, 255);
    func_0AB4C0(0, 2, 3, 0, 0);
    func_0AB378(1, 1);
    func_0AB380(0, 1);
    func_0AB388(0, 0);
    func_0AB208(9);
    func_0AB208(4);
    func_0AB208(0);
    func_0AB4A0(6, 0, 255);
    func_0AB4C0(0, 2, 3, 0, 0);
    func_0ACE50(0);
    func_0ACA08(1, 2);
    func_0ACD60(0);
    saved = func_0AB250(7) != 0;
    func_0AB228(7);

    for (entry = D_00289EE8; i < D_0023F028; ++i, ++entry) {
        struct Projection *p = entry->projection;
        float length = sqrtf(p->x * p->x + p->y * p->y + p->z * p->z);
        float factor = 1.0f / (entry->asset->size->scale * 0.01f * length);
        func_08D5D0(entry->projection, entry->asset, entry->flags, factor);
    }

    func_0ACD60(1);
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.current, 0, 0);
    if (saved)
        func_0AB208(7);
    func_0AB308(0xff7f7f7f);
    func_0AB228(4);
    func_0AB208(9);
    func_0AB228(10);
    ((void (*)(int))func_0AB4B0)(6);
    func_0AB4B8(0);
    func_0B0150(255);
    ((void (*)(int, int, int, int))func_0AB390)(0, 0, 1, 0);
    MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(3);
    LoadIdentity__Q34scee3Psp3Gumv();
    ((void (*)(int))func_0AB4B0)(6);
    D_0023F028 = 0;
    D_0023F294 = 0xffffffffu;
}
