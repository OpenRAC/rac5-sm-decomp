#include "lw_span_layout.h" /* sha256: b929f5539a917678183c57800b7f5cbc3e4901f23114832019a3cbb2862c0bee */

extern void func_03A160(void *context, char *target);
extern void func_03A3A8(int start, int count, void *context, char *target, int selector, int mode);
extern void func_03A360(void *context, char *target);

#define LW_SPAN_BEGIN func_03A160
#define LW_SPAN_SUBMIT func_03A3A8
#define LW_SPAN_END func_03A360

void func_20FD90(void *context, char *target, int mode, const struct LWListRecord *spans, int span_count)
{
#include "lw_span_body.h" /* sha256: e635b29c11039255192c4639ad705932a122f6c8a7661c5e8e0562848db23a3d */
}
