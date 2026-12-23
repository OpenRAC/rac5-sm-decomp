/* RAC5 role
 * Symbol: func_01EC5E18
 * Name: ClockNextDay
 * Kind: descriptive
 * Subsystem: Clock / Local time
 * Confidence: high
 * Behavior: Moves a binary clock record one day forward. The month lengths
 *   come from a table, with 29 days for February when the year is a multiple
 *   of 4. The month and the two-digit year wrap, 99 to 0.
 * Evidence: The table holds 31, 28, 31 and so on. The body at 0x01EC5F78
 *   calls this body when the hour passes 23.
 * Scope: SCUS_976.15, BOOT 0x01EC5E18, one placement
 */

/* USA boot 0x01EC5E18, 180 bytes. */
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

void func_01EC5E18(ClockRecord *clock)
{
    char days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    clock->day++;
    if (clock->year % 4 == 0)
        days[1] = 29;
    if (days[clock->month - 1] < clock->day) {
        clock->day = 1;
        clock->month++;
        if (clock->month == 13) {
            if (clock->year == 99)
                clock->year = 0;
            else
                clock->year++;
            clock->month = 1;
        }
    }
}
