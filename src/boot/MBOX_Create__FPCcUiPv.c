/* Allocate a mailbox ID from slots 1 through 15. The used bit and the
 * packet layout agree with the sender and receiver. The two words after
 * the separate alignment slot stay outside this function. */
typedef struct {
    int word0;
    unsigned char byte4, byte5, byte6, byte7;
    int payload[3];
} tHigMsgPacket;

typedef struct {
    tHigMsgPacket *head;
    signed int allocated : 1;
    unsigned int reserved : 31;
} MsgBox;

extern MsgBox boxes[16];

int MBOX_Create__FPCcUiPv(const char *name, unsigned int size, void *context)
{
    int id;

    for (id = 1; id < 16 && boxes[id].allocated != 0; id++)
        ;
    if (id == 16)
        return (int)0x80000000U;
    boxes[id].head = 0;
    boxes[id].allocated = 1;
    return id;
}
