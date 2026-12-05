typedef struct {
    char pad_00[0x45];
    unsigned char mode;
    unsigned char emit;
} Obj;

typedef struct EffectContext EffectContext;

extern unsigned int D_0020F934;
extern unsigned int D_00221E14;
extern void func_0804F8(void *obj, float *point, int joint);
extern EffectContext *func_09C430(unsigned int slot, unsigned char alternate);
extern void func_09D8C8(EffectContext *context, float *point, unsigned int config,
                       float width, float height, unsigned int color, int flags);
extern void func_165190(Obj *obj, unsigned char flags);
extern void func_07FAE8(Obj *obj, int value);

static __inline__ void emit_at_point(float *point, unsigned int config)
{
    unsigned int i;

    for (i = 0; i < 1; i++) {
        unsigned int mask = 1U << i;
        if (D_0020F934 & mask) {
            func_09D8C8(func_09C430(i, 0), point, config,
                        0.1f, 0.1f, 0xAA0000FFU, 0);
        }
    }
}
