extern unsigned int D_0019C028;
extern unsigned short D_0019C026;
extern unsigned char D_0019C010;
extern int D_001C2500;
extern int func_019DA0(int list);
extern int func_024B70(int offset, int index);
extern void func_0A1C30(int *msg, int code, unsigned int value);
extern void func_024B90(int offset, unsigned short value, unsigned char index);

#define NOTIFY_PHASE D_0019C028
#define NOTIFY_STEP D_0019C026
#define NOTIFY_READY D_0019C010
#define NOTIFY_MESSAGE D_001C2500
#define ADVANCE_OPERATION func_019DA0
#define READ_NOTIFY_BIT func_024B70
#define POST_MESSAGE func_0A1C30
#define WRITE_NOTIFY_BIT func_024B90

#include "notification_count_limit.h" /* sha256: 7ea8c34fd607c6b95753363e46d51016ebd40f20624be2f61940a4a8702ff7d1 */

void func_018DA0(void)
{
#include "notification_toggle_body.h" /* sha256: 7f4ac8699237defb8447f9950f804905853a31a03f4f808c7c743f2fb98be1fe */
}
