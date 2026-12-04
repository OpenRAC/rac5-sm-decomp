/* USA boot SCUS_976.15 at 0x01ED2220 (56 bytes).
 * Polls the serial status word until bit 15 clears, sends the low byte,
 * and returns the original integer.
 * The sdk991111 compiler (-O2 -G0) and pinned GNU assembler link 60 bytes
 * with the first difference at +0x30. The byte store precedes the return.
 * Revisit with a measured delay-slot scheduling route that preserves
 * the volatile MMIO access and the status polling loop.
 */
#define SIO_STATUS (*(volatile unsigned int *)0x1000F130)
#define SIO_TRANSMIT (*(volatile unsigned char *)0x1000F180)

int func_01ED2220(int value)
{
    while (SIO_STATUS & 0x8000) {
    }

    SIO_TRANSMIT = (unsigned char)value;
    return value;
}
