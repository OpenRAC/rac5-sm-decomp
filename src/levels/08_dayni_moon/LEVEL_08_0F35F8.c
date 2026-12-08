extern unsigned int D_002E7040[];
extern unsigned char D_000F2E58[];
extern unsigned char D_000F2D18[];
extern void func_09E868(unsigned int *record, unsigned int first, unsigned int second,
                 int third, int fourth, int fifth, unsigned int sixth);

#define PACKET_MODE_TABLE D_002E7040
#define PACKET_FIRST_ADDRESS D_000F2E58
#define PACKET_LAST_ADDRESS D_000F2D18
#define PACKET_INITIALIZE func_09E868

#include "packet_control_floor.h" /* sha256: b49a9c9d90ea0f312b2570d7b12e0faecaff65601e04c6b0da340550b9c6e5aa */

void func_0F35F8(unsigned int *record, int kind, int index, unsigned int flag)
{
#include "packet_control_word_body.h" /* sha256: 4e1990edb8bccd6279f869a336ec5de79fa12f3fedd181f7d0178bb1a61cbf5d */
}
