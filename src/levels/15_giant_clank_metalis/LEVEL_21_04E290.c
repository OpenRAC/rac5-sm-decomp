/* RAC5 role
 * Symbol: func_05D000
 * Name: ResetFlightState
 * Kind: inferred
 * Subsystem: Vehicle / Reset
 * Confidence: medium
 * Behavior: Resets the flight record D_001810A8: sets one value to 150,
 *   clears six fields, and looks up seven sounds by their signatures. Adjusts
 *   volume and range values of three of these sounds when they are found. The
 *   argument, the player in the known caller, is not read.
 * Evidence: func_0EDE90 returns a sound resource for a signature; the
 *   changed values 0.7, 0.5 and 50 lie at the volume and distance fields of
 *   the sound record. The player start-up function calls this function with
 *   the player. What the value 150 means is not established.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x04E290; 13 complete USA placements
 *   share this behavior
 */

/* USA LEVEL_21.REL copy of the accepted LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_05D000.c
   (LEVEL_01.REL 0x05D000), placed at 0x04E290..+284. Calls and data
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

extern EffectState D_001810A8;
extern EffectAsset *func_0EDE90(unsigned int);

void func_05D000(void *unused)
{
    D_001810A8.field130 = 150.0f;
    D_001810A8.field164 = 0;
    D_001810A8.field16c = 0;
    D_001810A8.field170 = 0;
    D_001810A8.field168 = 0;
    D_001810A8.field1b4 = 0;
    D_001810A8.field1a8 = 0;
    D_001810A8.asset180 = func_0EDE90(0x5ed91096U);
    D_001810A8.asset184 = func_0EDE90(0xe8900cf2U);
    D_001810A8.asset188 = func_0EDE90(0x8ab0dadeU);
    D_001810A8.asset17c = func_0EDE90(0x3f95b3f2U);
    D_001810A8.asset18c = func_0EDE90(0xf19932d9U);
    if (D_001810A8.asset18c) {
        D_001810A8.asset18c->field14 = 0.7f;
        D_001810A8.asset18c->field28 = 0.5f;
    }
    D_001810A8.asset190 = func_0EDE90(0x327e39bbU);
    if (D_001810A8.asset190) {
        D_001810A8.asset190->field14 = 0.7f;
        D_001810A8.asset190->field28 = 0.5f;
    }
    D_001810A8.asset194 = func_0EDE90(0x2971520fU);
    if (D_001810A8.asset194) {
        D_001810A8.asset194->field1c = 50.0f;
        D_001810A8.asset194->field18 = 50.0f;
    }
}
