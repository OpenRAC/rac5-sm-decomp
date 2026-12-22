/* RAC5 role
 * Symbol: func_0D9730
 * Name: UpdateMessageBox
 * Kind: inferred
 * Subsystem: HUD / Message box
 * Confidence: medium
 * Behavior: Per-frame update of the message box. While the delay in
 *   D_0021AA2C runs, it lowers it and keeps the box drawn with func_0D9428 and
 *   func_0A8080. With no delay it closes the box when the queue is empty, or
 *   takes the next message from the queue when nothing blocks it, skipping
 *   four special messages while func_1367E8 is true, and shows it with
 *   func_0D9CE0. Otherwise it counts down the prompt timer, or enables the
 *   prompt button and either confirms with func_047D90 when button bit 0x4000
 *   is pressed or restarts the delay with func_0D9D58.
 * Evidence: func_0DA1F0 copies a 12-byte element out of the ring whose
 *   indices are compared here, and func_0D9B08 clears the same state words.
 *   That the queue holds text messages is inferred from func_0D9CE0, which
 *   forwards two values with a screen position.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0D9730; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0D9730 */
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

extern Wad *D_00246CA8;
extern Button D_0021AA50[];
extern char D_00342A60[];
extern int D_0021AA1C;
extern int D_0021AA20;
extern int D_0021AA2C;
extern int D_0021AA34;
extern int D_0021AA44;
extern unsigned char D_0021AA48;
extern unsigned char D_0021AA49;
extern int D_0021AA4C;

extern void func_047D90(void);
extern void func_0A8080(void *a, unsigned int color, unsigned char x, unsigned char y, unsigned char z, unsigned char w);
extern int func_0B0658(unsigned int index, int enable);
extern int func_0B8080(int index);
extern void func_0D9428(unsigned int value);
extern void func_0D96E0(void);
extern void func_0D9B08(int quiet);
extern void func_0D9CE0(void *a, void *b);
extern void func_0D9D58(unsigned int a0);
extern int func_0DA150(int *p);
extern int func_0DA1F0(Queue *queue, Message *out);
extern int func_135BF8(int unused);
extern int func_1367E8(void);

static __inline__ int IsQueueEmpty(void)
{
    Queue *q = &D_00246CA8->messages;

    return q->write == q->read;
}

void func_0D9730(unsigned int pressed)
{
    Message message;

    D_0021AA44 = 0;
    if (D_0021AA2C == 0 && IsQueueEmpty())
        return;
    if (D_0021AA2C != 0)
        D_0021AA2C--;
    if (D_0021AA2C == 0) {
        if (IsQueueEmpty()) {
            func_0D9B08(0);
            return;
        }
        if (D_0021AA48 == 0 || ((Message *)func_0DA150((int *)&D_00246CA8->messages))->text != 0xA1D)
            D_0021AA48 = 0;
        if ((D_0021AA49 == 0 && func_135BF8(0) == 0) || D_0021AA48 != 0) {
            D_0021AA48 = 0;
            func_0DA1F0(&D_00246CA8->messages, &message);
            if ((message.text == 0xA34 || message.text == 0xA37 || message.text == 0xA21 || message.text == 0xA38) && func_1367E8() != 0)
                return;
            D_0021AA1C = message.title;
            D_0021AA20 = message.text;
            func_0D9CE0((void *)message.text, (void *)message.style);
            func_0D96E0();
            return;
        }
    } else {
        func_0D9428(5);
        func_0A8080(D_00342A60, 0xB0000000, 0x20, 0x20, 3, 0);
    }
    if (D_0021AA34 != 0) {
        D_0021AA34--;
        return;
    }
    func_0B0658(D_0021AA50[D_0021AA4C].event, 1);
    if (D_0021AA1C != 0) {
        if (pressed & 0x4000) {
            func_047D90();
            D_0021AA44 = 1;
            func_0B8080(1);
            D_0021AA2C = 1;
        } else {
            func_0D9D58(5);
        }
    }
}
