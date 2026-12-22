/* RAC5 role
 * Symbol: func_0D4980
 * Name: UpdateMessageBox
 * Kind: inferred
 * Subsystem: HUD / Message box
 * Confidence: medium
 * Behavior: Per-frame update of the message box. While the delay in
 *   D_001F052C runs, it lowers it and keeps the box drawn with func_0D4678 and
 *   func_0A3330. With no delay it closes the box when the queue is empty, or
 *   takes the next message from the queue when nothing blocks it, skipping
 *   four special messages while func_12C780 is true, and shows it with
 *   func_0D4F30. Otherwise it counts down the prompt timer, or enables the
 *   prompt button and either confirms with func_043CA0 when button bit 0x4000
 *   is pressed or restarts the delay with func_0D4FA8.
 * Evidence: func_0D5440 copies a 12-byte element out of the ring whose
 *   indices are compared here, and func_0D4D58 clears the same state words.
 *   That the queue holds text messages is inferred from func_0D4F30, which
 *   forwards two values with a screen position.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0D4980; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0D4980 */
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

extern Wad *D_00218B28;
extern Button D_001F0550[];
extern char D_003148E0[];
extern int D_001F051C;
extern int D_001F0520;
extern int D_001F052C;
extern int D_001F0534;
extern int D_001F0544;
extern unsigned char D_001F0548;
extern unsigned char D_001F0549;
extern int D_001F054C;

extern void func_043CA0(void);
extern void func_0A3330(void *a, unsigned int color, unsigned char x, unsigned char y, unsigned char z, unsigned char w);
extern int func_0AB908(unsigned int index, int enable);
extern int func_0B32D0(int index);
extern void func_0D4678(unsigned int value);
extern void func_0D4930(void);
extern void func_0D4D58(int quiet);
extern void func_0D4F30(void *a, void *b);
extern void func_0D4FA8(unsigned int a0);
extern int func_0D53A0(int *p);
extern int func_0D5440(Queue *queue, Message *out);
extern int func_12BB90(int unused);
extern int func_12C780(void);

static __inline__ int IsQueueEmpty(void)
{
    Queue *q = &D_00218B28->messages;

    return q->write == q->read;
}

void func_0D4980(unsigned int pressed)
{
    Message message;

    D_001F0544 = 0;
    if (D_001F052C == 0 && IsQueueEmpty())
        return;
    if (D_001F052C != 0)
        D_001F052C--;
    if (D_001F052C == 0) {
        if (IsQueueEmpty()) {
            func_0D4D58(0);
            return;
        }
        if (D_001F0548 == 0 || ((Message *)func_0D53A0((int *)&D_00218B28->messages))->text != 0xA1D)
            D_001F0548 = 0;
        if ((D_001F0549 == 0 && func_12BB90(0) == 0) || D_001F0548 != 0) {
            D_001F0548 = 0;
            func_0D5440(&D_00218B28->messages, &message);
            if ((message.text == 0xA34 || message.text == 0xA37 || message.text == 0xA21 || message.text == 0xA38) && func_12C780() != 0)
                return;
            D_001F051C = message.title;
            D_001F0520 = message.text;
            func_0D4F30((void *)message.text, (void *)message.style);
            func_0D4930();
            return;
        }
    } else {
        func_0D4678(5);
        func_0A3330(D_003148E0, 0xB0000000, 0x20, 0x20, 3, 0);
    }
    if (D_001F0534 != 0) {
        D_001F0534--;
        return;
    }
    func_0AB908(D_001F0550[D_001F054C].event, 1);
    if (D_001F051C != 0) {
        if (pressed & 0x4000) {
            func_043CA0();
            D_001F0544 = 1;
            func_0B32D0(1);
            D_001F052C = 1;
        } else {
            func_0D4FA8(5);
        }
    }
}
