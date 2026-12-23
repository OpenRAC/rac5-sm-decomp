/* RAC5 role
 * Symbol: func_01EC5FD0
 * Name: AddMinutesToClock
 * Kind: descriptive
 * Subsystem: System configuration / Clock
 * Confidence: high
 * Behavior: Adds a signed number of minutes to a clock record in packed
 *   decimal. It converts the record to binary, moves the hour on or back once
 *   for every 60 minutes that leave the range, stores the minute and converts
 *   the record back.
 * Evidence: func_01EC5D48 and func_01EC5DB0 convert the six fields of the
 *   record in both directions. func_01EC5F78 and func_01EC5FA8 step the hour.
 *   sceScfGetLocalTimefromRTC calls it with the offset of the time zone. The
 *   original name is unknown.
 * Scope: SCUS_976.15, BOOT 0x01EC5FD0, one placement
 */

/* USA boot 0x01EC5FD0, 140 bytes. */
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

extern void func_01EC5D48(ClockRecord *clock);
extern void func_01EC5DB0(ClockRecord *clock);
extern void func_01EC5F78(ClockRecord *clock);
extern void func_01EC5FA8(ClockRecord *clock);

void func_01EC5FD0(ClockRecord *clock, int minutes)
{
    int total;

    func_01EC5D48(clock);
    total = clock->minute + minutes;
    if (total >= 0) {
        while (total >= 60) {
            total -= 60;
            func_01EC5F78(clock);
        }
        clock->minute = total;
    } else {
        while (total < 0) {
            total += 60;
            func_01EC5FA8(clock);
        }
        clock->minute = total;
    }
    func_01EC5DB0(clock);
}
