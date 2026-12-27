/* RAC5 role
 * Symbol: func_03AB90
 * Name: UpdatePlayerFrame
 * Kind: descriptive
 * Subsystem: Player / Update
 * Confidence: high
 * Behavior: Updates equipment, travel effects, tilt and animation, then follows the
 *   player with the linked object. Clamps the blend to zero through one and sets its next
 *   change to about -0.048.
 * Evidence: UpdatePlayer calls this pass. UpdateGadgetArmAnimation and UpdateTravelEffect
 *   precede EnterPlayerState. A state change resets the frame count.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x03AC80
 */
#include "mp_player_update_layout.h" /* sha256: e63934c1c21737cbc87b185d6ddbd534fd9c38e559f40e2aa097572b6da32d62 */

void func_03AB90(Player *p, float dt)
{
    float buf[12];
    int r1;
    int r2;

    func_037D78(p);
    func_039F40(p);
    func_0470D0(p);
    func_04F640((char *)p);
    func_054990((Object *)p);
    func_03AF30(p);
    func_03B1F8(p);
    if (p->state != 0xD && p->state != 0x25)
        func_03A330(p);
    if (func_079388() == 0x1000 && p->state != 0x37)
        func_079328(2);
    func_038420(p);
    func_038690(p);
    func_03A8A0((struct Obj *)p, dt);
    func_03A998((Actor *)p);
    func_048718(p);
    func_048DB8(p);
    func_0497B8((struct Obj *)p);
    p->t2C0 += 1.0f;
    if (p->cnt984 != 0) {
        p->cnt984 -= 1;
        if ((float)p->cnt984 < 0.0f)
            p->cnt984 = 0;
    }
    if (func_0383A8((char *)p) == 0) {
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
    func_026EC0(r2, p->flags.w.hi.b0);
    func_026EC0(r1, p->flags.w.hi.b0);
    if (func_026F18(r2) != 0 || func_026F18(r1) != 0) {
        func_104890(buf, (float *)p);
        func_026FA0(r2, p->flags.w.hi.b0, 0.016666668f, buf);
        func_026FA0(r1, p->flags.w.hi.b0, 0.016666668f, buf);
        if (p->bFCC != 0)
            func_026D98((Obj *)r2, &p->f994, 0.016666668f);
    }
    func_05DB30(p, 0);
    p->fFC0 = Clamp(p->fFC0 + p->fFC4, 0.0f, 1.0f);
    p->fFC4 = -0.047999047f;
    if (p->state != p->prev) {
        p->prev = p->state;
        p->tAA0 = 0.0f;
    } else {
        p->tAA0 += 1.0f;
    }
}
