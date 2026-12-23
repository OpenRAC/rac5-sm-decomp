/* RAC5 role
 * Symbol: sceScfGetLocalTimefromRTC
 * Name: sceScfGetLocalTimefromRTC
 * Kind: recovered
 * Subsystem: System configuration / Clock
 * Confidence: high
 * Behavior: Converts the real-time-clock record at the pointer in place to
 *   local time. The offset in minutes is the configured time zone plus 60 when
 *   summer time is active, minus 540.
 * Evidence: It calls sceScfGetTimeZone and sceScfGetSummerTime and passes
 *   the record and the sum to the converter at 0x01EC5FD0. The constant 540 is
 *   nine hours, which matches a clock kept in Japanese time.
 * Scope: SCUS_976.15, BOOT 0x01EC6060, one placement
 */

/* USA boot 0x01EC6060, 72 bytes. */
extern int sceScfGetTimeZone(void);
extern unsigned char sceScfGetSummerTime(void);
extern void func_01EC5FD0(void *rtc, int minutes);

void sceScfGetLocalTimefromRTC(void *rtc)
{
    int timezone = sceScfGetTimeZone();
    int summer = sceScfGetSummerTime() * 60 - 540;

    func_01EC5FD0(rtc, timezone + summer);
}
