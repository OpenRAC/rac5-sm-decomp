/* RAC5 role
 * Symbol: func_01ED2308
 * Name: PutSerialText
 * Kind: descriptive
 * Subsystem: Kernel / Debug output
 * Confidence: high
 * Behavior: Writes one character to the serial port. A line feed is sent as
 *   a carriage return followed by a line feed.
 * Evidence: The body compares its argument with the line feed character and
 *   hands both characters to func_01ED2220, which writes the serial output
 *   register. The output function of kprintf calls it. The original name is
 *   unknown.
 * Scope: SCUS_976.15, BOOT 0x01ED2308, one placement
 */

/* USA boot 0x01ED2308, 52 bytes. */
extern int func_01ED2220(int ch);

void func_01ED2308(int ch)
{
    if (ch == '\n') {
        func_01ED2220('\r');
        func_01ED2220('\n');
    } else {
        func_01ED2220(ch);
    }
}
