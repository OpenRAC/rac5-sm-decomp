extern unsigned int D_001DE7A0;
extern unsigned short D_001DE79E;
extern unsigned char D_001DE788;
extern int D_001FB210;
extern int func_01AFC8(int list);
extern int func_026268(int offset, int index);
extern void func_0B21F8(int *msg, int code, unsigned int value);
extern void func_026288(int offset, unsigned short value, unsigned char index);

#define NOTIFY_PHASE D_001DE7A0
#define NOTIFY_STEP D_001DE79E
#define NOTIFY_READY D_001DE788
#define NOTIFY_MESSAGE D_001FB210
#define ADVANCE_OPERATION func_01AFC8
#define READ_NOTIFY_BIT func_026268
#define POST_MESSAGE func_0B21F8
#define WRITE_NOTIFY_BIT func_026288

#include "notification_count_limit.h" /* sha256: 7ea8c34fd607c6b95753363e46d51016ebd40f20624be2f61940a4a8702ff7d1 */

void func_01A268(void)
{
#include "notification_toggle_body.h" /* sha256: 7f4ac8699237defb8447f9950f804905853a31a03f4f808c7c743f2fb98be1fe */
}
