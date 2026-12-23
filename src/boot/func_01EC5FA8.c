/* RAC5 role
 * Symbol: func_01EC5FA8
 * Name: ClockPreviousHour
 * Kind: descriptive
 * Subsystem: Clock / Local time
 * Confidence: high
 * Behavior: Moves a binary clock record one hour back and to hour 23 of the
 *   previous day from hour 0.
 * Evidence: It calls func_01EC5ED0 when the hour is 0. The body at
 *   0x01EC5FD0 calls it once for every 60 minutes it subtracts.
 * Scope: SCUS_976.15, BOOT 0x01EC5FA8, one placement
 */

/* USA boot 0x01EC5FA8, 36 bytes. */
typedef struct {
    unsigned char status;
    unsigned char second;   /* 0x01 */
    unsigned char minute;   /* 0x02 */
    unsigned char hour;     /* 0x03 */
    unsigned char week_day;
    unsigned char day;      /* 0x05 */
    unsigned char month;    /* 0x06 */
    unsigned char year;     /* 0x07 */
} ClockRecord;

extern void func_01EC5ED0(ClockRecord *clock);

void func_01EC5FA8(ClockRecord *clock)
{
    if (clock->hour == 0) {
        clock->hour = 23;
        func_01EC5ED0(clock);
    } else {
        clock->hour--;
    }
}
