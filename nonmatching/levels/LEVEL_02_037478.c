/* Rykan V, gnu-ee-trial-divpad-blockmove: 556/556 bytes, first difference +0x74.
 * Prove the cross-module bindings from independent controls, then examine the key constant and the effect address expression.
 */

typedef struct {
    unsigned int words[4];
    int effectIndex;
    unsigned char tail[0x30];
} Effect;

typedef struct {
    Effect effects[3];
} EffectSet;

extern unsigned char D_00209580;
extern int D_0022F770;
extern EffectSet D_00209250[4];
extern unsigned int D_002AF2C0[];
extern int D_0020922C;
extern int D_00209230;
extern int D_00209234;
extern int D_00209238[5];
extern const unsigned int D_00222A38[5];

extern int func_0738A0(unsigned int key);
extern int func_130418(unsigned int soundId);

void func_037478(void *entry)
{
    unsigned int setCount;
    unsigned int setIndex;
    unsigned int effectIndex;
    unsigned int soundIndex;

    (void)entry;

    if (D_00209580 != 0)
        return;

    D_00209580 = 1;
    setCount = D_0022F770 == 2 ? 1 : 4;
    for (setIndex = 0; setIndex < setCount; ++setIndex) {
        int index = func_0738A0((D_002AF2C0[0x82 + setIndex] << 16) | 0x58006041U);
        for (effectIndex = 0; effectIndex < 3; ++effectIndex) {
            if (setIndex != 0)
                D_00209250[setIndex].effects[effectIndex] = D_00209250[0].effects[effectIndex];
            D_00209250[setIndex].effects[effectIndex].effectIndex = index;
        }
    }

    D_0020922C = func_130418(0xE6D21F57U);
    D_00209230 = func_130418(0x150A68D2U);
    D_00209234 = func_130418(0xAFD91A72U);
    for (soundIndex = 0; soundIndex < 5; ++soundIndex)
        D_00209238[soundIndex] = func_130418(D_00222A38[soundIndex]);
}
