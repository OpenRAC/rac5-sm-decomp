extern unsigned int D_001DE320;
extern unsigned short D_001DE31E;
extern unsigned char D_001DE308;
extern int D_001FB190;
extern int func_01A230(int list);
extern int func_0259D8(int offset, int index);
extern void func_0AE478(int *msg, int code, unsigned int value);
extern void func_0259F8(int offset, unsigned short value, unsigned char index);

#define NOTIFY_PHASE D_001DE320
#define NOTIFY_STEP D_001DE31E
#define NOTIFY_READY D_001DE308
#define NOTIFY_MESSAGE D_001FB190
#define ADVANCE_OPERATION func_01A230
#define READ_NOTIFY_BIT func_0259D8
#define POST_MESSAGE func_0AE478
#define WRITE_NOTIFY_BIT func_0259F8

#include "notification_count_limit.h" /* sha256: 7ea8c34fd607c6b95753363e46d51016ebd40f20624be2f61940a4a8702ff7d1 */

void func_0194D0(void)
{
#include "notification_toggle_body.h" /* sha256: 7f4ac8699237defb8447f9950f804905853a31a03f4f808c7c743f2fb98be1fe */
}
