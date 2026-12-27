/* RAC5 role
 * Symbol: func_103420
 * Name: QueueTrackingMotion
 * Kind: descriptive
 * Subsystem: Actors / Movement
 * Confidence: medium
 * Behavior: Queues a motion entry with a step of about 0.1143, attaches it to the linked
 *   target and resets the scale to one.
 * Evidence: func_0FCE88 selects a slot in a three-entry ring. func_0FDC68 initializes the
 *   current and previous positions together.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x104658
 */
struct Q;

typedef struct {
    char pad0[8];
    int w8;
    char *handle;
    char padF0[0xF4 - 0x10];
    char ring[0x23C - 0xF4];
    char *link;
    char pad240[0x454 - 0x240];
    float scale;
} Obj;

extern char D_000FDCB8[];

extern char *func_0FCE88(struct Q *a0, int a1, float a2);
extern void func_0FDC68(char *handle, char *target);

void func_103420(Obj *o)
{
    char *h;
    char *link;

    o->w8 = 0;
    link = o->link;
    h = func_0FCE88((struct Q *)o->ring, (int)D_000FDCB8, (0.095238097012043f * 30.0f / 25.0f));
    func_0FDC68(h, link + 0x108);
    o->handle = h;
    o->scale = 1.0f;
}
