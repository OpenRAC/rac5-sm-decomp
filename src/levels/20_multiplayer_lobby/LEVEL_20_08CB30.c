#include "slot_reset_record.h" /* sha256: 639221c15dbda075ba06d79fc99bc17b8c090551a0bd09c20b94a69100a8314d */

extern struct SlotResetRecord D_00199BA0[];
extern unsigned char D_0010CA18[];
extern int D_0010C9E0[];
extern int D_0010C9F0[];
extern unsigned char D_0010CA20[];
extern int D_0010CA30[];

#define SLOT_RECORDS D_00199BA0
#define SLOT_ACTIVE D_0010CA18
#define SLOT_FIRST_WORDS D_0010C9E0
#define SLOT_SECOND_WORDS D_0010C9F0
#define SLOT_FLAGS D_0010CA20
#define SLOT_LAST_WORDS D_0010CA30

void func_08CB30(int idx)
{
#include "slot_reset_body.h" /* sha256: 0551363598f15a03650744c9254af10133e6b5858c282b6b2e8cdcedb7834f27 */
}
