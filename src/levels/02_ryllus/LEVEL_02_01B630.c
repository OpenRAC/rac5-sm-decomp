extern unsigned int D_002040A0;
extern unsigned short D_0020409E;
extern unsigned char D_00204088;
extern int D_00221290;
extern int func_01C390(int list);
extern int func_027D10(int offset, int index);
extern void func_0BA548(int *msg, int code, unsigned int value);
extern void func_027D30(int offset, unsigned short value, unsigned char index);

#define NOTIFY_PHASE D_002040A0
#define NOTIFY_STEP D_0020409E
#define NOTIFY_READY D_00204088
#define NOTIFY_MESSAGE D_00221290
#define ADVANCE_OPERATION func_01C390
#define READ_NOTIFY_BIT func_027D10
#define POST_MESSAGE func_0BA548
#define WRITE_NOTIFY_BIT func_027D30

#include "notification_count_limit.h" /* sha256: 7ea8c34fd607c6b95753363e46d51016ebd40f20624be2f61940a4a8702ff7d1 */

void func_01B630(void)
{
#include "notification_toggle_body.h" /* sha256: 7f4ac8699237defb8447f9950f804905853a31a03f4f808c7c743f2fb98be1fe */
}
