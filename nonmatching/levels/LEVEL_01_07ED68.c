/* USA LEVEL_01.REL [0x07ED68, 0x07F010).
 * pinned/gnu-ee-trial. Linked body 672 B, retail body 680 B.
 * 77 differing words, first difference +0x14.
 * -quiet -O2 -G0. 15 reviewed placements.
 * Recover the loop-carried projection state and FPR lifetimes around the nested setup
 * calls. The qualified divpad compiler moved the first differing word but increased the
 * total size and mismatch count.
 */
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
extern unsigned int D_001F6168;
extern unsigned int D_001F63D4;
extern struct DrawEntry D_0023AC58[];

extern void func_0A0A80(int, int);
extern void func_0A0A88(int, int);
extern void func_0A0A90(int, int);
extern void func_0A0908(int);
extern void func_0A0BA8(int, int, int);
extern void func_0A0BC8(int, int, int, int, int);
extern void func_0A2558(int);
extern void func_0A2110(int, int);
extern void func_0A2468(int);
extern int func_0A0950(int);
extern void func_0A0928(int);
extern void func_085580(struct Projection *, struct DrawAsset *, int, float);
extern void func_0A0A08(int);
extern void func_0A0BB8(int);
extern void func_0A0BC0(int);
extern void func_0A5858(int);
extern void func_0A0A98(int, int, int, int);
extern float sqrtf(float);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(
    struct DisplayList *, unsigned long, unsigned long);
extern void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int);
extern void LoadIdentity__Q34scee3Psp3Gumv(void);

void func_07ED68(void)
{
    unsigned int i;
    struct DrawEntry *entry;
    int saved;

    if (D_001F6168 == 0)
        return;

    func_0A0A80(1, 1);
    i = 0;
    func_0A0A88(0, 1);
    func_0A0A90(0, 0);
    func_0A0908(9);
    func_0A0908(4);
    func_0A0908(0);
    func_0A0BA8(6, 0, 255);
    func_0A0BC8(0, 2, 3, 0, 0);
    func_0A0A80(1, 1);
    func_0A0A88(0, 1);
    func_0A0A90(0, 0);
    func_0A0908(9);
    func_0A0908(4);
    func_0A0908(0);
    func_0A0BA8(6, 0, 255);
    func_0A0BC8(0, 2, 3, 0, 0);
    func_0A2558(0);
    func_0A2110(1, 2);
    func_0A2468(0);
    saved = func_0A0950(7) != 0;
    func_0A0928(7);

    for (entry = D_0023AC58; i < D_001F6168; ++i, ++entry) {
        struct Projection *p = entry->projection;
        float length = sqrtf(p->x * p->x + p->y * p->y + p->z * p->z);
        float factor = 1.0f / (entry->asset->size->scale * 0.01f * length);
        func_085580(entry->projection, entry->asset, entry->flags, factor);
    }

    func_0A2468(1);
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.current, 0, 0);
    if (saved)
        func_0A0908(7);
    func_0A0A08(0xff7f7f7f);
    func_0A0928(4);
    func_0A0908(9);
    func_0A0928(10);
    func_0A0BB8(6);
    func_0A0BC0(0);
    func_0A5858(255);
    func_0A0A98(0, 0, 1, 0);
    MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(3);
    LoadIdentity__Q34scee3Psp3Gumv();
    func_0A0BB8(6);
    D_001F6168 = 0;
    D_001F63D4 = 0xffffffffu;
}
