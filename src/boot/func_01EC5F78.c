/* RAC5 role
 * Symbol: func_01EC5F78
 * Name: ClockNextHour
 * Kind: descriptive
 * Subsystem: Clock / Local time
 * Confidence: high
 * Behavior: Moves a binary clock record one hour forward and to the next day
 *   after hour 23.
 * Evidence: It calls func_01EC5E18 when the hour reaches 24. The body at
 *   0x01EC5FD0 calls it once for every 60 minutes it adds.
 * Scope: SCUS_976.15, BOOT 0x01EC5F78, one placement
 */

/* USA boot 0x01EC5F78, 48 bytes. */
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

extern void func_01EC5E18(ClockRecord *clock);

void func_01EC5F78(ClockRecord *clock)
{
    clock->hour++;
    if (clock->hour == 24) {
        clock->hour = 0;
        func_01EC5E18(clock);
    }
}
