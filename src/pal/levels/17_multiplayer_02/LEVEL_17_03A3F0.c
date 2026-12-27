/* RAC5 role
 * Symbol: func_03A3F0
 * Name: UpdateMultiplayerPlayer
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: medium
 * Behavior: Updates player state, clamps the blend value and resets the
 *   state timer on a transition.
 * Evidence: The previous state controls the timer. The purpose of the
 *   negative blend step is uncertain.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x03A4E0
 */
#define func_037D78 func_037618
#define func_039F40 func_0397A0
#define func_0470D0 func_046930
#define func_04F640 func_04F070
#define func_054990 func_0543C0
#define func_03AF30 func_03A790
#define func_03B1F8 func_03AA58
#define func_03A330 func_039B90
#define func_079388 func_079E00
#define func_079328 func_079DA0
#define func_038420 func_037C80
#define func_038690 func_037EF0
#define func_03A8A0 func_03A100
#define func_03A998 func_03A1F8
#define func_048718 func_047F78
#define func_048DB8 func_048618
#define func_0497B8 func_049018
#define func_0383A8 func_037C08
#define func_026EC0 func_026840
#define func_026F18 func_026898
#define func_104890 func_103EA0
#define func_026FA0 func_026920
#define func_026D98 func_026718
#define func_05DB30 func_05D560
#include "mp_player_update_layout.h" /* sha256: e63934c1c21737cbc87b185d6ddbd534fd9c38e559f40e2aa097572b6da32d62 */

void func_03A3F0(Player *p, float dt)
{
    float buf[12];
    int r1;
    int r2;

    func_037618(p);
    func_0397A0(p);
    func_046930(p);
    func_04F070((char *)p);
    func_0543C0((Object *)p);
    func_03A790(p);
    func_03AA58(p);
    if (p->state != 0xD && p->state != 0x25)
        func_039B90(p);
    if (func_079E00() == 0x1000 && p->state != 0x37)
        func_079DA0(2);
    func_037C80(p);
    func_037EF0(p);
    func_03A100((struct Obj *)p, dt);
    func_03A1F8((Actor *)p);
    func_047F78(p);
    func_048618(p);
    func_049018((struct Obj *)p);
    p->t2C0 += 1.0f;
    if (p->cnt984 != 0) {
        p->cnt984 -= 1;
        if ((float)p->cnt984 < 0.0f)
            p->cnt984 = 0;
    }
    if (func_037C08((char *)p) == 0) {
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
        func_0037D8();
    r2 = (int)p + 0x5EC;
    r1 = (int)p + 0x7A8;
    func_026840(r2, p->flags.w.hi.b0);
    func_026840(r1, p->flags.w.hi.b0);
    if (func_026898(r2) != 0 || func_026898(r1) != 0) {
        func_103EA0(buf, (float *)p);
        func_026920(r2, p->flags.w.hi.b0, 0.016666668f, buf);
        func_026920(r1, p->flags.w.hi.b0, 0.016666668f, buf);
        if (p->bFCC != 0)
            func_026718((Obj *)r2, &p->f994, 0.016666668f);
    }
    func_05D560(p, 0);
    p->fFC0 = Clamp(p->fFC0 + p->fFC4, 0.0f, 1.0f);
    p->fFC4 = -0.047999047f;
    if (p->state != p->prev) {
        p->prev = p->state;
        p->tAA0 = 0.0f;
    } else {
        p->tAA0 += 1.0f;
    }
}
