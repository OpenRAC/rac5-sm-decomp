/* USA LEVEL_01.REL:0x17D708.
 *
 * Initialize the range and effect records and pass packed texture words to
 * the effect helpers. The 156-byte body links exactly at Pokitaru. Reopen
 * after reviewing the live texture word in the existing 1E6CC0 declaration
 * and identifying independent controls for the placement-local references.
 */
typedef struct {
    float low;
    float high;
    float low_squared;
    float scaled_range;
} SquaredRange;

typedef struct ColorEffect ColorEffect;

typedef struct {
    float start[7];
    unsigned int packed;
    char pad20[0xC];
    float values[9];
} Effect;

typedef struct Rec1E7A08 Rec1E7A08;

extern SquaredRange D_002081A8;
extern ColorEffect D_002080A8;
extern Effect D_00207F90, D_00207FF0;
extern Rec1E7A08 D_00208050;
extern unsigned int D_00297DC0[];

extern void func_1DFE10(SquaredRange *range);
extern void func_0FDE28(ColorEffect *effect);
extern void func_1E6CC0(Effect *effect, unsigned int texture);
extern void func_1E7A08(Rec1E7A08 *effect, unsigned int texture);

void func_17D708(void)
{
    func_1DFE10(&D_002081A8);
    func_0FDE28(&D_002080A8);
    func_1E6CC0(&D_00207F90, (D_00297DC0[23] << 16) | 0xC0001045U);
    func_1E6CC0(&D_00207FF0, (D_00297DC0[0] << 16) | 0xB00010C5U);
    func_1E7A08(&D_00208050, (D_00297DC0[0] << 16) | 0xB8001044U);
}
