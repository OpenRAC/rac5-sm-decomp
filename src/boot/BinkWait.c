/* RAC5 role
 * Symbol: BinkWait
 * Name: BinkWait
 * Kind: recovered
 * Subsystem: Bink / Playback
 * Confidence: high
 * Behavior: Tells whether it is too early to show the next frame of a movie:
 *   returns 1 while the program should wait and 0 when the frame is due, when
 *   the movie is paused or when the handle is null. Moves the queued sound on,
 *   keeps the time statistics, and shifts the time line when the player is
 *   late. While it waits it gives the file reader time to read.
 * Evidence: The boot symbol table names this address. func_01EA4530 moves
 *   the sound. RADTimerRead gives the time, mult64anddiv and mult64andshift
 *   the due time from the frame rate and the speed of the first track. The
 *   names of the statistics follow their use here.
 * Scope: SCUS_976.15, BOOT 0x01EA6C68, one placement
 */

/* USA boot 0x01EA6C68, 584 bytes. */
typedef struct {
    unsigned char reserved00[0x6c];
    unsigned int timing_scale;
} BinkTimingTrack;

typedef struct BinkIoState BinkIoState;

struct BinkIoState {
    unsigned char reserved00[0x10];
    int (*idle)(BinkIoState *);
    unsigned char reserved14[0xf0];
    unsigned char callback_state[0x40];
};

typedef struct BinkWaitState {
    unsigned char reserved00[0x0c];
    unsigned int frame;
    unsigned char reserved10[4];
    unsigned int rate;
    unsigned int rate_divisor;
    int paused;
    unsigned char reserved20[0xbc];
    int io_status;
    unsigned char reservede0[8];
    int io_waiting;
    unsigned char reservedec[4];
    BinkIoState io;
    unsigned char reserved234[0x24];
    unsigned int timing_frame;
    unsigned char reserved25c[8];
    unsigned int wait_started;
    unsigned int timeline_start;
    unsigned int timeline_frame;
    int late_threshold;
    unsigned int decode_started;
    unsigned int longest_decode;
    unsigned int longest_decode_frame;
    unsigned int second_longest_decode;
    unsigned int second_longest_decode_frame;
    int timing_ready;
    unsigned char reserved28c[0x10];
    unsigned int total_wait;
    unsigned char reserved2a0[0x48];
    unsigned int track_count;
    unsigned char reserved2ec[4];
    BinkTimingTrack *track;
    unsigned char reserved2f4[0x34];
    unsigned int timeline_adjustment;
    unsigned int adjustment_step;
    unsigned int timing_counter;
} BinkWaitState;

extern int D_01EFAF84;
extern unsigned int RADTimerRead(void);
extern void func_01EA4530(BinkWaitState *);
extern int mult64anddiv(unsigned int, unsigned int, unsigned int);
extern int mult64andshift(unsigned int, unsigned int, int);
extern int RADCB_try_to_suspend_callback(int handler, void *state);
extern void RADCB_resume_callback(int handler, void *state);

int BinkWait(BinkWaitState *bink)
{
    unsigned int start, now, duration, adjustment;
    int target, elapsed;

    if (!bink)
        return 0;
    if ((!bink->timing_frame && !bink->io_status) || bink->paused)
        return 0;

    start = bink->timeline_start;
    if (!start) {
        unsigned int initial = RADTimerRead();
        bink->timeline_start = initial;
        start = initial;
        bink->timing_counter = 0;
        bink->timeline_frame = bink->timing_frame - 1;
    }
    if (bink->track_count)
        func_01EA4530(bink);

    now = RADTimerRead();
    if (bink->wait_started) {
        bink->total_wait += now - bink->wait_started;
        bink->wait_started = 0;
    }
    if (bink->decode_started) {
        duration = now - bink->decode_started;
        bink->decode_started = 0;
        if (duration > bink->longest_decode) {
            bink->second_longest_decode = bink->longest_decode;
            bink->second_longest_decode_frame = bink->longest_decode_frame;
            bink->longest_decode = duration;
            bink->longest_decode_frame = bink->frame;
        } else if (duration > bink->second_longest_decode) {
            bink->second_longest_decode = duration;
            bink->second_longest_decode_frame = bink->frame;
        }
    }

    if (!bink->io_status && (!bink->track_count || bink->timing_ready)) {
        if (!bink->rate)
            return 0;
        target = mult64anddiv((bink->timing_frame - bink->timeline_frame) * 1000,
                             bink->rate_divisor, bink->rate);
        target = mult64andshift(target, bink->track->timing_scale, 16);
        elapsed = (int)(now - (start + bink->timeline_adjustment));
        if (elapsed >= target) {
            elapsed = (int)((unsigned int)elapsed - (unsigned int)target);
            if (elapsed > bink->late_threshold) {
                if (!bink->track_count) {
                    bink->timeline_start = now;
                    bink->timing_counter = 0;
                    bink->timeline_frame = bink->timing_frame - 1;
                } else {
                    bink->timeline_adjustment = elapsed;
                    bink->adjustment_step = mult64anddiv(elapsed,
                                                   bink->rate_divisor, bink->rate);
                }
            }
            adjustment = bink->timeline_adjustment;
            if (adjustment < bink->adjustment_step)
                bink->timeline_adjustment = 0;
            else
                bink->timeline_adjustment = adjustment - bink->adjustment_step;
            return 0;
        }
    }

    if (!bink->io_waiting &&
        RADCB_try_to_suspend_callback(D_01EFAF84, bink->io.callback_state)) {
        bink->io.idle(&bink->io);
        RADCB_resume_callback(D_01EFAF84, bink->io.callback_state);
    }
    return 1;
}
