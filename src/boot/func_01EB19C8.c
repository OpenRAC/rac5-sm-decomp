/* RAC5 role
 * Symbol: func_01EB19C8
 * Name: GetReadBufferSize
 * Kind: descriptive
 * Subsystem: Bink / File reader
 * Confidence: high
 * Behavior: Rounds a requested read buffer size up to a whole number of
 *   4096-byte blocks and returns it.
 * Evidence: BinkFileOpen installs it in the third slot of the file reader;
 *   BinkOpen passes the wanted buffer size there. The file reader also reads
 *   in blocks of 4096 bytes.
 * Scope: SCUS_976.15, BOOT 0x01EB19C8, one placement
 */

/* USA boot 0x01EB19C8, 16 bytes. */
typedef struct BinkIo BinkIo;

unsigned int func_01EB19C8(BinkIo *io, unsigned int size)
{
    return (size + 4095) / 4096 * 4096;
}
