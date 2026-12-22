/* RAC5 role
 * Symbol: func_0CE500
 * Name: UpdateMessageBox
 * Kind: inferred
 * Subsystem: HUD / Message box
 * Confidence: medium
 * Behavior: Per-frame update of the message box. While the delay in
 *   D_001D9B2C runs, it lowers it and keeps the box drawn with func_0CE1F8 and
 *   func_09CDE8. With no delay it closes the box when the queue is empty, or
 *   takes the next message from the queue when nothing blocks it, skipping
 *   four special messages while func_124F60 is true, and shows it with
 *   func_0CEAB0. Otherwise it counts down the prompt timer, or enables the
 *   prompt button and either confirms with func_040BA0 when button bit 0x4000
 *   is pressed or restarts the delay with func_0CEB28.
 * Evidence: func_0CEFC0 copies a 12-byte element out of the ring whose
 *   indices are compared here, and func_0CE8D8 clears the same state words.
 *   That the queue holds text messages is inferred from func_0CEAB0, which
 *   forwards two values with a screen position.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0CE500; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0CE500 */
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

extern Wad *D_001FE828;
extern Button D_001D9B50[];
extern char D_002FE5A0[];
extern int D_001D9B1C;
extern int D_001D9B20;
extern int D_001D9B2C;
extern int D_001D9B34;
extern int D_001D9B44;
extern unsigned char D_001D9B48;
extern unsigned char D_001D9B49;
extern int D_001D9B4C;

extern void func_040BA0(void);
extern void func_09CDE8(void *a, unsigned int color, unsigned char x, unsigned char y, unsigned char z, unsigned char w);
extern int func_0A53C8(unsigned int index, int enable);
extern int func_0ACDE8(int index);
extern void func_0CE1F8(unsigned int value);
extern void func_0CE4B0(void);
extern void func_0CE8D8(int quiet);
extern void func_0CEAB0(void *a, void *b);
extern void func_0CEB28(unsigned int a0);
extern int func_0CEF20(int *p);
extern int func_0CEFC0(Queue *queue, Message *out);
extern int func_124370(int unused);
extern int func_124F60(void);

static __inline__ int IsQueueEmpty(void)
{
    Queue *q = &D_001FE828->messages;

    return q->write == q->read;
}

void func_0CE500(unsigned int pressed)
{
    Message message;

    D_001D9B44 = 0;
    if (D_001D9B2C == 0 && IsQueueEmpty())
        return;
    if (D_001D9B2C != 0)
        D_001D9B2C--;
    if (D_001D9B2C == 0) {
        if (IsQueueEmpty()) {
            func_0CE8D8(0);
            return;
        }
        if (D_001D9B48 == 0 || ((Message *)func_0CEF20((int *)&D_001FE828->messages))->text != 0xA1D)
            D_001D9B48 = 0;
        if ((D_001D9B49 == 0 && func_124370(0) == 0) || D_001D9B48 != 0) {
            D_001D9B48 = 0;
            func_0CEFC0(&D_001FE828->messages, &message);
            if ((message.text == 0xA34 || message.text == 0xA37 || message.text == 0xA21 || message.text == 0xA38) && func_124F60() != 0)
                return;
            D_001D9B1C = message.title;
            D_001D9B20 = message.text;
            func_0CEAB0((void *)message.text, (void *)message.style);
            func_0CE4B0();
            return;
        }
    } else {
        func_0CE1F8(5);
        func_09CDE8(D_002FE5A0, 0xB0000000, 0x20, 0x20, 3, 0);
    }
    if (D_001D9B34 != 0) {
        D_001D9B34--;
        return;
    }
    func_0A53C8(D_001D9B50[D_001D9B4C].event, 1);
    if (D_001D9B1C != 0) {
        if (pressed & 0x4000) {
            func_040BA0();
            D_001D9B44 = 1;
            func_0ACDE8(1);
            D_001D9B2C = 1;
        } else {
            func_0CEB28(5);
        }
    }
}
