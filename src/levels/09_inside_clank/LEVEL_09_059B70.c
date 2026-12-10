/* USA LEVEL_09.REL copy of the accepted LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_05D000.c
   (LEVEL_01.REL 0x05D000), placed at 0x059B70..+284. Calls and data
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

extern EffectState D_002206F8;
extern EffectAsset *func_123000(unsigned int);

void func_05D000(void)
{
    D_002206F8.field130 = 150.0f;
    D_002206F8.field164 = 0;
    D_002206F8.field16c = 0;
    D_002206F8.field170 = 0;
    D_002206F8.field168 = 0;
    D_002206F8.field1b4 = 0;
    D_002206F8.field1a8 = 0;
    D_002206F8.asset180 = func_123000(0x5ed91096U);
    D_002206F8.asset184 = func_123000(0xe8900cf2U);
    D_002206F8.asset188 = func_123000(0x8ab0dadeU);
    D_002206F8.asset17c = func_123000(0x3f95b3f2U);
    D_002206F8.asset18c = func_123000(0xf19932d9U);
    if (D_002206F8.asset18c) {
        D_002206F8.asset18c->field14 = 0.7f;
        D_002206F8.asset18c->field28 = 0.5f;
    }
    D_002206F8.asset190 = func_123000(0x327e39bbU);
    if (D_002206F8.asset190) {
        D_002206F8.asset190->field14 = 0.7f;
        D_002206F8.asset190->field28 = 0.5f;
    }
    D_002206F8.asset194 = func_123000(0x2971520fU);
    if (D_002206F8.asset194) {
        D_002206F8.asset194->field1c = 50.0f;
        D_002206F8.asset194->field18 = 50.0f;
    }
}
