/* RAC5 role
 * Symbol: func_0D1FD0
 * Name: UpdateMessageBox
 * Kind: inferred
 * Subsystem: HUD / Message box
 * Confidence: medium
 * Behavior: Per-frame update of the message box. While the delay in
 *   D_001F562C runs, it lowers it and keeps the box drawn with func_0D1CC8 and
 *   func_0A0850. With no delay it closes the box when the queue is empty, or
 *   takes the next message from the queue when nothing blocks it, skipping
 *   four special messages while func_129EB8 is true, and shows it with
 *   func_0D2580. Otherwise it counts down the prompt timer, or enables the
 *   prompt button and either confirms with func_043EE8 when button bit 0x4000
 *   is pressed or restarts the delay with func_0D25F8.
 * Evidence: func_0D2A90 copies a 12-byte element out of the ring whose
 *   indices are compared here, and func_0D23A8 clears the same state words.
 *   That the queue holds text messages is inferred from func_0D2580, which
 *   forwards two values with a screen position.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0D1FD0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0D1FD0 */
typedef struct {
    int title;
    int text;
    int style;
} Message;

typedef struct {
    Message slots[8];
    int write;
    int read;
} Queue;

typedef struct {
    char pad00000[0x150D4];
    Queue messages;
} Wad;

typedef struct {
    int pad00[2];
    int event;
    int pad0C[3];
} Button;

extern Wad *D_0021E128;
extern Button D_001F5650[];
extern char D_00319EE0[];
extern int D_001F561C;
extern int D_001F5620;
extern int D_001F562C;
extern int D_001F5634;
extern int D_001F5644;
extern unsigned char D_001F5648;
extern unsigned char D_001F5649;
extern int D_001F564C;

extern void func_043EE8(void);
extern void func_0A0850(void *a, unsigned int color, unsigned char x, unsigned char y, unsigned char z, unsigned char w);
extern int func_0A8E28(unsigned int index, int enable);
extern int func_0B0848(int index);
extern void func_0D1CC8(unsigned int value);
extern void func_0D1F80(void);
extern void func_0D23A8(int quiet);
extern void func_0D2580(void *a, void *b);
extern void func_0D25F8(unsigned int a0);
extern int func_0D29F0(int *p);
extern int func_0D2A90(Queue *queue, Message *out);
extern int func_1292C8(int unused);
extern int func_129EB8(void);

static __inline__ int IsQueueEmpty(void)
{
    Queue *q = &D_0021E128->messages;

    return q->write == q->read;
}

void func_0D1FD0(unsigned int pressed)
{
    Message message;

    D_001F5644 = 0;
    if (D_001F562C == 0 && IsQueueEmpty())
        return;
    if (D_001F562C != 0)
        D_001F562C--;
    if (D_001F562C == 0) {
        if (IsQueueEmpty()) {
            func_0D23A8(0);
            return;
        }
        if (D_001F5648 == 0 || ((Message *)func_0D29F0((int *)&D_0021E128->messages))->text != 0xA1D)
            D_001F5648 = 0;
        if ((D_001F5649 == 0 && func_1292C8(0) == 0) || D_001F5648 != 0) {
            D_001F5648 = 0;
            func_0D2A90(&D_0021E128->messages, &message);
            if ((message.text == 0xA34 || message.text == 0xA37 || message.text == 0xA21 || message.text == 0xA38) && func_129EB8() != 0)
                return;
            D_001F561C = message.title;
            D_001F5620 = message.text;
            func_0D2580((void *)message.text, (void *)message.style);
            func_0D1F80();
            return;
        }
    } else {
        func_0D1CC8(5);
        func_0A0850(D_00319EE0, 0xB0000000, 0x20, 0x20, 3, 0);
    }
    if (D_001F5634 != 0) {
        D_001F5634--;
        return;
    }
    func_0A8E28(D_001F5650[D_001F564C].event, 1);
    if (D_001F561C != 0) {
        if (pressed & 0x4000) {
            func_043EE8();
            D_001F5644 = 1;
            func_0B0848(1);
            D_001F562C = 1;
        } else {
            func_0D25F8(5);
        }
    }
}
