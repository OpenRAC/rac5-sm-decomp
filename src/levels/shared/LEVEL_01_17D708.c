/* Initialize the effect records from the level texture IDs. */
typedef struct {
    float f_00;
    float f_04;
    float f_08;
    float f_0C;
} SquaredRange;

typedef struct ColorEffect ColorEffect;

typedef struct TextureEffect Effect;

typedef struct Rec1E7A08 Rec1E7A08;

extern SquaredRange D_002081A8;
extern ColorEffect D_002080A8;
extern Effect D_00207F90, D_00207FF0;
extern Rec1E7A08 D_00208050;
extern unsigned int D_00297DC0[];

extern void func_1DFE10(SquaredRange *range);
extern void func_0FDE28(void *effect);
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
