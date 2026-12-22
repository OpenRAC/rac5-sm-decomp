/* RAC5 role
 * Symbol: func_0D76D0
 * Name: UpdateMessageBox
 * Kind: inferred
 * Subsystem: HUD / Message box
 * Confidence: medium
 * Behavior: Per-frame update of the message box. While the delay in
 *   D_0020672C runs, it lowers it and keeps the box drawn with func_0D73C8 and
 *   func_0A6080. With no delay it closes the box when the queue is empty, or
 *   takes the next message from the queue when nothing blocks it, skipping
 *   four special messages while func_1337E8 is true, and shows it with
 *   func_0D7C80. Otherwise it counts down the prompt timer, or enables the
 *   prompt button and either confirms with func_0477C0 when button bit 0x4000
 *   is pressed or restarts the delay with func_0D7CF8.
 * Evidence: func_0D8190 copies a 12-byte element out of the ring whose
 *   indices are compared here, and func_0D7AA8 clears the same state words.
 *   That the queue holds text messages is inferred from func_0D7C80, which
 *   forwards two values with a screen position.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0D76D0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0D76D0 */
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

extern Wad *D_002313A8;
extern Button D_00206750[];
extern char D_0032D160[];
extern int D_0020671C;
extern int D_00206720;
extern int D_0020672C;
extern int D_00206734;
extern int D_00206744;
extern unsigned char D_00206748;
extern unsigned char D_00206749;
extern int D_0020674C;

extern void func_0477C0(void);
extern void func_0A6080(void *a, unsigned int color, unsigned char x, unsigned char y, unsigned char z, unsigned char w);
extern int func_0AE658(unsigned int index, int enable);
extern int func_0B6020(int index);
extern void func_0D73C8(unsigned int value);
extern void func_0D7680(void);
extern void func_0D7AA8(int quiet);
extern void func_0D7C80(void *a, void *b);
extern void func_0D7CF8(unsigned int a0);
extern int func_0D80F0(int *p);
extern int func_0D8190(Queue *queue, Message *out);
extern int func_132BF8(int unused);
extern int func_1337E8(void);

static __inline__ int IsQueueEmpty(void)
{
    Queue *q = &D_002313A8->messages;

    return q->write == q->read;
}

void func_0D76D0(unsigned int pressed)
{
    Message message;

    D_00206744 = 0;
    if (D_0020672C == 0 && IsQueueEmpty())
        return;
    if (D_0020672C != 0)
        D_0020672C--;
    if (D_0020672C == 0) {
        if (IsQueueEmpty()) {
            func_0D7AA8(0);
            return;
        }
        if (D_00206748 == 0 || ((Message *)func_0D80F0((int *)&D_002313A8->messages))->text != 0xA1D)
            D_00206748 = 0;
        if ((D_00206749 == 0 && func_132BF8(0) == 0) || D_00206748 != 0) {
            D_00206748 = 0;
            func_0D8190(&D_002313A8->messages, &message);
            if ((message.text == 0xA34 || message.text == 0xA37 || message.text == 0xA21 || message.text == 0xA38) && func_1337E8() != 0)
                return;
            D_0020671C = message.title;
            D_00206720 = message.text;
            func_0D7C80((void *)message.text, (void *)message.style);
            func_0D7680();
            return;
        }
    } else {
        func_0D73C8(5);
        func_0A6080(D_0032D160, 0xB0000000, 0x20, 0x20, 3, 0);
    }
    if (D_00206734 != 0) {
        D_00206734--;
        return;
    }
    func_0AE658(D_00206750[D_0020674C].event, 1);
    if (D_0020671C != 0) {
        if (pressed & 0x4000) {
            func_0477C0();
            D_00206744 = 1;
            func_0B6020(1);
            D_0020672C = 1;
        } else {
            func_0D7CF8(5);
        }
    }
}
