/* libgcc exception runtime (__sjthrow): runs the pending cleanups, then jumps to the next dynamic handler. */
#include "libgcc_sj_eh_context.h" /* sha256: aae500063ca5669dec9ca249303a17e56b5ada9fb9247709fbb70de1a0cb626a */

extern eh_context *(*D_001BFC58)(void);
extern void func_1980E8(void);

#define EH_GET_CONTEXT D_001BFC58
#define EH_TERMINATE func_1980E8

void func_1982A8(void)
{
#include "libgcc_sjthrow_body.h" /* sha256: 551bd899c14e28f6421b234c0b1c2d9a9f748d13fbd5c1e7e03a9a2636b89610 */
}
