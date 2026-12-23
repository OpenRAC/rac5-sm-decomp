/* RAC5 role
 * Symbol: func_01ED9F10
 * Name: RunAlarm
 * Kind: descriptive
 * Subsystem: Kernel library / Timer
 * Confidence: high
 * Behavior: Timer function of every alarm: calls the function of the alarm
 *   with an alarm number and the times. When it returns 0 the record goes back
 *   to the free list and the timer ends; any other result is the time to the
 *   next call and is returned.
 * Evidence: SetTimerAlarm and iSetTimerAlarm install this body with the
 *   alarm record as argument. _InitAlarm builds the free list D_01FE99C0. The
 *   alarm number has the form that SetTimerAlarm returns.
 * Scope: SCUS_976.15, BOOT 0x01ED9F10, one placement
 */

/* USA boot 0x01ED9F10, 92 bytes. The timer interrupt runs this body while
 * threads set and release alarms, so the timer number is volatile, as in
 * SetTimerAlarm.
 */
typedef struct AlarmRecord {
    struct AlarmRecord *next;
    volatile int timer;             /* 0x04 */
    unsigned long (*function)(int alarm, unsigned long time, unsigned long now, void *argument);
    void *argument;                 /* 0x0C */
} AlarmRecord;

extern AlarmRecord *D_01FE99C0;     /* free records */

unsigned long func_01ED9F10(int timer, unsigned long time, unsigned long now, AlarmRecord *alarm)
{
    unsigned long next = alarm->function(((int)alarm << 4) | (timer & 0xFE) | 1, time, now, alarm->argument);

    if (next == 0) {
        alarm->next = D_01FE99C0;
        D_01FE99C0 = alarm;
        alarm->timer = 0;
        return -1;
    }
    return next;
}
