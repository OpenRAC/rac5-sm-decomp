extern unsigned int D_00203720;
extern unsigned short D_0020371E;
extern unsigned char D_00203708;
extern int D_00221010;
extern int func_01C0F0(int list);
extern int func_027888(int offset, int index);
extern void func_0B5C98(int *msg, int code, unsigned int value);
extern void func_0278A8(int offset, unsigned short value, unsigned char index);

#define NOTIFY_PHASE D_00203720
#define NOTIFY_STEP D_0020371E
#define NOTIFY_READY D_00203708
#define NOTIFY_MESSAGE D_00221010
#define ADVANCE_OPERATION func_01C0F0
#define READ_NOTIFY_BIT func_027888
#define POST_MESSAGE func_0B5C98
#define WRITE_NOTIFY_BIT func_0278A8

#include "notification_count_limit.h" /* sha256: 7ea8c34fd607c6b95753363e46d51016ebd40f20624be2f61940a4a8702ff7d1 */

void func_01B390(void)
{
#include "notification_toggle_body.h" /* sha256: 7f4ac8699237defb8447f9950f804905853a31a03f4f808c7c743f2fb98be1fe */
}
