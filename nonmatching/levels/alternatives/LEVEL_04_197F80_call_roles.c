/* Emit the configured effect at three attachments, then check the actor state.
 *
 * USA Metalis links all 496 bytes exactly. The same object links exactly in
 * USA Dayni Moon with its original local targets. With the public resolver
 * the first Dayni Moon difference is +0x38. Reopen when it supports the
 * placement-specific callee and data bindings.
 */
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

void func_197F80(Obj *obj)
{
    float point[3];

    if (obj->emit != 0) {
        func_0804F8(obj, point, 12);
        emit_at_point(point, D_00221E14);
        func_0804F8(obj, point, 10);
        emit_at_point(point, D_00221E14);
        func_0804F8(obj, point, 8);
        emit_at_point(point, D_00221E14);
    }
    if (obj->mode == 4) {
        func_165190(obj, 0x20);
        func_07FAE8(obj, 1);
    }
}
