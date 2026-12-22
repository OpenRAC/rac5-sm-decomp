/* RAC5 role
 * Symbol: func_0D5C78
 * Name: UpdateMessageBox
 * Kind: inferred
 * Subsystem: HUD / Message box
 * Confidence: medium
 * Behavior: Per-frame update of the message box. While the delay in
 *   D_001F5AAC runs, it lowers it and keeps the box drawn with func_0D5970 and
 *   func_0A4640. With no delay it closes the box when the queue is empty, or
 *   takes the next message from the queue when nothing blocks it, skipping
 *   four special messages while func_12F160 is true, and shows it with
 *   func_0D6228. Otherwise it counts down the prompt timer, or enables the
 *   prompt button and either confirms with func_0453C0 when button bit 0x4000
 *   is pressed or restarts the delay with func_0D62A0.
 * Evidence: func_0D6738 copies a 12-byte element out of the ring whose
 *   indices are compared here, and func_0D6050 clears the same state words.
 *   That the queue holds text messages is inferred from func_0D6228, which
 *   forwards two values with a screen position.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0D5C78; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0D5C78 */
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

extern Wad *D_0021D0A8;
extern Button D_001F5AD0[];
extern char D_00319020[];
extern int D_001F5A9C;
extern int D_001F5AA0;
extern int D_001F5AAC;
extern int D_001F5AB4;
extern int D_001F5AC4;
extern unsigned char D_001F5AC8;
extern unsigned char D_001F5AC9;
extern int D_001F5ACC;

extern void func_0453C0(void);
extern void func_0A4640(void *a, unsigned int color, unsigned char x, unsigned char y, unsigned char z, unsigned char w);
extern int func_0ACC18(unsigned int index, int enable);
extern int func_0B45C8(int index);
extern void func_0D5970(unsigned int value);
extern void func_0D5C28(void);
extern void func_0D6050(int quiet);
extern void func_0D6228(void *a, void *b);
extern void func_0D62A0(unsigned int a0);
extern int func_0D6698(int *p);
extern int func_0D6738(Queue *queue, Message *out);
extern int func_12E570(int unused);
extern int func_12F160(void);

static __inline__ int IsQueueEmpty(void)
{
    Queue *q = &D_0021D0A8->messages;

    return q->write == q->read;
}

void func_0D5C78(unsigned int pressed)
{
    Message message;

    D_001F5AC4 = 0;
    if (D_001F5AAC == 0 && IsQueueEmpty())
        return;
    if (D_001F5AAC != 0)
        D_001F5AAC--;
    if (D_001F5AAC == 0) {
        if (IsQueueEmpty()) {
            func_0D6050(0);
            return;
        }
        if (D_001F5AC8 == 0 || ((Message *)func_0D6698((int *)&D_0021D0A8->messages))->text != 0xA1D)
            D_001F5AC8 = 0;
        if ((D_001F5AC9 == 0 && func_12E570(0) == 0) || D_001F5AC8 != 0) {
            D_001F5AC8 = 0;
            func_0D6738(&D_0021D0A8->messages, &message);
            if ((message.text == 0xA34 || message.text == 0xA37 || message.text == 0xA21 || message.text == 0xA38) && func_12F160() != 0)
                return;
            D_001F5A9C = message.title;
            D_001F5AA0 = message.text;
            func_0D6228((void *)message.text, (void *)message.style);
            func_0D5C28();
            return;
        }
    } else {
        func_0D5970(5);
        func_0A4640(D_00319020, 0xB0000000, 0x20, 0x20, 3, 0);
    }
    if (D_001F5AB4 != 0) {
        D_001F5AB4--;
        return;
    }
    func_0ACC18(D_001F5AD0[D_001F5ACC].event, 1);
    if (D_001F5A9C != 0) {
        if (pressed & 0x4000) {
            func_0453C0();
            D_001F5AC4 = 1;
            func_0B45C8(1);
            D_001F5AAC = 1;
        } else {
            func_0D62A0(5);
        }
    }
}
