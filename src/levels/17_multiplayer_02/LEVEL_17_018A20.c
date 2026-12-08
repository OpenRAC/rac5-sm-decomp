extern unsigned int D_0018E4A8;
extern unsigned short D_0018E4A6;
extern unsigned char D_0018E490;
extern int D_001B4780;
extern int func_019A20(int list);
extern int func_024948(int offset, int index);
extern void func_0A1898(int *msg, int code, unsigned int value);
extern void func_024968(int offset, unsigned short value, unsigned char index);

#define NOTIFY_PHASE D_0018E4A8
#define NOTIFY_STEP D_0018E4A6
#define NOTIFY_READY D_0018E490
#define NOTIFY_MESSAGE D_001B4780
#define ADVANCE_OPERATION func_019A20
#define READ_NOTIFY_BIT func_024948
#define POST_MESSAGE func_0A1898
#define WRITE_NOTIFY_BIT func_024968

#include "notification_count_limit.h" /* sha256: 7ea8c34fd607c6b95753363e46d51016ebd40f20624be2f61940a4a8702ff7d1 */

void func_018A20(void)
{
#include "notification_toggle_body.h" /* sha256: 7f4ac8699237defb8447f9950f804905853a31a03f4f808c7c743f2fb98be1fe */
}
