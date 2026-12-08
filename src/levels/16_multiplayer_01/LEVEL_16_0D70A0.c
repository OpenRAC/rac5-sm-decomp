extern unsigned int D_0024E240[];
extern unsigned char D_000D6900[];
extern unsigned char D_000D67C0[];
extern void func_087530(unsigned int *record, unsigned int first, unsigned int second,
                 int third, int fourth, int fifth, unsigned int sixth);

#define PACKET_MODE_TABLE D_0024E240
#define PACKET_FIRST_ADDRESS D_000D6900
#define PACKET_LAST_ADDRESS D_000D67C0
#define PACKET_INITIALIZE func_087530

#include "packet_control_floor.h" /* sha256: b49a9c9d90ea0f312b2570d7b12e0faecaff65601e04c6b0da340550b9c6e5aa */

void func_0D70A0(unsigned int *record, int kind, int index, unsigned int flag)
{
#include "packet_control_word_body.h" /* sha256: 4e1990edb8bccd6279f869a336ec5de79fa12f3fedd181f7d0178bb1a61cbf5d */
}
