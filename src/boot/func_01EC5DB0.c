/* RAC5 role
 * Symbol: func_01EC5DB0
 * Name: ClockToPackedDecimal
 * Kind: descriptive
 * Subsystem: Clock / Local time
 * Confidence: high
 * Behavior: Converts year, month, day, hour, minute and second of a clock
 *   record from binary to packed decimal in place.
 * Evidence: It calls func_01EC5CF8 for the bytes at 7, 6, 5, 3, 2 and 1. The
 *   body at 0x01EC5FD0 ends with it.
 * Scope: SCUS_976.15, BOOT 0x01EC5DB0, one placement
 */

/* USA boot 0x01EC5DB0, 104 bytes. */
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

extern unsigned char func_01EC5CF8(unsigned char value);

void func_01EC5DB0(ClockRecord *clock)
{
    clock->year = func_01EC5CF8(clock->year);
    clock->month = func_01EC5CF8(clock->month);
    clock->day = func_01EC5CF8(clock->day);
    clock->hour = func_01EC5CF8(clock->hour);
    clock->minute = func_01EC5CF8(clock->minute);
    clock->second = func_01EC5CF8(clock->second);
}
