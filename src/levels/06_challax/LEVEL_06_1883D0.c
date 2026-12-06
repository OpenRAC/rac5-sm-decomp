/* Initialize the shield parameters and configure the resolved asset. */
struct ShieldAsset {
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
extern struct ShieldAsset *D_001F777C[1];

extern void func_074678(int *out, int *parameters);
extern void func_074730(int *out, int *parameters);
struct GDE_Sound;
extern struct GDE_Sound *func_1206C0(unsigned int id);

void func_1883D0(void)
{
    struct ShieldAsset *asset;

    func_074678((int *)D_00383A28, (int *)&D_001F7780);
    func_074730((int *)D_00383A28, (int *)&D_001F7780);

    asset = (struct ShieldAsset *)func_1206C0(0x10060735u);
    D_001F777C[0] = asset;
    if (asset) {
        asset->f14 = 0.5f;
        D_001F777C[0]->f1c = 10.0f;
        D_001F777C[0]->f18 = 5.0f;
    }
}
