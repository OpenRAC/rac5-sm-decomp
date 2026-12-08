extern unsigned int D_00144088;
extern unsigned short D_00144086;
extern unsigned char D_00144070;
extern int D_00160A90;
extern int func_017C18(int list);
extern int func_021518(int offset, int index);
extern void func_094278(int *msg, int code, unsigned int value);
extern void func_021538(int offset, unsigned short value, unsigned char index);

#define NOTIFY_PHASE D_00144088
#define NOTIFY_STEP D_00144086
#define NOTIFY_READY D_00144070
#define NOTIFY_MESSAGE D_00160A90
#define ADVANCE_OPERATION func_017C18
#define READ_NOTIFY_BIT func_021518
#define POST_MESSAGE func_094278
#define WRITE_NOTIFY_BIT func_021538

#include "notification_count_limit.h" /* sha256: 7ea8c34fd607c6b95753363e46d51016ebd40f20624be2f61940a4a8702ff7d1 */

void func_016EB8(void)
{
#include "notification_toggle_body.h" /* sha256: 7f4ac8699237defb8447f9950f804905853a31a03f4f808c7c743f2fb98be1fe */
}
