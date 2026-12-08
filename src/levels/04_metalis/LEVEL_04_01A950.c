extern unsigned int D_002085A0;
extern unsigned short D_0020859E;
extern unsigned char D_00208588;
extern int D_00225C90;
extern int func_01B6B0(int list);
extern int func_0271B8(int offset, int index);
extern void func_0B9328(int *msg, int code, unsigned int value);
extern void func_0271D8(int offset, unsigned short value, unsigned char index);

#define NOTIFY_PHASE D_002085A0
#define NOTIFY_STEP D_0020859E
#define NOTIFY_READY D_00208588
#define NOTIFY_MESSAGE D_00225C90
#define ADVANCE_OPERATION func_01B6B0
#define READ_NOTIFY_BIT func_0271B8
#define POST_MESSAGE func_0B9328
#define WRITE_NOTIFY_BIT func_0271D8

#include "notification_count_limit.h" /* sha256: 7ea8c34fd607c6b95753363e46d51016ebd40f20624be2f61940a4a8702ff7d1 */

void func_01A950(void)
{
#include "notification_toggle_body.h" /* sha256: 7f4ac8699237defb8447f9950f804905853a31a03f4f808c7c743f2fb98be1fe */
}
