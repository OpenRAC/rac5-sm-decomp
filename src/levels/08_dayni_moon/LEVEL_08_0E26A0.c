/* RAC5 role
 * Symbol: func_0E26A0
 * Name: UpdateMessageBox
 * Kind: inferred
 * Subsystem: HUD / Message box
 * Confidence: medium
 * Behavior: Per-frame update of the message box. While the delay in
 *   D_0024F5EC runs, it lowers it and keeps the box drawn with func_0E2388 and
 *   func_0B0978. With no delay it closes the box when the queue is empty, or
 *   takes the next message from the queue when nothing blocks it, skipping
 *   four special messages while func_144D20 is true, and shows it with
 *   func_0E2C50. Otherwise it counts down the prompt timer, or enables the
 *   prompt button and either confirms with func_04C8C8 when button bit 0x4000
 *   is pressed or restarts the delay with func_0E2CC8.
 * Evidence: func_0E3160 copies a 12-byte element out of the ring whose
 *   indices are compared here, and func_0E2A78 clears the same state words.
 *   That the queue holds text messages is inferred from func_0E2C50, which
 *   forwards two values with a screen position.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0E26A0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0E26A0 */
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

extern Wad *D_00280628;
extern Button D_0024F610[];
extern char D_0037C3E0[];
extern int D_0024F5DC;
extern int D_0024F5E0;
extern int D_0024F5EC;
extern int D_0024F5F4;
extern int D_0024F604;
extern unsigned char D_0024F608;
extern unsigned char D_0024F609;
extern int D_0024F60C;

extern void func_04C8C8(void);
extern void func_0B0978(void *a, unsigned int color, unsigned char x, unsigned char y, unsigned char z, unsigned char w);
extern int func_0B8F90(unsigned int index, int enable);
extern int func_0C0F10(int index);
extern void func_0E2388(unsigned int value);
extern void func_0E2650(void);
extern void func_0E2A78(int quiet);
extern void func_0E2C50(void *a, void *b);
extern void func_0E2CC8(unsigned int a0);
extern int func_0E30C0(int *p);
extern int func_0E3160(Queue *queue, Message *out);
extern int func_144130(int unused);
extern int func_144D20(void);

static __inline__ int IsQueueEmpty(void)
{
    Queue *q = &D_00280628->messages;

    return q->write == q->read;
}

void func_0E26A0(unsigned int pressed)
{
    Message message;

    D_0024F604 = 0;
    if (D_0024F5EC == 0 && IsQueueEmpty())
        return;
    if (D_0024F5EC != 0)
        D_0024F5EC--;
    if (D_0024F5EC == 0) {
        if (IsQueueEmpty()) {
            func_0E2A78(0);
            return;
        }
        if (D_0024F608 == 0 || ((Message *)func_0E30C0((int *)&D_00280628->messages))->text != 0xA1D)
            D_0024F608 = 0;
        if ((D_0024F609 == 0 && func_144130(0) == 0) || D_0024F608 != 0) {
            D_0024F608 = 0;
            func_0E3160(&D_00280628->messages, &message);
            if ((message.text == 0xA34 || message.text == 0xA37 || message.text == 0xA21 || message.text == 0xA38) && func_144D20() != 0)
                return;
            D_0024F5DC = message.title;
            D_0024F5E0 = message.text;
            func_0E2C50((void *)message.text, (void *)message.style);
            func_0E2650();
            return;
        }
    } else {
        func_0E2388(5);
        func_0B0978(D_0037C3E0, 0xB0000000, 0x20, 0x20, 3, 0);
    }
    if (D_0024F5F4 != 0) {
        D_0024F5F4--;
        return;
    }
    func_0B8F90(D_0024F610[D_0024F60C].event, 1);
    if (D_0024F5DC != 0) {
        if (pressed & 0x4000) {
            func_04C8C8();
            D_0024F604 = 1;
            func_0C0F10(1);
            D_0024F5EC = 1;
        } else {
            func_0E2CC8(5);
        }
    }
}
