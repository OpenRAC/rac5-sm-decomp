extern unsigned int D_001F8420;
extern unsigned short D_001F841E;
extern unsigned char D_001F8408;
extern int D_00215290;
extern int func_01B0B0(int list);
extern int func_026E08(int offset, int index);
extern void func_0B4E10(int *msg, int code, unsigned int value);
extern void func_026E28(int offset, unsigned short value, unsigned char index);

#define NOTIFY_PHASE D_001F8420
#define NOTIFY_STEP D_001F841E
#define NOTIFY_READY D_001F8408
#define NOTIFY_MESSAGE D_00215290
#define ADVANCE_OPERATION func_01B0B0
#define READ_NOTIFY_BIT func_026E08
#define POST_MESSAGE func_0B4E10
#define WRITE_NOTIFY_BIT func_026E28

#include "notification_count_limit.h" /* sha256: 7ea8c34fd607c6b95753363e46d51016ebd40f20624be2f61940a4a8702ff7d1 */

void func_01A350(void)
{
#include "notification_toggle_body.h" /* sha256: 7f4ac8699237defb8447f9950f804905853a31a03f4f808c7c743f2fb98be1fe */
}
