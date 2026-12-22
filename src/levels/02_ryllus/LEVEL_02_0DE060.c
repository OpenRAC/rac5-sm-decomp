/* RAC5 role
 * Symbol: func_0DE060
 * Name: UpdateMessageBox
 * Kind: inferred
 * Subsystem: HUD / Message box
 * Confidence: medium
 * Behavior: Per-frame update of the message box. While the delay in
 *   D_0021B6EC runs, it lowers it and keeps the box drawn with func_0DDD58 and
 *   func_0AC990. With no delay it closes the box when the queue is empty, or
 *   takes the next message from the queue when nothing blocks it, skipping
 *   four special messages while func_139B98 is true, and shows it with
 *   func_0DE610. Otherwise it counts down the prompt timer, or enables the
 *   prompt button and either confirms with func_04C748 when button bit 0x4000
 *   is pressed or restarts the delay with func_0DE688.
 * Evidence: func_0DEB20 copies a 12-byte element out of the ring whose
 *   indices are compared here, and func_0DE438 clears the same state words.
 *   That the queue holds text messages is inferred from func_0DE610, which
 *   forwards two values with a screen position.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0DE060; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0DE060 */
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

extern Wad *D_002488A8;
extern Button D_0021B710[];
extern char D_00344660[];
extern int D_0021B6DC;
extern int D_0021B6E0;
extern int D_0021B6EC;
extern int D_0021B6F4;
extern int D_0021B704;
extern unsigned char D_0021B708;
extern unsigned char D_0021B709;
extern int D_0021B70C;

extern void func_04C748(void);
extern void func_0AC990(void *a, unsigned int color, unsigned char x, unsigned char y, unsigned char z, unsigned char w);
extern int func_0B4F68(unsigned int index, int enable);
extern int func_0BC930(int index);
extern void func_0DDD58(unsigned int value);
extern void func_0DE010(void);
extern void func_0DE438(int quiet);
extern void func_0DE610(void *a, void *b);
extern void func_0DE688(unsigned int a0);
extern int func_0DEA80(int *p);
extern int func_0DEB20(Queue *queue, Message *out);
extern int func_138FA8(int unused);
extern int func_139B98(void);

static __inline__ int IsQueueEmpty(void)
{
    Queue *q = &D_002488A8->messages;

    return q->write == q->read;
}

void func_0DE060(unsigned int pressed)
{
    Message message;

    D_0021B704 = 0;
    if (D_0021B6EC == 0 && IsQueueEmpty())
        return;
    if (D_0021B6EC != 0)
        D_0021B6EC--;
    if (D_0021B6EC == 0) {
        if (IsQueueEmpty()) {
            func_0DE438(0);
            return;
        }
        if (D_0021B708 == 0 || ((Message *)func_0DEA80((int *)&D_002488A8->messages))->text != 0xA1D)
            D_0021B708 = 0;
        if ((D_0021B709 == 0 && func_138FA8(0) == 0) || D_0021B708 != 0) {
            D_0021B708 = 0;
            func_0DEB20(&D_002488A8->messages, &message);
            if ((message.text == 0xA34 || message.text == 0xA37 || message.text == 0xA21 || message.text == 0xA38) && func_139B98() != 0)
                return;
            D_0021B6DC = message.title;
            D_0021B6E0 = message.text;
            func_0DE610((void *)message.text, (void *)message.style);
            func_0DE010();
            return;
        }
    } else {
        func_0DDD58(5);
        func_0AC990(D_00344660, 0xB0000000, 0x20, 0x20, 3, 0);
    }
    if (D_0021B6F4 != 0) {
        D_0021B6F4--;
        return;
    }
    func_0B4F68(D_0021B710[D_0021B70C].event, 1);
    if (D_0021B6DC != 0) {
        if (pressed & 0x4000) {
            func_04C748();
            D_0021B704 = 1;
            func_0BC930(1);
            D_0021B6EC = 1;
        } else {
            func_0DE688(5);
        }
    }
}
