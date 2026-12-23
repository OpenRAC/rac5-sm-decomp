/* RAC5 role
 * Symbol: func_01EC5ED0
 * Name: ClockPreviousDay
 * Kind: descriptive
 * Subsystem: Clock / Local time
 * Confidence: high
 * Behavior: Moves a binary clock record one day back. When the day reaches 0
 *   it takes the last day of the previous month from a table, with 29 days for
 *   February when the year is a multiple of 4. The month and the two-digit
 *   year wrap, 0 to 99.
 * Evidence: The table holds the twelve month lengths. The body at 0x01EC5FA8
 *   calls this body when the hour falls below 0.
 * Scope: SCUS_976.15, BOOT 0x01EC5ED0, one placement
 */

/* USA boot 0x01EC5ED0, 164 bytes. */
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

void func_01EC5ED0(ClockRecord *clock)
{
    char days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    clock->day--;
    if (clock->year % 4 == 0)
        days[1] = 29;
    if (clock->day == 0) {
        clock->month--;
        if (clock->month == 0) {
            if (clock->year == 0)
                clock->year = 99;
            else
                clock->year--;
            clock->month = 12;
        }
        clock->day = days[clock->month - 1];
    }
}
