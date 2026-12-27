/* RAC5 role
 * Symbol: func_0393D0
 * Name: UpdateMultiplayerPlayer
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: medium
 * Behavior: Updates player state, clamps the blend value and resets the
 *   state timer on a transition.
 * Evidence: The previous state controls the timer. The purpose of the
 *   negative blend step is uncertain.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0394C0
 */
#define func_037D78 func_036608
#define func_039F40 func_038780
#define func_0470D0 func_045910
#define func_04F640 func_04E148
#define func_054990 func_053498
#define func_03AF30 func_039770
#define func_03B1F8 func_039A38
#define func_03A330 func_038B70
#define func_079388 func_078D08
#define func_079328 func_078CA8
#define func_038420 func_036C60
#define func_038690 func_036ED0
#define func_03A8A0 func_0390E0
#define func_03A998 func_0391D8
#define func_048718 func_046F58
#define func_048DB8 func_0475F8
#define func_0497B8 func_047FF8
#define func_0383A8 func_036BE8
#define func_0037D8 func_003848
#define func_026EC0 func_026470
#define func_026F18 func_0264C8
#define func_104890 func_103158
#define func_026FA0 func_026550
#define func_026D98 func_026348
#define func_05DB30 func_05C638
#include "mp_player_update_layout.h" /* sha256: e63934c1c21737cbc87b185d6ddbd534fd9c38e559f40e2aa097572b6da32d62 */

void func_0393D0(Player *p, float dt)
{
    float buf[12];
    int r1;
    int r2;

    func_036608(p);
    func_038780(p);
    func_045910(p);
    func_04E148((char *)p);
    func_053498((Object *)p);
    func_039770(p);
    func_039A38(p);
    if (p->state != 0xD && p->state != 0x25)
        func_038B70(p);
    if (func_078D08() == 0x1000 && p->state != 0x37)
        func_078CA8(2);
    func_036C60(p);
    func_036ED0(p);
    func_0390E0((struct Obj *)p, dt);
    func_0391D8((Actor *)p);
    func_046F58(p);
    func_0475F8(p);
    func_047FF8((struct Obj *)p);
    p->t2C0 += 1.0f;
    if (p->cnt984 != 0) {
        p->cnt984 -= 1;
        if ((float)p->cnt984 < 0.0f)
            p->cnt984 = 0;
    }
    if (func_036BE8((char *)p) == 0) {
        if (p->flags2.w.f96C <= 0.0f && p->state != 0x37)
            p->next = 0x2A;
    }
    if (p->state != 0xD) {
        if (p->link != 0) {
            V4Copy(&p->link->pos, &p->pos);
            p->link->pos.y += p->f994;
        }
    }
    if ((p->flags.all & 0x0080010000000000ULL) != 0)
        p->flags.all &= ~0x100000000ULL;
    if ((p->flags2.all & 0x40) == 0)
        func_003848();
    r2 = (int)p + 0x5EC;
    r1 = (int)p + 0x7A8;
    func_026470(r2, p->flags.w.hi.b0);
    func_026470(r1, p->flags.w.hi.b0);
    if (func_0264C8(r2) != 0 || func_0264C8(r1) != 0) {
        func_103158(buf, (float *)p);
        func_026550(r2, p->flags.w.hi.b0, 0.016666668f, buf);
        func_026550(r1, p->flags.w.hi.b0, 0.016666668f, buf);
        if (p->bFCC != 0)
            func_026348((Obj *)r2, &p->f994, 0.016666668f);
    }
    func_05C638(p, 0);
    p->fFC0 = Clamp(p->fFC0 + p->fFC4, 0.0f, 1.0f);
    p->fFC4 = -0.047999047f;
    if (p->state != p->prev) {
        p->prev = p->state;
        p->tAA0 = 0.0f;
    } else {
        p->tAA0 += 1.0f;
    }
}
