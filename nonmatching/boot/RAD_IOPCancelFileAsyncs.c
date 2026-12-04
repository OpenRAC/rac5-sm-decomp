/* USA boot RAD_IOPCancelFileAsyncs (380 body bytes).
 * Isolated gnu-ee-trial link gives 368 bytes and 80 differing words.
 * The first differing word starts at byte 8.
 * Recover the list-head and pending-request lifetimes across interrupt restoration.
 */
struct RadFile;
struct RadAsyncRequest {
    int state;
    unsigned int fields04[5];
    struct RadFile *file;
    void (*complete)(struct RadAsyncRequest *);
    struct RadAsyncRequest *next;
    struct RadAsyncRequest *prev;
};

extern int D_01EFC160;
extern int D_01EFC164;
extern struct RadAsyncRequest D_01FD3D78;
extern struct RadAsyncRequest D_01FD3DA0;
extern struct RadAsyncRequest *volatile D_01FD3E4C;
extern int DIntr(void);
extern int EIntr(void);

int RAD_IOPCancelFileAsyncs(struct RadFile *file)
{
    struct RadAsyncRequest *request;
    struct RadAsyncRequest *active = 0;
    struct RadAsyncRequest *callbacks = 0;
    int canceled = 0;
    int interrupt_state;

    if (!D_01EFC160)
        return 0;

    interrupt_state = DIntr();
    for (request = D_01FD3DA0.next; request != &D_01FD3D78; request = request->next) {
        if (request->file == file) {
            void (*complete)(struct RadAsyncRequest *) = request->complete;

            request->next->prev = request->prev;
            request->prev->next = request->next;
            request->state = 3;
            if (complete) {
                request->prev = callbacks;
                callbacks = request;
            }
            ++canceled;
        }
    }
    if (D_01FD3E4C && D_01FD3E4C->file == file) {
        active = D_01FD3E4C;
        ++canceled;
        active->state = 3;
    }
    if (interrupt_state)
        EIntr();

    while (callbacks) {
        void (*complete)(struct RadAsyncRequest *) = callbacks->complete;
        request = callbacks;
        callbacks = callbacks->prev;
        if (complete && !D_01EFC164)
            complete(request);
    }
    if (active) {
        while (active == D_01FD3E4C)
            ;
    }
    return canceled;
}
