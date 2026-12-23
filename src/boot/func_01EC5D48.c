/* RAC5 role
 * Symbol: func_01EC5D48
 * Name: ClockToBinary
 * Kind: descriptive
 * Subsystem: Clock / Local time
 * Confidence: high
 * Behavior: Converts year, month, day, hour, minute and second of a clock
 *   record from packed decimal to binary in place.
 * Evidence: It calls func_01EC5D28 for the bytes at 7, 6, 5, 3, 2 and 1. The
 *   body at 0x01EC5FD0 runs it before its calculation. The order of the fields
 *   follows from the carries in the body at 0x01EC5E18.
 * Scope: SCUS_976.15, BOOT 0x01EC5D48, one placement
 */

/* USA boot 0x01EC5D48, 104 bytes. */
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

extern unsigned char func_01EC5D28(unsigned char value);

void func_01EC5D48(ClockRecord *clock)
{
    clock->year = func_01EC5D28(clock->year);
    clock->month = func_01EC5D28(clock->month);
    clock->day = func_01EC5D28(clock->day);
    clock->hour = func_01EC5D28(clock->hour);
    clock->minute = func_01EC5D28(clock->minute);
    clock->second = func_01EC5D28(clock->second);
}
