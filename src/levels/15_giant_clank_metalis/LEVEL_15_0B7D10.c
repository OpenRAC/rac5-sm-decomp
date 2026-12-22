/* RAC5 role
 * Symbol: func_0B7D10
 * Name: UpdateMessageBox
 * Kind: inferred
 * Subsystem: HUD / Message box
 * Confidence: medium
 * Behavior: Per-frame update of the message box. While the delay in
 *   D_0015B3AC runs, it lowers it and keeps the box drawn with func_0B7A08 and
 *   func_086948. With no delay it closes the box when the queue is empty, or
 *   takes the next message from the queue when nothing blocks it, skipping
 *   four special messages while func_0F26B0 is true, and shows it with
 *   func_0B82C0. Otherwise it counts down the prompt timer, or enables the
 *   prompt button and either confirms with func_0397A8 when button bit 0x4000
 *   is pressed or restarts the delay with func_0B8338.
 * Evidence: func_0B87D0 copies a 12-byte element out of the ring whose
 *   indices are compared here, and func_0B80E8 clears the same state words.
 *   That the queue holds text messages is inferred from func_0B82C0, which
 *   forwards two values with a screen position.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0B7D10; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_15.REL:0x0B7D10 */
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

extern Wad *D_00179528;
extern Button D_0015B3D0[];
extern char D_002449A0[];
extern int D_0015B39C;
extern int D_0015B3A0;
extern int D_0015B3AC;
extern int D_0015B3B4;
extern int D_0015B3C4;
extern unsigned char D_0015B3C8;
extern unsigned char D_0015B3C9;
extern int D_0015B3CC;

extern void func_0397A8(void);
extern void func_086948(void *a, unsigned int color, unsigned char x, unsigned char y, unsigned char z, unsigned char w);
extern int func_08EF20(unsigned int index, int enable);
extern int func_096530(int index);
extern void func_0B7A08(unsigned int value);
extern void func_0B7CC0(void);
extern void func_0B80E8(int quiet);
extern void func_0B82C0(void *a, void *b);
extern void func_0B8338(unsigned int a0);
extern int func_0B8730(int *p);
extern int func_0B87D0(Queue *queue, Message *out);
extern int func_0F1AC0(int unused);
extern int func_0F26B0(void);

static __inline__ int IsQueueEmpty(void)
{
    Queue *q = &D_00179528->messages;

    return q->write == q->read;
}

void func_0B7D10(unsigned int pressed)
{
    Message message;

    D_0015B3C4 = 0;
    if (D_0015B3AC == 0 && IsQueueEmpty())
        return;
    if (D_0015B3AC != 0)
        D_0015B3AC--;
    if (D_0015B3AC == 0) {
        if (IsQueueEmpty()) {
            func_0B80E8(0);
            return;
        }
        if (D_0015B3C8 == 0 || ((Message *)func_0B8730((int *)&D_00179528->messages))->text != 0xA1D)
            D_0015B3C8 = 0;
        if ((D_0015B3C9 == 0 && func_0F1AC0(0) == 0) || D_0015B3C8 != 0) {
            D_0015B3C8 = 0;
            func_0B87D0(&D_00179528->messages, &message);
            if ((message.text == 0xA34 || message.text == 0xA37 || message.text == 0xA21 || message.text == 0xA38) && func_0F26B0() != 0)
                return;
            D_0015B39C = message.title;
            D_0015B3A0 = message.text;
            func_0B82C0((void *)message.text, (void *)message.style);
            func_0B7CC0();
            return;
        }
    } else {
        func_0B7A08(5);
        func_086948(D_002449A0, 0xB0000000, 0x20, 0x20, 3, 0);
    }
    if (D_0015B3B4 != 0) {
        D_0015B3B4--;
        return;
    }
    func_08EF20(D_0015B3D0[D_0015B3CC].event, 1);
    if (D_0015B39C != 0) {
        if (pressed & 0x4000) {
            func_0397A8();
            D_0015B3C4 = 1;
            func_096530(1);
            D_0015B3AC = 1;
        } else {
            func_0B8338(5);
        }
    }
}
