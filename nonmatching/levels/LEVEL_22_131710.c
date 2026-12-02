/* Updates the airboard tutorial counters and dispatches tutorial messages.
 * USA LEVEL_22:0x131710, 588/592 bytes with pinned -O2 -G0.
 * First linked difference +0x0C is the saved-register order. Revisit the
 * lifetime of the pending byte across saturation and the following read.
 */
typedef struct {
    unsigned char pad_00[0xB7];
    unsigned char basic_event;
    unsigned char pad_B8;
    unsigned char boost_event;
    unsigned char collection_delta;
} TutorialState;

typedef struct {
    unsigned char pad_00[0x45];
    unsigned char state;
    unsigned char pad_46[0x58 - 0x46];
    TutorialState *tutorial;
} Actor;

extern char D_0017B658[];
extern char D_0017B670[];
extern char D_0017B688[];
extern char D_0017B6A0[];

extern int func_021D98(int index, unsigned char mask);
extern void func_021E10(int index, unsigned char set, unsigned char clear);
extern int func_0A1BE0(int hint);
extern void func_0A22B8(char *message, int hint, unsigned int duration);
extern int func_0A29F0(void);

void func_131710(Actor *actor)
{
    TutorialState *tutorial = actor->tutorial;
    unsigned int basic = func_021D98(0x8C, 0xFF);
    unsigned int boost;
    unsigned int collected;
    unsigned char pending;
    unsigned int supplement;

    if (basic == 0) {
        if (actor->state == 3 && !func_0A1BE0(-0x8B)) {
            func_0A22B8(D_0017B658, -0x8B, ~0u);
            /* The first hint leaves the local basic count at zero. */
            func_021E10(0x8C, 1, 0xFF);
        }
    } else if (basic < 4 && tutorial->basic_event) {
        func_0A22B8(D_0017B658, -0x8B, ~0u);
        basic = (unsigned char)(basic + 1);
        func_021E10(0x8C, basic, 0xFF);
        tutorial->basic_event = 0;
    }

    boost = func_021D98(0x8D, 0xFF);
    if (boost < 4 && tutorial->boost_event) {
        func_0A22B8(D_0017B670, -0x8C, ~0u);
        func_021E10(0x8D, boost + 1, 0xFF);
        tutorial->boost_event = 0;
    }

    pending = (unsigned int)func_021D98(0x8E, 0xF0) >> 4;
    if (tutorial->collection_delta) {
        pending += tutorial->collection_delta;
        tutorial->collection_delta = 0;
        {
            const unsigned char limit = 15;
            const unsigned char *bounded = pending > limit ? &limit : &pending;

            pending = *bounded;
        }
        func_021E10(0x8E, (pending << 4) & 0xF0, 0xF0);
    }

    collected = func_021D98(0x8E, 0x0F);
    if (collected < 4 && collected < pending) {
        func_0A22B8(D_0017B688, -0x8D, ~0u);
        func_021E10(0x8E, collected + 1, 0x0F);
        func_021E10(0x8E, 0, 0xF0);
    }

    supplement = func_021D98(0x8F, 0xFF);
    if (!func_0A29F0() && supplement < basic && supplement < 2) {
        func_0A22B8(D_0017B6A0, -0x8E, ~0u);
        func_021E10(0x8F, basic, 0xFF);
    }
}
