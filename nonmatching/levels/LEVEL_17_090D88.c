/* USA display-list setup. The staging cursor and control words are local to
 * the module. The counter tag and display list are named imports.
 */
struct PacketTag {
    unsigned int word[4];
};

struct PacketBuffer {
    unsigned int reserved;
    unsigned int *next;
    struct PacketTag *tag;
};

struct DisplayList {
    unsigned char pad0[0x54];
    struct PacketBuffer *buffer;
};

extern char db_dlist[];
extern struct PacketTag g_cntTag[];
extern const struct PacketTag D_00197E50;
extern unsigned int *D_00247E20;
extern int SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(int microcode) __asm__("func_090460");

static __inline__ void PacketHeader(unsigned int *start, unsigned int command,
                                    unsigned int unpack)
{
    *start = command;
    *++D_00247E20 = 0;
    *++D_00247E20 = 0;
    *++D_00247E20 = unpack;
}

static __inline__ void WriteScreenPoint(float *out, const float *point)
{
    out[0] = point[0];
    out[1] = point[1];
    out[2] = 1.0f;
}

static __inline__ void WritePosition(float *out, const float *point)
{
    out[0] = point[0];
    out[1] = point[1];
    out[2] = point[2];
    out[3] = 1.0f;
}

void func_090D88(const float *position0, const float *screen0,
              const float *position1, const float *screen1,
              const float *position3, const float *screen3,
              const float *position2, const float *screen2,
              unsigned int color)
{
    struct DisplayList *list = (struct DisplayList *)db_dlist;
    unsigned int *packet;
    struct PacketBuffer *buffer;

    SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(3);
    *list->buffer->tag = g_cntTag[0];
    packet = list->buffer->next;
    color = ((color >> 1) & 0x7F000000U) | (color & 0x00FFFFFFU);

    D_00247E20 = packet;
    PacketHeader(packet, 0x01000404U, 0x6C018000U);
    packet += 4;
    *(struct PacketTag *)packet = D_00197E50;
    packet += 4;

    D_00247E20 = packet;
    PacketHeader(packet, 0x01000103U, 0x68048001U);
    packet += 4;
    WriteScreenPoint((float *)packet, screen0);
    WriteScreenPoint((float *)(packet + 3), screen1);
    WriteScreenPoint((float *)(packet + 6), screen2);
    WriteScreenPoint((float *)(packet + 9), screen3);
    packet += 12;

    D_00247E20 = packet;
    PacketHeader(packet, 0x01000103U, 0x6E048002U);
    packet[7] = color;
    packet[4] = color;
    packet[5] = color;
    packet[6] = color;
    D_00247E20 = packet + 8;
    PacketHeader(packet + 8, 0, 0x6C048003U);

    WritePosition((float *)(packet + 12), position0);
    WritePosition((float *)(packet + 16), position1);
    WritePosition((float *)(packet + 20), position2);
    WritePosition((float *)(packet + 24), position3);

    D_00247E20 = packet + 28;
    packet[28] = 0x01000404U;
    *++D_00247E20 = 0x13000000U;
    *++D_00247E20 = 0;
    *++D_00247E20 = 0x17000000U;
    ++D_00247E20;
    list->buffer->next = packet + 32;

    buffer = list->buffer;
    *(unsigned short *)buffer->tag =
        (unsigned short)((((char *)buffer->next - (char *)buffer->tag) >> 4) - 1);
    buffer->tag = (struct PacketTag *)buffer->next;
    buffer->next += 4;
}

/* Pinned GNU EE yields 944 of 948 bytes and first differs at +0x0.
 * Retry when a qualified profile reproduces the original 128-bit
 * callee-save slots and 64-bit return-address slot in EE nonleaf code.
 */
