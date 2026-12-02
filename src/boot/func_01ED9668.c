/*
 * USA boot SCUS_976.15, 0x01ED9668..0x01ED96EC.
 * Reconstructed from the retail timer queue's insertion, removal and
 * callers. The queue orders deadlines as unsigned 64-bit ticks. New entries
 * follow all existing entries with the same deadline.
 *
 * SDK 991111, -O2 -G0, pinned GNU as and SN ld: 132/132 body bytes, no
 * difference. Complete boot review must account for the separate zero word
 * at 0x01ED96EC and preserve D_01EFFF90 as the timer state base.
 */
typedef unsigned long TimerTick;

/* Prefix of a 0x40-byte timer counter. */
typedef struct TimerCounter {
    struct TimerCounter *next;
    struct TimerCounter *prev;
    unsigned int id;
    unsigned int flags;
    TimerTick start;
    TimerTick elapsed;
    TimerTick alarm_ticks;
} TimerCounter;

typedef struct {
    unsigned char before_head[0x18];
    TimerCounter *head;
} TimerQueueView;

typedef char TimerCounterPrefixLayout[
    sizeof(TimerCounter *) == 4 && sizeof(unsigned int) == 4 &&
    sizeof(TimerTick) == 8 && sizeof(TimerCounter) == 0x28 ? 1 : -1
];

/* The timer operations use the state base with the queue head at +0x18. */
extern TimerQueueView D_01EFFF90;

void func_01ED9668(TimerCounter *timer)
{
    TimerTick expiry = timer->alarm_ticks + timer->start - timer->elapsed;
    TimerCounter *prev = 0;
    TimerCounter *next = D_01EFFF90.head;

    while (next != 0 && expiry >= next->alarm_ticks + next->start - next->elapsed) {
        prev = next;
        next = next->next;
    }
    timer->prev = prev;
    timer->next = next;
    if (next != 0)
        next->prev = timer;
    if (prev != 0)
        prev->next = timer;
    else
        D_01EFFF90.head = timer;
}
