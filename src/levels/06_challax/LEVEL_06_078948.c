/* RAC5 role
 * Symbol: func_078948
 * Name: DrawQueuedModels
 * Kind: descriptive
 * Subsystem: Graphics / Model queue
 * Confidence: high
 * Behavior: Does nothing when the queue count is zero. Otherwise it sets a
 *   fixed render state, draws each queued entry with a scale of one over the
 *   length of the entry's projected vector times one hundredth of the asset's
 *   scale, and restores the render state. At the end it clears the queue count
 *   and sets the companion word D_001E52D4 to all ones.
 * Evidence: D_001E5068 bounds the loop over the twelve-byte records at
 *   D_002279D8, and func_07E3F8 receives each record's projection, asset,
 *   flags and computed factor. func_09C8E0 and func_09CC38 are the bodies
 *   named SYSTEM_SetDepthTestMode and SYSTEM_SetDepthWrite. The meaning of
 *   D_001E52D4 is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x078948; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x078948 */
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
extern unsigned int D_001E5068;
extern unsigned int D_001E52D4;
extern struct DrawEntry D_002279D8[];

extern void func_09B250(int, int);
extern void func_09B258(int, int);
extern void func_09B260(int, int);
extern void func_09B0E0(int);
extern void func_09B378(int, int, int);
extern void func_09B398(int, int, int, int, int);
extern void func_09CD28(int);
extern void func_09C8E0(int, int);
extern void func_09CC38(int);
extern int func_09B128(int);
extern void func_09B100(int);
extern void func_07E3F8(struct Projection *, struct DrawAsset *, int, float);
extern void func_09B1E0(int);
extern void func_09B388(void);
extern void func_09B390(int);
extern void func_0A0028(int);
extern void func_09B268(void);
extern float sqrtf(float);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(
    struct DisplayList *, unsigned long, unsigned long);
extern void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int);
extern void LoadIdentity__Q34scee3Psp3Gumv(void);

void func_078948(void)
{
    unsigned int i;
    struct DrawEntry *entry;
    int saved;

    if (D_001E5068 == 0)
        return;

    func_09B250(1, 1);
    i = 0;
    func_09B258(0, 1);
    func_09B260(0, 0);
    func_09B0E0(9);
    func_09B0E0(4);
    func_09B0E0(0);
    func_09B378(6, 0, 255);
    func_09B398(0, 2, 3, 0, 0);
    func_09B250(1, 1);
    func_09B258(0, 1);
    func_09B260(0, 0);
    func_09B0E0(9);
    func_09B0E0(4);
    func_09B0E0(0);
    func_09B378(6, 0, 255);
    func_09B398(0, 2, 3, 0, 0);
    func_09CD28(0);
    func_09C8E0(1, 2);
    func_09CC38(0);
    saved = func_09B128(7) != 0;
    func_09B100(7);

    for (entry = D_002279D8; i < D_001E5068; ++i, ++entry) {
        struct Projection *p = entry->projection;
        float length = sqrtf(p->x * p->x + p->y * p->y + p->z * p->z);
        float factor = 1.0f / (entry->asset->size->scale * 0.01f * length);
        func_07E3F8(entry->projection, entry->asset, entry->flags, factor);
    }

    func_09CC38(1);
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.current, 0, 0);
    if (saved)
        func_09B0E0(7);
    func_09B1E0(0xff7f7f7f);
    func_09B100(4);
    func_09B0E0(9);
    func_09B100(10);
    ((void (*)(int))func_09B388)(6);
    func_09B390(0);
    func_0A0028(255);
    ((void (*)(int, int, int, int))func_09B268)(0, 0, 1, 0);
    MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(3);
    LoadIdentity__Q34scee3Psp3Gumv();
    ((void (*)(int))func_09B388)(6);
    D_001E5068 = 0;
    D_001E52D4 = 0xffffffffu;
}
