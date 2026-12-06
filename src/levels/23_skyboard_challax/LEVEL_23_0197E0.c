extern unsigned int D_001C2820;
extern unsigned short D_001C281E;
extern unsigned char D_001C2808;
extern int D_001DF490;
extern int func_01A540(int list);
extern int func_025280(int offset, int index);
extern void func_0AAA18(int *msg, int code, unsigned int value);
extern void func_0252A0(int offset, unsigned short value, unsigned char index);

#define NOTIFY_PHASE D_001C2820
#define NOTIFY_STEP D_001C281E
#define NOTIFY_READY D_001C2808
#define NOTIFY_MESSAGE D_001DF490
#define ADVANCE_OPERATION func_01A540
#define READ_NOTIFY_BIT func_025280
#define POST_MESSAGE func_0AAA18
#define WRITE_NOTIFY_BIT func_0252A0

#include "notification_count_limit.h" /* sha256: 7ea8c34fd607c6b95753363e46d51016ebd40f20624be2f61940a4a8702ff7d1 */

void func_0197E0(void)
{
#include "notification_toggle_body.h" /* sha256: 7f4ac8699237defb8447f9950f804905853a31a03f4f808c7c743f2fb98be1fe */
}
