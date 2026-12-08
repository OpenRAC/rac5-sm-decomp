extern unsigned int D_0014E7A0;
extern unsigned short D_0014E79E;
extern unsigned char D_0014E788;
extern int D_00169790;
extern int func_018048(int list);
extern int func_021EB8(int offset, int index);
extern void func_0A22B8(int *msg, int code, unsigned int value);
extern void func_021ED8(int offset, unsigned short value, unsigned char index);

#define NOTIFY_PHASE D_0014E7A0
#define NOTIFY_STEP D_0014E79E
#define NOTIFY_READY D_0014E788
#define NOTIFY_MESSAGE D_00169790
#define ADVANCE_OPERATION func_018048
#define READ_NOTIFY_BIT func_021EB8
#define POST_MESSAGE func_0A22B8
#define WRITE_NOTIFY_BIT func_021ED8

#include "notification_count_limit.h" /* sha256: 7ea8c34fd607c6b95753363e46d51016ebd40f20624be2f61940a4a8702ff7d1 */

void func_0172E8(void)
{
#include "notification_toggle_body.h" /* sha256: 7f4ac8699237defb8447f9950f804905853a31a03f4f808c7c743f2fb98be1fe */
}
