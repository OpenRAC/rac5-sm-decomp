extern unsigned int D_002B2C40[];
extern unsigned char D_000DB5F8[];
extern unsigned char D_000DB430[];
extern void func_096578(unsigned int *record, unsigned int first, unsigned int second,
                        int third, int fourth, int fifth, unsigned int sixth);

#define PACKET_MODE_TABLE D_002B2C40
#define PACKET_FIRST_ADDRESS D_000DB5F8
#define PACKET_LAST_ADDRESS D_000DB430
#define PACKET_INITIALIZE func_096578

#include "packet_control_floor.h" /* sha256: b49a9c9d90ea0f312b2570d7b12e0faecaff65601e04c6b0da340550b9c6e5aa */

void func_0DBD30(unsigned int *record, int kind, int index)
{
#include "packet_control_basic_body.h" /* sha256: 73db49577fd27c62be77a2030657e0e8c5b5dccfe3fddb40c32a6d6cfe740cc1 */
}
