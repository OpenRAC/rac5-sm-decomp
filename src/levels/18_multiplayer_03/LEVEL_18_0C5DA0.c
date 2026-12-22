/* RAC5 role
 * Symbol: func_0C5DA0
 * Name: UpdateMessageBox
 * Kind: inferred
 * Subsystem: HUD / Message box
 * Confidence: medium
 * Behavior: Per-frame update of the message box. While the delay in
 *   D_001B5A5C runs, it lowers it and keeps the box drawn with func_0C5A98 and
 *   func_094220. With no delay it closes the box when the queue is empty, or
 *   takes the next message from the queue when nothing blocks it, skipping
 *   four special messages while func_10F208 is true, and shows it with
 *   func_0C6350. Otherwise it counts down the prompt timer, or enables the
 *   prompt button and either confirms with func_041AD8 when button bit 0x4000
 *   is pressed or restarts the delay with func_0C63C8.
 * Evidence: func_0C6860 copies a 12-byte element out of the ring whose
 *   indices are compared here, and func_0C6178 clears the same state words.
 *   That the queue holds text messages is inferred from func_0C6350, which
 *   forwards two values with a screen position.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0C5DA0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0C5DA0 */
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

extern Wad *D_001E0428;
extern Button D_001B5A80[];
extern char D_0027B560[];
extern int D_001B5A4C;
extern int D_001B5A50;
extern int D_001B5A5C;
extern int D_001B5A64;
extern int D_001B5A74;
extern unsigned char D_001B5A78;
extern unsigned char D_001B5A79;
extern int D_001B5A7C;

extern void func_041AD8(void);
extern void func_094220(void *a, unsigned int color, unsigned char x, unsigned char y, unsigned char z, unsigned char w);
extern int func_09BD58(unsigned int index, int enable);
extern int func_0A40A8(int index);
extern void func_0C5A98(unsigned int value);
extern void func_0C5D50(void);
extern void func_0C6178(int quiet);
extern void func_0C6350(void *a, void *b);
extern void func_0C63C8(unsigned int a0);
extern int func_0C67C0(int *p);
extern int func_0C6860(Queue *queue, Message *out);
extern int func_10E728(int unused);
extern int func_10F208(void);

static __inline__ int IsQueueEmpty(void)
{
    Queue *q = &D_001E0428->messages;

    return q->write == q->read;
}

void func_0C5DA0(unsigned int pressed)
{
    Message message;

    D_001B5A74 = 0;
    if (D_001B5A5C == 0 && IsQueueEmpty())
        return;
    if (D_001B5A5C != 0)
        D_001B5A5C--;
    if (D_001B5A5C == 0) {
        if (IsQueueEmpty()) {
            func_0C6178(0);
            return;
        }
        if (D_001B5A78 == 0 || ((Message *)func_0C67C0((int *)&D_001E0428->messages))->text != 0xA1D)
            D_001B5A78 = 0;
        if ((D_001B5A79 == 0 && func_10E728(0) == 0) || D_001B5A78 != 0) {
            D_001B5A78 = 0;
            func_0C6860(&D_001E0428->messages, &message);
            if ((message.text == 0xA34 || message.text == 0xA37 || message.text == 0xA21 || message.text == 0xA38) && func_10F208() != 0)
                return;
            D_001B5A4C = message.title;
            D_001B5A50 = message.text;
            func_0C6350((void *)message.text, (void *)message.style);
            func_0C5D50();
            return;
        }
    } else {
        func_0C5A98(5);
        func_094220(D_0027B560, 0xB0000000, 0x20, 0x20, 3, 0);
    }
    if (D_001B5A64 != 0) {
        D_001B5A64--;
        return;
    }
    func_09BD58(D_001B5A80[D_001B5A7C].event, 1);
    if (D_001B5A4C != 0) {
        if (pressed & 0x4000) {
            func_041AD8();
            D_001B5A74 = 1;
            func_0A40A8(1);
            D_001B5A5C = 1;
        } else {
            func_0C63C8(5);
        }
    }
}
