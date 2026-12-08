extern unsigned int D_00207AA0;
extern unsigned short D_00207A9E;
extern unsigned char D_00207A88;
extern int D_00225210;
extern int func_01B798(int list);
extern int func_027408(int offset, int index);
extern void func_0B3A20(int *msg, int code, unsigned int value);
extern void func_027428(int offset, unsigned short value, unsigned char index);

#define NOTIFY_PHASE D_00207AA0
#define NOTIFY_STEP D_00207A9E
#define NOTIFY_READY D_00207A88
#define NOTIFY_MESSAGE D_00225210
#define ADVANCE_OPERATION func_01B798
#define READ_NOTIFY_BIT func_027408
#define POST_MESSAGE func_0B3A20
#define WRITE_NOTIFY_BIT func_027428

#include "notification_count_limit.h" /* sha256: 7ea8c34fd607c6b95753363e46d51016ebd40f20624be2f61940a4a8702ff7d1 */

void func_01AA38(void)
{
#include "notification_toggle_body.h" /* sha256: 7f4ac8699237defb8447f9950f804905853a31a03f4f808c7c743f2fb98be1fe */
}
