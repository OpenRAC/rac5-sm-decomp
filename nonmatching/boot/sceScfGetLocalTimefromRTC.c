/* USA boot 0x01EC6060, 72-byte RTC conversion wrapper.
 * Measured 10 December 2026: all 72 body bytes are exact after an isolated
 * SN link under sdk991111 -O2 -G0 with the GNU assembler. The daylight
 * offset is computed into its own local before it is added to the
 * timezone. Rebuilt tools; unaccepted witness.
 */
/* Convert the RTC timestamp to local time using the configured offset. */
extern int sceScfGetTimeZone(void);
extern unsigned char sceScfGetSummerTime(void);
extern void scf_rtc_convert_01EC5FD0(void *rtc, int minutes);

void sceScfGetLocalTimefromRTC(void *rtc)
{
    int timezone = sceScfGetTimeZone();
    int summer = sceScfGetSummerTime();

    int off = summer * 60 - 540;
    scf_rtc_convert_01EC5FD0(rtc, timezone + off);
}
