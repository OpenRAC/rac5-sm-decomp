extern unsigned int D_0019AEA8;
extern unsigned short D_0019AEA6;
extern unsigned char D_0019AE90;
extern int D_001C1300;
extern int func_01A0A0(int list);
extern int func_024FC8(int offset, int index);
extern void func_0A23B8(int *msg, int code, unsigned int value);
extern void func_024FE8(int offset, unsigned short value, unsigned char index);

#define NOTIFY_PHASE D_0019AEA8
#define NOTIFY_STEP D_0019AEA6
#define NOTIFY_READY D_0019AE90
#define NOTIFY_MESSAGE D_001C1300
#define ADVANCE_OPERATION func_01A0A0
#define READ_NOTIFY_BIT func_024FC8
#define POST_MESSAGE func_0A23B8
#define WRITE_NOTIFY_BIT func_024FE8

#include "notification_count_limit.h" /* sha256: 7ea8c34fd607c6b95753363e46d51016ebd40f20624be2f61940a4a8702ff7d1 */

void func_0190A0(void)
{
#include "notification_toggle_body.h" /* sha256: 7f4ac8699237defb8447f9950f804905853a31a03f4f808c7c743f2fb98be1fe */
}
