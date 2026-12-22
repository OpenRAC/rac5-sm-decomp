/* RAC5 role
 * Symbol: func_0D8B10
 * Name: UpdateMessageBox
 * Kind: inferred
 * Subsystem: HUD / Message box
 * Confidence: medium
 * Behavior: Per-frame update of the message box. While the delay in
 *   D_0020F72C runs, it lowers it and keeps the box drawn with func_0D8808 and
 *   func_0A7198. With no delay it closes the box when the queue is empty, or
 *   takes the next message from the queue when nothing blocks it, skipping
 *   four special messages while func_131668 is true, and shows it with
 *   func_0D90C0. Otherwise it counts down the prompt timer, or enables the
 *   prompt button and either confirms with func_045EC8 when button bit 0x4000
 *   is pressed or restarts the delay with func_0D9138.
 * Evidence: func_0D95D0 copies a 12-byte element out of the ring whose
 *   indices are compared here, and func_0D8EE8 clears the same state words.
 *   That the queue holds text messages is inferred from func_0D90C0, which
 *   forwards two values with a screen position.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0D8B10; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0D8B10 */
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

extern Wad *D_0023A7A8;
extern Button D_0020F750[];
extern char D_00336560[];
extern int D_0020F71C;
extern int D_0020F720;
extern int D_0020F72C;
extern int D_0020F734;
extern int D_0020F744;
extern unsigned char D_0020F748;
extern unsigned char D_0020F749;
extern int D_0020F74C;

extern void func_045EC8(void);
extern void func_0A7198(void *a, unsigned int color, unsigned char x, unsigned char y, unsigned char z, unsigned char w);
extern int func_0AF770(unsigned int index, int enable);
extern int func_0B71F8(int index);
extern void func_0D8808(unsigned int value);
extern void func_0D8AC0(void);
extern void func_0D8EE8(int quiet);
extern void func_0D90C0(void *a, void *b);
extern void func_0D9138(unsigned int a0);
extern int func_0D9530(int *p);
extern int func_0D95D0(Queue *queue, Message *out);
extern int func_130A58(int unused);
extern int func_131668(void);

static __inline__ int IsQueueEmpty(void)
{
    Queue *q = &D_0023A7A8->messages;

    return q->write == q->read;
}

void func_0D8B10(unsigned int pressed)
{
    Message message;

    D_0020F744 = 0;
    if (D_0020F72C == 0 && IsQueueEmpty())
        return;
    if (D_0020F72C != 0)
        D_0020F72C--;
    if (D_0020F72C == 0) {
        if (IsQueueEmpty()) {
            func_0D8EE8(0);
            return;
        }
        if (D_0020F748 == 0 || ((Message *)func_0D9530((int *)&D_0023A7A8->messages))->text != 0xA1D)
            D_0020F748 = 0;
        if ((D_0020F749 == 0 && func_130A58(0) == 0) || D_0020F748 != 0) {
            D_0020F748 = 0;
            func_0D95D0(&D_0023A7A8->messages, &message);
            if ((message.text == 0xA34 || message.text == 0xA37 || message.text == 0xA21 || message.text == 0xA38) && func_131668() != 0)
                return;
            D_0020F71C = message.title;
            D_0020F720 = message.text;
            func_0D90C0((void *)message.text, (void *)message.style);
            func_0D8AC0();
            return;
        }
    } else {
        func_0D8808(5);
        func_0A7198(D_00336560, 0xB0000000, 0x20, 0x20, 3, 0);
    }
    if (D_0020F734 != 0) {
        D_0020F734--;
        return;
    }
    func_0AF770(D_0020F750[D_0020F74C].event, 1);
    if (D_0020F71C != 0) {
        if (pressed & 0x4000) {
            func_045EC8();
            D_0020F744 = 1;
            func_0B71F8(1);
            D_0020F72C = 1;
        } else {
            func_0D9138(5);
        }
    }
}
