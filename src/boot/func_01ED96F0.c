/* Unlink a timer from the pending list and return its successor. */
struct TimerLink {
    struct TimerLink *next;
    struct TimerLink *previous;
};
extern struct TimerLink *D_01EFFFA8;

struct TimerLink *func_01ED96F0(struct TimerLink *timer)
{
    struct TimerLink *next = timer->next;
    if (timer->previous != 0) {
        timer->previous->next = next;
    } else {
        D_01EFFFA8 = next;
    }
    if (next != 0)
        next->previous = timer->previous;
    timer->previous = 0;
    return next;
}
