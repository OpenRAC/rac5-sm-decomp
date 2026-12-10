/* USA LEVEL_24.REL copy of the accepted LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_05D000.c
   (LEVEL_01.REL 0x05D000), placed at 0x0565C0..+284. Calls and data
   use this module's local addresses; the comments below describe the original. */
/* LEVEL_01:0x05D000. Initializes effect state and resolves its asset references. */
typedef struct {
    char pad00[0x14];
    float field14, field18, field1c;
    char pad20[8];
    float field28;
} EffectAsset;

typedef struct {
    char pad00[0x130];
    float field130;
    char pad134[0x30];
    int field164, field168, field16c, field170;
    char pad174[8];
    EffectAsset *asset17c, *asset180, *asset184, *asset188;
    EffectAsset *asset18c, *asset190, *asset194;
    char pad198[0x10];
    int field1a8;
    char pad1ac[8];
    unsigned char field1b4;
} EffectState;

extern EffectState D_00204E78;
extern EffectAsset *func_11FB68(unsigned int);

void func_05D000(void)
{
    D_00204E78.field130 = 150.0f;
    D_00204E78.field164 = 0;
    D_00204E78.field16c = 0;
    D_00204E78.field170 = 0;
    D_00204E78.field168 = 0;
    D_00204E78.field1b4 = 0;
    D_00204E78.field1a8 = 0;
    D_00204E78.asset180 = func_11FB68(0x5ed91096U);
    D_00204E78.asset184 = func_11FB68(0xe8900cf2U);
    D_00204E78.asset188 = func_11FB68(0x8ab0dadeU);
    D_00204E78.asset17c = func_11FB68(0x3f95b3f2U);
    D_00204E78.asset18c = func_11FB68(0xf19932d9U);
    if (D_00204E78.asset18c) {
        D_00204E78.asset18c->field14 = 0.7f;
        D_00204E78.asset18c->field28 = 0.5f;
    }
    D_00204E78.asset190 = func_11FB68(0x327e39bbU);
    if (D_00204E78.asset190) {
        D_00204E78.asset190->field14 = 0.7f;
        D_00204E78.asset190->field28 = 0.5f;
    }
    D_00204E78.asset194 = func_11FB68(0x2971520fU);
    if (D_00204E78.asset194) {
        D_00204E78.asset194->field1c = 50.0f;
        D_00204E78.asset194->field18 = 50.0f;
    }
}
