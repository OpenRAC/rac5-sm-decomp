/* RAC5 role
 * Symbol: UTIL_DrawFlatShadedRect__FssssUiUi
 * Name: QueueFlatShadedRectangle
 * Kind: descriptive
 * Subsystem: Graphics / Display list
 * Confidence: medium
 * Behavior: Queues four corners of a flat rectangle with a shared depth and packed
 *   color, then advances the display list.
 * Evidence: The four coordinate triples use the origin and signed size. The cursor
 *   difference sets the packet length. The exact packet layout remains under
 *   review.
 * Scope: SCUS_976.15, BOOT 0x01E8BDF0, one provisional placement
 */

/* USA BOOT 0x01E8BDF0, 1168 bytes. Activate microcode 0, then queue a
 * flat rectangle. MCP_DrawRectangleSimpleArea supplies x, y, width, height,
 * colour and depth. The origins are zero-extended and the deltas are signed.
 * The packet cursor advances by quadwords while the shared cursor fills
 * the remaining words in each command.
 *
 * Isolated SN link with pinned -O2 -G0 and GNU as produces 1152 bytes.
 * 287 words differ including the size gap, starting at offset zero.
 * Revisit when another packet writer establishes the GIF tag layout and
 * the alignment of the two cursors. Provisional types, no matching credit.
 */

typedef struct {
    unsigned long long loops:15, end:1, reserved:30, pre:1, primitive:11,
                       format:2, registers:4;
    unsigned long long layout;
} __attribute__((packed)) DLIB_GIFTAG;

extern char db_dlist[];
extern unsigned int *D_01F7E3F8;
extern char D_01FD3360[];
extern unsigned char D_01EF5701[];

extern int SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(int);

void UTIL_DrawFlatShadedRect__FssssUiUi(short a, short b, short c, short d,
                                        unsigned u0, unsigned u1)
{
    int *list;
    unsigned int *q;
    float *v;
    DLIB_GIFTAG tag = {0};
    unsigned int cfg;
    unsigned int p;
    float fa, fb;

    SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(0);

    cfg = D_01EF5701[0] * 64;
    cfg |= 268;
    cfg &= 0x7FF;
    tag.loops = 4;
    tag.end = 1;
    tag.pre = 1;
    tag.primitive = cfg;
    tag.registers = 3;
    tag.layout = 0x413;

    fa = (float)(unsigned short)a;
    fb = (float)(unsigned short)b;
    list = *(int **)(db_dlist + 0x54);
    p = ((u0 >> 1) & 0x7F000000u) | (u0 & 0x00FFFFFFu);
    *(DLIB_GIFTAG *)list[2] = *(DLIB_GIFTAG *)D_01FD3360;

    q = (unsigned int *)list[1];
    D_01F7E3F8 = q;
    q[0] = 0x01000404;
    q += 4;
    *++D_01F7E3F8 = 0;
    *++D_01F7E3F8 = 0;
    *++D_01F7E3F8 = 0x6C018000;
    *(DLIB_GIFTAG *)q = tag;
    q += 4;
    D_01F7E3F8 = q;
    q[0] = 0x01000103;
    q += 4;
    *++D_01F7E3F8 = 0;
    *++D_01F7E3F8 = 0;
    *++D_01F7E3F8 = 0x6E048002;
    q[0] = q[1] = q[2] = q[3] = p;
    q += 4;
    D_01F7E3F8 = q;
    q[0] = 0;
    q += 4;
    *++D_01F7E3F8 = 0;
    *++D_01F7E3F8 = 0;
    *++D_01F7E3F8 = 0x68048003;

    v = (float *)q;
    v[0] = fa;
    v[1] = fb;
    v[2] = (float)u1;
    v[3] = (float)((unsigned short)a + (short)c);
    v[4] = fb;
    v[5] = (float)u1;
    v[6] = fa;
    v[7] = (float)((unsigned short)b + (short)d);
    v[8] = (float)u1;
    v[9] = (float)((unsigned short)a + (short)c);
    v[10] = (float)((unsigned short)b + (short)d);
    v[11] = (float)u1;

    q = (unsigned int *)(v + 12);
    D_01F7E3F8 = q;
    q[0] = 0x01000404;
    q += 4;
    *++D_01F7E3F8 = 0;
    *++D_01F7E3F8 = 0;
    *++D_01F7E3F8 = 0x17000000;
    ++D_01F7E3F8;
    list[1] = (int)q;
    *(unsigned short *)list[2] = (list[1] - list[2]) / 16 - 1;
    list[2] = list[1];
    list[1] += 16;
}
