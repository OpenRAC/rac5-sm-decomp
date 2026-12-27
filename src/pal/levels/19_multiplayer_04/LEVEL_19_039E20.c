/* RAC5 role
 * Symbol: func_039E20
 * Name: UpdateMultiplayerPlayer
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: medium
 * Behavior: Updates player state, clamps the blend value and resets the
 *   state timer on a transition.
 * Evidence: The previous state controls the timer. The purpose of the
 *   negative blend step is uncertain.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x039F10
 */
#define func_037D78 func_037058
#define func_039F40 func_0391D0
#define func_0470D0 func_046360
#define func_04F640 func_04EAA0
#define func_054990 func_053DF0
#define func_03AF30 func_03A1C0
#define func_03B1F8 func_03A488
#define func_03A330 func_0395C0
#define func_079388 func_079870
#define func_079328 func_079810
#define func_038420 func_0376B0
#define func_038690 func_037920
#define func_03A8A0 func_039B30
#define func_03A998 func_039C28
#define func_048718 func_0479A8
#define func_048DB8 func_048048
#define func_0497B8 func_048A48
#define func_0383A8 func_037638
#define func_026EC0 func_026A68
#define func_026F18 func_026AC0
#define func_104890 func_104FA0
#define func_026FA0 func_026B48
#define func_026D98 func_026940
#define func_05DB30 func_05CF90
#include "mp_player_update_layout.h" /* sha256: e63934c1c21737cbc87b185d6ddbd534fd9c38e559f40e2aa097572b6da32d62 */

void func_039E20(Player *p, float dt)
{
    float buf[12];
    int r1;
    int r2;

    func_037058(p);
    func_0391D0(p);
    func_046360(p);
    func_04EAA0((char *)p);
    func_053DF0((Object *)p);
    func_03A1C0(p);
    func_03A488(p);
    if (p->state != 0xD && p->state != 0x25)
        func_0395C0(p);
    if (func_079870() == 0x1000 && p->state != 0x37)
        func_079810(2);
    func_0376B0(p);
    func_037920(p);
    func_039B30((struct Obj *)p, dt);
    func_039C28((Actor *)p);
    func_0479A8(p);
    func_048048(p);
    func_048A48((struct Obj *)p);
    p->t2C0 += 1.0f;
    if (p->cnt984 != 0) {
        p->cnt984 -= 1;
        if ((float)p->cnt984 < 0.0f)
            p->cnt984 = 0;
    }
    if (func_037638((char *)p) == 0) {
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
    func_026A68(r2, p->flags.w.hi.b0);
    func_026A68(r1, p->flags.w.hi.b0);
    if (func_026AC0(r2) != 0 || func_026AC0(r1) != 0) {
        func_104FA0(buf, (float *)p);
        func_026B48(r2, p->flags.w.hi.b0, 0.016666668f, buf);
        func_026B48(r1, p->flags.w.hi.b0, 0.016666668f, buf);
        if (p->bFCC != 0)
            func_026940((Obj *)r2, &p->f994, 0.016666668f);
    }
    func_05CF90(p, 0);
    p->fFC0 = Clamp(p->fFC0 + p->fFC4, 0.0f, 1.0f);
    p->fFC4 = -0.047999047f;
    if (p->state != p->prev) {
        p->prev = p->state;
        p->tAA0 = 0.0f;
    } else {
        p->tAA0 += 1.0f;
    }
}
