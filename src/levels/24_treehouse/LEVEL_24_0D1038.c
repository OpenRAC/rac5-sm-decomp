/* RAC5 role
 * Symbol: func_0D1038
 * Name: UpdateMessageBox
 * Kind: inferred
 * Subsystem: HUD / Message box
 * Confidence: medium
 * Behavior: Per-frame update of the message box. While the delay in
 *   D_001D73AC runs, it lowers it and keeps the box drawn with func_0D0D20 and
 *   func_09F8F8. With no delay it closes the box when the queue is empty, or
 *   takes the next message from the queue when nothing blocks it, skipping
 *   four special messages while func_1292E8 is true, and shows it with
 *   func_0D15E8. Otherwise it counts down the prompt timer, or enables the
 *   prompt button and either confirms with func_0407A8 when button bit 0x4000
 *   is pressed or restarts the delay with func_0D1660.
 * Evidence: func_0D1AF8 copies a 12-byte element out of the ring whose
 *   indices are compared here, and func_0D1410 clears the same state words.
 *   That the queue holds text messages is inferred from func_0D15E8, which
 *   forwards two values with a screen position.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0D1038; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0D1038 */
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

extern Wad *D_001FD2A8;
extern Button D_001D73D0[];
extern char D_002F9020[];
extern int D_001D739C;
extern int D_001D73A0;
extern int D_001D73AC;
extern int D_001D73B4;
extern int D_001D73C4;
extern unsigned char D_001D73C8;
extern unsigned char D_001D73C9;
extern int D_001D73CC;

extern void func_0407A8(void);
extern void func_09F8F8(void *a, unsigned int color, unsigned char x, unsigned char y, unsigned char z, unsigned char w);
extern int func_0A7ED0(unsigned int index, int enable);
extern int func_0AF8B0(int index);
extern void func_0D0D20(unsigned int value);
extern void func_0D0FE8(void);
extern void func_0D1410(int quiet);
extern void func_0D15E8(void *a, void *b);
extern void func_0D1660(unsigned int a0);
extern int func_0D1A58(int *p);
extern int func_0D1AF8(Queue *queue, Message *out);
extern int func_1286F8(int unused);
extern int func_1292E8(void);

static __inline__ int IsQueueEmpty(void)
{
    Queue *q = &D_001FD2A8->messages;

    return q->write == q->read;
}

void func_0D1038(unsigned int pressed)
{
    Message message;

    D_001D73C4 = 0;
    if (D_001D73AC == 0 && IsQueueEmpty())
        return;
    if (D_001D73AC != 0)
        D_001D73AC--;
    if (D_001D73AC == 0) {
        if (IsQueueEmpty()) {
            func_0D1410(0);
            return;
        }
        if (D_001D73C8 == 0 || ((Message *)func_0D1A58((int *)&D_001FD2A8->messages))->text != 0xA1D)
            D_001D73C8 = 0;
        if ((D_001D73C9 == 0 && func_1286F8(0) == 0) || D_001D73C8 != 0) {
            D_001D73C8 = 0;
            func_0D1AF8(&D_001FD2A8->messages, &message);
            if ((message.text == 0xA34 || message.text == 0xA37 || message.text == 0xA21 || message.text == 0xA38) && func_1292E8() != 0)
                return;
            D_001D739C = message.title;
            D_001D73A0 = message.text;
            func_0D15E8((void *)message.text, (void *)message.style);
            func_0D0FE8();
            return;
        }
    } else {
        func_0D0D20(5);
        func_09F8F8(D_002F9020, 0xB0000000, 0x20, 0x20, 3, 0);
    }
    if (D_001D73B4 != 0) {
        D_001D73B4--;
        return;
    }
    func_0A7ED0(D_001D73D0[D_001D73CC].event, 1);
    if (D_001D739C != 0) {
        if (pressed & 0x4000) {
            func_0407A8();
            D_001D73C4 = 1;
            func_0AF8B0(1);
            D_001D73AC = 1;
        } else {
            func_0D1660(5);
        }
    }
}
