/* RAC5 role
 * Symbol: func_0C66A0
 * Name: UpdateMessageBox
 * Kind: inferred
 * Subsystem: HUD / Message box
 * Confidence: medium
 * Behavior: Per-frame update of the message box. While the delay in
 *   D_001B575C runs, it lowers it and keeps the box drawn with func_0C6398 and
 *   func_094AA0. With no delay it closes the box when the queue is empty, or
 *   takes the next message from the queue when nothing blocks it, skipping
 *   four special messages while func_110BF8 is true, and shows it with
 *   func_0C6C50. Otherwise it counts down the prompt timer, or enables the
 *   prompt button and either confirms with func_042528 when button bit 0x4000
 *   is pressed or restarts the delay with func_0C6CC8.
 * Evidence: func_0C7160 copies a 12-byte element out of the ring whose
 *   indices are compared here, and func_0C6A78 clears the same state words.
 *   That the queue holds text messages is inferred from func_0C6C50, which
 *   forwards two values with a screen position.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0C66A0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0C66A0 */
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

extern Wad *D_001E0228;
extern Button D_001B5780[];
extern char D_0027B360[];
extern int D_001B574C;
extern int D_001B5750;
extern int D_001B575C;
extern int D_001B5764;
extern int D_001B5774;
extern unsigned char D_001B5778;
extern unsigned char D_001B5779;
extern int D_001B577C;

extern void func_042528(void);
extern void func_094AA0(void *a, unsigned int color, unsigned char x, unsigned char y, unsigned char z, unsigned char w);
extern int func_09C5D8(unsigned int index, int enable);
extern int func_0A4928(int index);
extern void func_0C6398(unsigned int value);
extern void func_0C6650(void);
extern void func_0C6A78(int quiet);
extern void func_0C6C50(void *a, void *b);
extern void func_0C6CC8(unsigned int a0);
extern int func_0C70C0(int *p);
extern int func_0C7160(Queue *queue, Message *out);
extern int func_110118(int unused);
extern int func_110BF8(void);

static __inline__ int IsQueueEmpty(void)
{
    Queue *q = &D_001E0228->messages;

    return q->write == q->read;
}

void func_0C66A0(unsigned int pressed)
{
    Message message;

    D_001B5774 = 0;
    if (D_001B575C == 0 && IsQueueEmpty())
        return;
    if (D_001B575C != 0)
        D_001B575C--;
    if (D_001B575C == 0) {
        if (IsQueueEmpty()) {
            func_0C6A78(0);
            return;
        }
        if (D_001B5778 == 0 || ((Message *)func_0C70C0((int *)&D_001E0228->messages))->text != 0xA1D)
            D_001B5778 = 0;
        if ((D_001B5779 == 0 && func_110118(0) == 0) || D_001B5778 != 0) {
            D_001B5778 = 0;
            func_0C7160(&D_001E0228->messages, &message);
            if ((message.text == 0xA34 || message.text == 0xA37 || message.text == 0xA21 || message.text == 0xA38) && func_110BF8() != 0)
                return;
            D_001B574C = message.title;
            D_001B5750 = message.text;
            func_0C6C50((void *)message.text, (void *)message.style);
            func_0C6650();
            return;
        }
    } else {
        func_0C6398(5);
        func_094AA0(D_0027B360, 0xB0000000, 0x20, 0x20, 3, 0);
    }
    if (D_001B5764 != 0) {
        D_001B5764--;
        return;
    }
    func_09C5D8(D_001B5780[D_001B577C].event, 1);
    if (D_001B574C != 0) {
        if (pressed & 0x4000) {
            func_042528();
            D_001B5774 = 1;
            func_0A4928(1);
            D_001B575C = 1;
        } else {
            func_0C6CC8(5);
        }
    }
}
