/* libgcc exception runtime (__sjpopnthrow): runs the pending cleanups, pops the current dynamic handler and throws again. */
#include "libgcc_sj_eh_context.h" /* sha256: aae500063ca5669dec9ca249303a17e56b5ada9fb9247709fbb70de1a0cb626a */

extern eh_context *(*D_001DA830)(void);
extern void func_1BC158(void);
extern void func_1BC318(void) __attribute__((noreturn));

#define EH_GET_CONTEXT D_001DA830
#define EH_TERMINATE func_1BC158
#define EH_THROW func_1BC318

void func_1BC490(void)
{
#include "libgcc_sjpopnthrow_body.h" /* sha256: 5f85dee6caba966b3fec130ca4f89d892bb016d11330367a30b09a9844864592 */
}
