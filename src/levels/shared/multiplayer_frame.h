/* Run the original multiplayer updates when all three guards are set. */
extern int FRAME_GUARD_WORD;
extern unsigned char FRAME_FIRST_GUARD_BYTE;
extern unsigned char FRAME_SECOND_GUARD_BYTE;
extern void FRAME_TIMED_UPDATE(float delta_time);
extern void FRAME_UPDATE_SECOND(void);
extern void FRAME_UPDATE_THIRD(void);
extern void FRAME_UPDATE_FOURTH(void);
extern void FRAME_UPDATE_FIFTH(void);
extern void FRAME_UPDATE_SIXTH(void);
extern void FRAME_UPDATE_SEVENTH(void);

static __inline__ void multiplayer_update_frame(float delta_time)
{
    if (FRAME_GUARD_WORD == 0)
        return;
    if (FRAME_FIRST_GUARD_BYTE == 0 || FRAME_SECOND_GUARD_BYTE == 0)
        return;

    FRAME_TIMED_UPDATE(delta_time);
    FRAME_UPDATE_SECOND();
    FRAME_UPDATE_THIRD();
    FRAME_UPDATE_FOURTH();
    FRAME_UPDATE_FIFTH();
    FRAME_UPDATE_SIXTH();
    FRAME_UPDATE_SEVENTH();
}
