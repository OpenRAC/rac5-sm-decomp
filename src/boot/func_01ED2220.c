/* RAC5 role
 * Symbol: func_01ED2220
 * Name: PutSerialByte
 * Kind: descriptive
 * Subsystem: Kernel / Debug output
 * Confidence: high
 * Behavior: Waits until bit 0x8000 of the serial status register is clear,
 *   writes the low byte of the argument to the serial output register and
 *   returns the argument.
 * Evidence: The registers are the hardware addresses 0x1000F130 and
 *   0x1000F180 of the Emotion Engine serial port. func_01ED2308 calls it for
 *   every character. The original name is unknown.
 * Scope: SCUS_976.15, BOOT 0x01ED2220, one placement
 */

/* USA boot 0x01ED2220, 56 bytes. */
#define SERIAL_STATUS (*(volatile unsigned int *)0x1000F130)
#define SERIAL_OUTPUT (*(volatile unsigned char *)0x1000F180)

int func_01ED2220(int ch)
{
    while (SERIAL_STATUS & 0x8000)
        ;
    SERIAL_OUTPUT = ch;
    return ch;
}
