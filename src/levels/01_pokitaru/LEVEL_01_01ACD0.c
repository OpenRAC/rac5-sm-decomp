extern unsigned int D_001EF420;
extern unsigned short D_001EF41E;
extern unsigned char D_001EF408;
extern int D_0020C310;
extern int func_01BA30(int list);
extern int func_027528(int offset, int index);
extern void func_0B3C38(int *msg, int code, unsigned int value);
extern void func_027548(int offset, unsigned short value, unsigned char index);

#define NOTIFY_PHASE D_001EF420
#define NOTIFY_STEP D_001EF41E
#define NOTIFY_READY D_001EF408
#define NOTIFY_MESSAGE D_0020C310
#define ADVANCE_OPERATION func_01BA30
#define READ_NOTIFY_BIT func_027528
#define POST_MESSAGE func_0B3C38
#define WRITE_NOTIFY_BIT func_027548

#include "notification_count_limit.h" /* sha256: 7ea8c34fd607c6b95753363e46d51016ebd40f20624be2f61940a4a8702ff7d1 */

void func_01ACD0(void)
{
#include "notification_toggle_body.h" /* sha256: 7f4ac8699237defb8447f9950f804905853a31a03f4f808c7c743f2fb98be1fe */
}
