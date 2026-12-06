extern unsigned int D_00237FA0;
extern unsigned short D_00237F9E;
extern unsigned char D_00237F88;
extern int D_00255F90;
extern int func_01C3A8(int list);
extern int func_027B50(int offset, int index);
extern void func_0BEA10(int *msg, int code, unsigned int value);
extern void func_027B70(int offset, unsigned short value, unsigned char index);

#define NOTIFY_PHASE D_00237FA0
#define NOTIFY_STEP D_00237F9E
#define NOTIFY_READY D_00237F88
#define NOTIFY_MESSAGE D_00255F90
#define ADVANCE_OPERATION func_01C3A8
#define READ_NOTIFY_BIT func_027B50
#define POST_MESSAGE func_0BEA10
#define WRITE_NOTIFY_BIT func_027B70

#include "notification_count_limit.h" /* sha256: 7ea8c34fd607c6b95753363e46d51016ebd40f20624be2f61940a4a8702ff7d1 */

void func_01B648(void)
{
#include "notification_toggle_body.h" /* sha256: 7f4ac8699237defb8447f9950f804905853a31a03f4f808c7c743f2fb98be1fe */
}
