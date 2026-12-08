extern unsigned int D_001D9220;
extern unsigned short D_001D921E;
extern unsigned char D_001D9208;
extern int D_001F5F10;
extern int func_01AE20(int list);
extern int func_026530(int offset, int index);
extern void func_0B0EE8(int *msg, int code, unsigned int value);
extern void func_026550(int offset, unsigned short value, unsigned char index);

#define NOTIFY_PHASE D_001D9220
#define NOTIFY_STEP D_001D921E
#define NOTIFY_READY D_001D9208
#define NOTIFY_MESSAGE D_001F5F10
#define ADVANCE_OPERATION func_01AE20
#define READ_NOTIFY_BIT func_026530
#define POST_MESSAGE func_0B0EE8
#define WRITE_NOTIFY_BIT func_026550

#include "notification_count_limit.h" /* sha256: 7ea8c34fd607c6b95753363e46d51016ebd40f20624be2f61940a4a8702ff7d1 */

void func_01A0C0(void)
{
#include "notification_toggle_body.h" /* sha256: 7f4ac8699237defb8447f9950f804905853a31a03f4f808c7c743f2fb98be1fe */
}
