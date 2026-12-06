extern unsigned int D_002B25C0[];
extern unsigned char D_000E10D0[];
extern unsigned char D_000E0F08[];
extern void func_099A40(unsigned int *record, unsigned int first, unsigned int second,
                        int third, int fourth, int fifth, unsigned int sixth);

#define PACKET_MODE_TABLE D_002B25C0
#define PACKET_FIRST_ADDRESS D_000E10D0
#define PACKET_LAST_ADDRESS D_000E0F08
#define PACKET_INITIALIZE func_099A40

#include "packet_control_floor.h" /* sha256: b49a9c9d90ea0f312b2570d7b12e0faecaff65601e04c6b0da340550b9c6e5aa */

void func_0E1808(unsigned int *record, int kind, int index)
{
#include "packet_control_basic_body.h" /* sha256: 73db49577fd27c62be77a2030657e0e8c5b5dccfe3fddb40c32a6d6cfe740cc1 */
}
