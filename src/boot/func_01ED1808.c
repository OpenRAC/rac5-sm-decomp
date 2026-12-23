/* RAC5 role
 * Symbol: func_01ED1808
 * Name: ThreadRequestLoop
 * Kind: descriptive
 * Subsystem: Kernel / Threads
 * Confidence: high
 * Behavior: Thread body that serves requests from interrupt handlers for
 *   ever. For each signal of its semaphore it takes the next of 512 queue
 *   entries and wakes a thread, rotates a ready queue or suspends a thread. An
 *   unknown operation prints an error text.
 * Evidence: InitThread creates a thread with this address as its entry,
 *   after creating the semaphore in D_01FE3550. The body calls WakeupThread,
 *   RotateThreadReadyQueue and SuspendThread with the second byte of the
 *   entry. The original name is unknown.
 * Scope: SCUS_976.15, BOOT 0x01ED1808, one placement
 */

/* USA boot 0x01ED1808, 216 bytes. */
#define QUEUE_LENGTH 512

typedef struct {
    unsigned char operation;
    unsigned char thread;
} ThreadRequest;

typedef struct {
    unsigned int read_index;
    unsigned int write_index;
    ThreadRequest request[QUEUE_LENGTH];
} ThreadRequestQueue;

extern int D_01FE3550;
extern int WaitSema(int semaphore);
extern int WakeupThread(int thread);
extern int RotateThreadReadyQueue(int priority);
extern int SuspendThread(int thread);
extern void kprintf(const char *format, ...);

void func_01ED1808(ThreadRequestQueue *queue)
{
    unsigned int index;

    for (;;) {
        WaitSema(D_01FE3550);
        index = queue->read_index % QUEUE_LENGTH;
        queue->read_index = index + 1;
        switch (queue->request[index].operation) {
        case 0:
            WakeupThread(queue->request[index].thread);
            break;
        case 1:
            RotateThreadReadyQueue(queue->request[index].thread);
            break;
        case 2:
            SuspendThread(queue->request[index].thread);
            break;
        default:
            kprintf("## internel error in libkernl.a!\n");
            break;
        }
    }
}
