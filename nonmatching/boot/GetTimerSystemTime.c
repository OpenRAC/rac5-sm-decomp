/* USA SCUS_976.15 boot at 0x01ED9A30. Disables interrupts while sampling
 * the timer and reenables them only if they were enabled on entry. A pending
 * overflow causes a count reread and one extra wrap. Selectors 0 through 3
 * shift by 0, 4, 8 and 16.
 * The gnu-ee-trial route links 148/124 bytes, first difference at +0x00.
 * Reopen with an unsigned word load and a merged clock selection, followed
 * by a review of the interrupt-state result lifetime.
 */
typedef unsigned int u32;
typedef unsigned long long u64;

typedef struct {
    u32 count;
    u32 reserved[3];
    u32 mode;
} TimerRegisters;

extern volatile u64 D_01EFFF90;
extern int DIntr(void);
extern int EIntr(void);

u64 GetTimerSystemTime(void)
{
    volatile TimerRegisters *timer = (volatile TimerRegisters *)0x10001000;
    int interrupts_enabled = DIntr();
    u64 count = timer->count;
    u32 mode = timer->mode;
    u64 wraps = D_01EFFF90;
    u32 clock;
    u64 shift = 2;

    if (mode & 0x800) {
        count = timer->count;
        wraps++;
    }
    clock = mode & 3;
    if (clock == 0)
        shift = 0;
    shift <<= clock;
    count = (count | (wraps << 16)) << shift;
    if (interrupts_enabled)
        EIntr();
    return count;
}
