/* RAC5 role
 * Symbol: func_0C6DC8
 * Name: UpdateMessageBox
 * Kind: inferred
 * Subsystem: HUD / Message box
 * Confidence: medium
 * Behavior: Per-frame update of the message box. While the delay in
 *   D_001B45DC runs, it lowers it and keeps the box drawn with func_0C6AC0 and
 *   func_095210. With no delay it closes the box when the queue is empty, or
 *   takes the next message from the queue when nothing blocks it, skipping
 *   four special messages while func_110558 is true, and shows it with
 *   func_0C7378. Otherwise it counts down the prompt timer, or enables the
 *   prompt button and either confirms with func_043298 when button bit 0x4000
 *   is pressed or restarts the delay with func_0C73F0.
 * Evidence: func_0C7888 copies a 12-byte element out of the ring whose
 *   indices are compared here, and func_0C71A0 clears the same state words.
 *   That the queue holds text messages is inferred from func_0C7378, which
 *   forwards two values with a screen position.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0C6DC8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0C6DC8 */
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

extern Wad *D_001E00A8;
extern Button D_001B4600[];
extern char D_0027B1E0[];
extern int D_001B45CC;
extern int D_001B45D0;
extern int D_001B45DC;
extern int D_001B45E4;
extern int D_001B45F4;
extern unsigned char D_001B45F8;
extern unsigned char D_001B45F9;
extern int D_001B45FC;

extern void func_043298(void);
extern void func_095210(void *a, unsigned int color, unsigned char x, unsigned char y, unsigned char z, unsigned char w);
extern int func_09CD48(unsigned int index, int enable);
extern int func_0A50B0(int index);
extern void func_0C6AC0(unsigned int value);
extern void func_0C6D78(void);
extern void func_0C71A0(int quiet);
extern void func_0C7378(void *a, void *b);
extern void func_0C73F0(unsigned int a0);
extern int func_0C77E8(int *p);
extern int func_0C7888(Queue *queue, Message *out);
extern int func_10FA78(int unused);
extern int func_110558(void);

static __inline__ int IsQueueEmpty(void)
{
    Queue *q = &D_001E00A8->messages;

    return q->write == q->read;
}

void func_0C6DC8(unsigned int pressed)
{
    Message message;

    D_001B45F4 = 0;
    if (D_001B45DC == 0 && IsQueueEmpty())
        return;
    if (D_001B45DC != 0)
        D_001B45DC--;
    if (D_001B45DC == 0) {
        if (IsQueueEmpty()) {
            func_0C71A0(0);
            return;
        }
        if (D_001B45F8 == 0 || ((Message *)func_0C77E8((int *)&D_001E00A8->messages))->text != 0xA1D)
            D_001B45F8 = 0;
        if ((D_001B45F9 == 0 && func_10FA78(0) == 0) || D_001B45F8 != 0) {
            D_001B45F8 = 0;
            func_0C7888(&D_001E00A8->messages, &message);
            if ((message.text == 0xA34 || message.text == 0xA37 || message.text == 0xA21 || message.text == 0xA38) && func_110558() != 0)
                return;
            D_001B45CC = message.title;
            D_001B45D0 = message.text;
            func_0C7378((void *)message.text, (void *)message.style);
            func_0C6D78();
            return;
        }
    } else {
        func_0C6AC0(5);
        func_095210(D_0027B1E0, 0xB0000000, 0x20, 0x20, 3, 0);
    }
    if (D_001B45E4 != 0) {
        D_001B45E4--;
        return;
    }
    func_09CD48(D_001B4600[D_001B45FC].event, 1);
    if (D_001B45CC != 0) {
        if (pressed & 0x4000) {
            func_043298();
            D_001B45F4 = 1;
            func_0A50B0(1);
            D_001B45DC = 1;
        } else {
            func_0C73F0(5);
        }
    }
}
