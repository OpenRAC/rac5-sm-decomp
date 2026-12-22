/* RAC5 role
 * Symbol: func_0C5C10
 * Name: UpdateMessageBox
 * Kind: inferred
 * Subsystem: HUD / Message box
 * Confidence: medium
 * Behavior: Per-frame update of the message box. While the delay in
 *   D_00165AAC runs, it lowers it and keeps the box drawn with func_0C5908 and
 *   func_094688. With no delay it closes the box when the queue is empty, or
 *   takes the next message from the queue when nothing blocks it, skipping
 *   four special messages while func_10ACB8 is true, and shows it with
 *   func_0C61C0. Otherwise it counts down the prompt timer, or enables the
 *   prompt button and either confirms with func_03D268 when button bit 0x4000
 *   is pressed or restarts the delay with func_0C6238.
 * Evidence: func_0C66D0 copies a 12-byte element out of the ring whose
 *   indices are compared here, and func_0C5FE8 clears the same state words.
 *   That the queue holds text messages is inferred from func_0C61C0, which
 *   forwards two values with a screen position.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0C5C10; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0C5C10 */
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

extern Wad *D_00182FA8;
extern Button D_00165AD0[];
extern char D_00282D20[];
extern int D_00165A9C;
extern int D_00165AA0;
extern int D_00165AAC;
extern int D_00165AB4;
extern int D_00165AC4;
extern unsigned char D_00165AC8;
extern unsigned char D_00165AC9;
extern int D_00165ACC;

extern void func_03D268(void);
extern void func_094688(void *a, unsigned int color, unsigned char x, unsigned char y, unsigned char z, unsigned char w);
extern int func_09CC68(unsigned int index, int enable);
extern int func_0A4570(int index);
extern void func_0C5908(unsigned int value);
extern void func_0C5BC0(void);
extern void func_0C5FE8(int quiet);
extern void func_0C61C0(void *a, void *b);
extern void func_0C6238(unsigned int a0);
extern int func_0C6630(int *p);
extern int func_0C66D0(Queue *queue, Message *out);
extern int func_10A0C8(int unused);
extern int func_10ACB8(void);

static __inline__ int IsQueueEmpty(void)
{
    Queue *q = &D_00182FA8->messages;

    return q->write == q->read;
}

void func_0C5C10(unsigned int pressed)
{
    Message message;

    D_00165AC4 = 0;
    if (D_00165AAC == 0 && IsQueueEmpty())
        return;
    if (D_00165AAC != 0)
        D_00165AAC--;
    if (D_00165AAC == 0) {
        if (IsQueueEmpty()) {
            func_0C5FE8(0);
            return;
        }
        if (D_00165AC8 == 0 || ((Message *)func_0C6630((int *)&D_00182FA8->messages))->text != 0xA1D)
            D_00165AC8 = 0;
        if ((D_00165AC9 == 0 && func_10A0C8(0) == 0) || D_00165AC8 != 0) {
            D_00165AC8 = 0;
            func_0C66D0(&D_00182FA8->messages, &message);
            if ((message.text == 0xA34 || message.text == 0xA37 || message.text == 0xA21 || message.text == 0xA38) && func_10ACB8() != 0)
                return;
            D_00165A9C = message.title;
            D_00165AA0 = message.text;
            func_0C61C0((void *)message.text, (void *)message.style);
            func_0C5BC0();
            return;
        }
    } else {
        func_0C5908(5);
        func_094688(D_00282D20, 0xB0000000, 0x20, 0x20, 3, 0);
    }
    if (D_00165AB4 != 0) {
        D_00165AB4--;
        return;
    }
    func_09CC68(D_00165AD0[D_00165ACC].event, 1);
    if (D_00165A9C != 0) {
        if (pressed & 0x4000) {
            func_03D268();
            D_00165AC4 = 1;
            func_0A4570(1);
            D_00165AAC = 1;
        } else {
            func_0C6238(5);
        }
    }
}
