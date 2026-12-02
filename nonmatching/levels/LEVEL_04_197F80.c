/* USA LEVEL_04:197F80 and LEVEL_08:1B8CB0.
 * The update emits the same effect at three attachments, then checks
 * the actor's state independently of the emission flag.

 * Pinned link pending. Check the three inlined effect emissions and final guard.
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
extern EffectContext *func_09C430(int index, int subindex);
extern void func_09D8C8(EffectContext *context, float *point, unsigned int config,
                       float width, float height, unsigned int color, int flags);
extern void func_165190(Obj *obj, unsigned char flags);
extern void func_07FAE8(Obj *obj, int value);

static __inline__ void emit_at_joint(Obj *obj, int joint)
{
    float point[3];
    unsigned int config;
    unsigned int i;

    func_0804F8(obj, point, joint);
    config = D_00221E14;
    for (i = 0; i < 1; i++) {
        if (D_0020F934 & (1U << i)) {
            func_09D8C8(func_09C430(i, 0), point, config,
                        0.1f, 0.1f, 0xAA0000FFU, 0);
        }
    }
}

void func_197F80(Obj *obj)
{
    if (obj->emit != 0) {
        emit_at_joint(obj, 12);
        emit_at_joint(obj, 10);
        emit_at_joint(obj, 8);
    }
    if (obj->mode == 4) {
        func_165190(obj, 0x20);
        func_07FAE8(obj, 1);
    }
}
