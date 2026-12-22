/* RAC5 role
 * Symbol: func_0C6308
 * Name: UpdateMessageBox
 * Kind: inferred
 * Subsystem: HUD / Message box
 * Confidence: medium
 * Behavior: Per-frame update of the message box. While the delay in
 *   D_001A7BDC runs, it lowers it and keeps the box drawn with func_0C6000 and
 *   func_094708. With no delay it closes the box when the queue is empty, or
 *   takes the next message from the queue when nothing blocks it, skipping
 *   four special messages while func_10FAD0 is true, and shows it with
 *   func_0C68B8. Otherwise it counts down the prompt timer, or enables the
 *   prompt button and either confirms with func_042AF8 when button bit 0x4000
 *   is pressed or restarts the delay with func_0C6930.
 * Evidence: func_0C6DC8 copies a 12-byte element out of the ring whose
 *   indices are compared here, and func_0C66E0 clears the same state words.
 *   That the queue holds text messages is inferred from func_0C68B8, which
 *   forwards two values with a screen position.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0C6308; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0C6308 */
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

extern Wad *D_001D13A8;
extern Button D_001A7C00[];
extern char D_0026C4E0[];
extern int D_001A7BCC;
extern int D_001A7BD0;
extern int D_001A7BDC;
extern int D_001A7BE4;
extern int D_001A7BF4;
extern unsigned char D_001A7BF8;
extern unsigned char D_001A7BF9;
extern int D_001A7BFC;

extern void func_042AF8(void);
extern void func_094708(void *a, unsigned int color, unsigned char x, unsigned char y, unsigned char z, unsigned char w);
extern int func_09C240(unsigned int index, int enable);
extern int func_0A4590(int index);
extern void func_0C6000(unsigned int value);
extern void func_0C62B8(void);
extern void func_0C66E0(int quiet);
extern void func_0C68B8(void *a, void *b);
extern void func_0C6930(unsigned int a0);
extern int func_0C6D28(int *p);
extern int func_0C6DC8(Queue *queue, Message *out);
extern int func_10EFF0(int unused);
extern int func_10FAD0(void);

static __inline__ int IsQueueEmpty(void)
{
    Queue *q = &D_001D13A8->messages;

    return q->write == q->read;
}

void func_0C6308(unsigned int pressed)
{
    Message message;

    D_001A7BF4 = 0;
    if (D_001A7BDC == 0 && IsQueueEmpty())
        return;
    if (D_001A7BDC != 0)
        D_001A7BDC--;
    if (D_001A7BDC == 0) {
        if (IsQueueEmpty()) {
            func_0C66E0(0);
            return;
        }
        if (D_001A7BF8 == 0 || ((Message *)func_0C6D28((int *)&D_001D13A8->messages))->text != 0xA1D)
            D_001A7BF8 = 0;
        if ((D_001A7BF9 == 0 && func_10EFF0(0) == 0) || D_001A7BF8 != 0) {
            D_001A7BF8 = 0;
            func_0C6DC8(&D_001D13A8->messages, &message);
            if ((message.text == 0xA34 || message.text == 0xA37 || message.text == 0xA21 || message.text == 0xA38) && func_10FAD0() != 0)
                return;
            D_001A7BCC = message.title;
            D_001A7BD0 = message.text;
            func_0C68B8((void *)message.text, (void *)message.style);
            func_0C62B8();
            return;
        }
    } else {
        func_0C6000(5);
        func_094708(D_0026C4E0, 0xB0000000, 0x20, 0x20, 3, 0);
    }
    if (D_001A7BE4 != 0) {
        D_001A7BE4--;
        return;
    }
    func_09C240(D_001A7C00[D_001A7BFC].event, 1);
    if (D_001A7BCC != 0) {
        if (pressed & 0x4000) {
            func_042AF8();
            D_001A7BF4 = 1;
            func_0A4590(1);
            D_001A7BDC = 1;
        } else {
            func_0C6930(5);
        }
    }
}
