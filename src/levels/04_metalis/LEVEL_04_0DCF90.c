/* RAC5 role
 * Symbol: func_0DCF90
 * Name: UpdateMessageBox
 * Kind: inferred
 * Subsystem: HUD / Message box
 * Confidence: medium
 * Behavior: Per-frame update of the message box. While the delay in
 *   D_0021FBEC runs, it lowers it and keeps the box drawn with func_0DCC78 and
 *   func_0AB290. With no delay it closes the box when the queue is empty, or
 *   takes the next message from the queue when nothing blocks it, skipping
 *   four special messages while func_13FC68 is true, and shows it with
 *   func_0DD540. Otherwise it counts down the prompt timer, or enables the
 *   prompt button and either confirms with func_0491E0 when button bit 0x4000
 *   is pressed or restarts the delay with func_0DD5B8.
 * Evidence: func_0DDA50 copies a 12-byte element out of the ring whose
 *   indices are compared here, and func_0DD368 clears the same state words.
 *   That the queue holds text messages is inferred from func_0DD540, which
 *   forwards two values with a screen position.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0DCF90; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0DCF90 */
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

extern Wad *D_0024BBA8;
extern Button D_0021FC10[];
extern char D_00347960[];
extern int D_0021FBDC;
extern int D_0021FBE0;
extern int D_0021FBEC;
extern int D_0021FBF4;
extern int D_0021FC04;
extern unsigned char D_0021FC08;
extern unsigned char D_0021FC09;
extern int D_0021FC0C;

extern void func_0491E0(void);
extern void func_0AB290(void *a, unsigned int color, unsigned char x, unsigned char y, unsigned char z, unsigned char w);
extern int func_0B38A8(unsigned int index, int enable);
extern int func_0BB828(int index);
extern void func_0DCC78(unsigned int value);
extern void func_0DCF40(void);
extern void func_0DD368(int quiet);
extern void func_0DD540(void *a, void *b);
extern void func_0DD5B8(unsigned int a0);
extern int func_0DD9B0(int *p);
extern int func_0DDA50(Queue *queue, Message *out);
extern int func_13F078(int unused);
extern int func_13FC68(void);

static __inline__ int IsQueueEmpty(void)
{
    Queue *q = &D_0024BBA8->messages;

    return q->write == q->read;
}

void func_0DCF90(unsigned int pressed)
{
    Message message;

    D_0021FC04 = 0;
    if (D_0021FBEC == 0 && IsQueueEmpty())
        return;
    if (D_0021FBEC != 0)
        D_0021FBEC--;
    if (D_0021FBEC == 0) {
        if (IsQueueEmpty()) {
            func_0DD368(0);
            return;
        }
        if (D_0021FC08 == 0 || ((Message *)func_0DD9B0((int *)&D_0024BBA8->messages))->text != 0xA1D)
            D_0021FC08 = 0;
        if ((D_0021FC09 == 0 && func_13F078(0) == 0) || D_0021FC08 != 0) {
            D_0021FC08 = 0;
            func_0DDA50(&D_0024BBA8->messages, &message);
            if ((message.text == 0xA34 || message.text == 0xA37 || message.text == 0xA21 || message.text == 0xA38) && func_13FC68() != 0)
                return;
            D_0021FBDC = message.title;
            D_0021FBE0 = message.text;
            func_0DD540((void *)message.text, (void *)message.style);
            func_0DCF40();
            return;
        }
    } else {
        func_0DCC78(5);
        func_0AB290(D_00347960, 0xB0000000, 0x20, 0x20, 3, 0);
    }
    if (D_0021FBF4 != 0) {
        D_0021FBF4--;
        return;
    }
    func_0B38A8(D_0021FC10[D_0021FC0C].event, 1);
    if (D_0021FBDC != 0) {
        if (pressed & 0x4000) {
            func_0491E0();
            D_0021FC04 = 1;
            func_0BB828(1);
            D_0021FBEC = 1;
        } else {
            func_0DD5B8(5);
        }
    }
}
