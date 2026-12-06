/* libgcc exception runtime (__sjpopnthrow): runs the pending cleanups, pops the current dynamic handler and throws again. */
#include "libgcc_sj_eh_context.h" /* sha256: aae500063ca5669dec9ca249303a17e56b5ada9fb9247709fbb70de1a0cb626a */

extern eh_context *(*D_001F3668)(void);
extern void func_1D52E8(void);
extern void func_1D54A8(void) __attribute__((noreturn));

#define EH_GET_CONTEXT D_001F3668
#define EH_TERMINATE func_1D52E8
#define EH_THROW func_1D54A8

void func_1D5620(void)
{
#include "libgcc_sjpopnthrow_body.h" /* sha256: 5f85dee6caba966b3fec130ca4f89d892bb016d11330367a30b09a9844864592 */
}
