/* LEVEL_06.REL [0x1883D0, 0x188460). Pinned link: 140/144 bytes, first differing word +0x44.
 * Revisit the shared shield parameter type and the global reload after the float stores.
 */
struct Probe_1882F0 {
    char pad00[0x14];
    float f14;
    float f18;
    float f1c;
    float f20;
};

typedef struct {
    int index;
    unsigned int tag;
    char pad08[0x14];
} ShieldSlot;

typedef struct {
    char pad00[0x14];
    float angle;
    char pad18[0x10];
    ShieldSlot slots[3];
    char pad7C[8];
    float cosine;
    float sine;
} ShieldParameters;

extern char D_00383A28[];
extern ShieldParameters D_001F7780;
extern struct Probe_1882F0 *D_001F777C;

extern void func_074678(int *out, int *parameters);
extern void func_074730(void *unused, ShieldParameters *parameters);
extern int func_1206C0(unsigned int id);

void func_1883D0(void)
{
    struct Probe_1882F0 *asset;

    func_074678((int *)D_00383A28, (int *)&D_001F7780);
    func_074730(D_00383A28, &D_001F7780);

    asset = (struct Probe_1882F0 *)func_1206C0(0x10060735u);
    D_001F777C = asset;
    if (asset) {
        asset->f14 = 0.5f;
        D_001F777C->f1c = 10.0f;
        D_001F777C->f18 = 5.0f;
    }
}
