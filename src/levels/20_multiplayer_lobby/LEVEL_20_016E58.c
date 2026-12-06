extern unsigned int D_000FD590;
extern unsigned short D_000FD58E;
extern unsigned char D_000FD578;
extern int D_00122380;
extern int func_017E58(int list);
extern int func_021B40(int offset, int index);
extern void func_08CA98(int *msg, int code, unsigned int value);
extern void func_021B60(int offset, unsigned short value, unsigned char index);

#define NOTIFY_PHASE D_000FD590
#define NOTIFY_STEP D_000FD58E
#define NOTIFY_READY D_000FD578
#define NOTIFY_MESSAGE D_00122380
#define ADVANCE_OPERATION func_017E58
#define READ_NOTIFY_BIT func_021B40
#define POST_MESSAGE func_08CA98
#define WRITE_NOTIFY_BIT func_021B60

#include "notification_count_limit.h" /* sha256: 7ea8c34fd607c6b95753363e46d51016ebd40f20624be2f61940a4a8702ff7d1 */

void func_016E58(void)
{
#include "notification_toggle_body.h" /* sha256: 7f4ac8699237defb8447f9950f804905853a31a03f4f808c7c743f2fb98be1fe */
}
