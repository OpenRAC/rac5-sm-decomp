/* USA boot 0x01EC6060, 72-byte RTC conversion wrapper.
 * sdk991111 gives 9 differing words after SN linking; first difference +0x4.
 * Revisit register assignment of the RTC pointer and timezone across
 * the two calls, then recheck the named terminal converter relocation. */
/* Convert the RTC timestamp to local time using the configured offset. */
extern int sceScfGetTimeZone(void);
extern unsigned char sceScfGetSummerTime(void);
extern void scf_rtc_convert_01EC5FD0(void *rtc, int minutes);

void sceScfGetLocalTimefromRTC(void *rtc)
{
    int timezone = sceScfGetTimeZone();
    int summer = sceScfGetSummerTime();

    scf_rtc_convert_01EC5FD0(rtc, timezone + summer * 60 - 540);
}
