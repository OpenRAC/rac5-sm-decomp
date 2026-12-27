/* RAC5 role
 * Symbol: func_034CB0
 * Name: UpdateMultiplayerPlayer
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: medium
 * Behavior: Updates player state, clamps the blend value and resets the
 *   state timer on a transition.
 * Evidence: The previous state controls the timer. The purpose of the
 *   negative blend step is uncertain.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x034D40
 */
#define func_037D78 func_032060
#define func_039F40 func_034060
#define func_0470D0 func_0411F0
#define func_04F640 func_048C68
#define func_054990 func_04DFB8
#define func_03AF30 func_035050
#define func_03B1F8 func_035318
#define func_03A330 func_034450
#define func_079388 func_066FF8
#define func_079328 func_066F98
#define func_038420 func_032540
#define func_038690 func_0327B0
#define func_03A8A0 func_0349C0
#define func_03A998 func_034AB8
#define func_048718 func_041D40
#define func_048DB8 func_0423E0
#define func_0497B8 func_042DE0
#define func_0383A8 func_0324C8
#define func_0037D8 func_003798
#define func_026EC0 func_0239C8
#define func_026F18 func_023A20
#define func_104890 func_0DCCD8
#define func_026FA0 func_023AA8
#define func_026D98 func_0238A0
#define func_05DB30 func_0570B8
#include "mp_player_update_layout.h" /* sha256: e63934c1c21737cbc87b185d6ddbd534fd9c38e559f40e2aa097572b6da32d62 */

void func_034CB0(Player *p, float dt)
{
    float buf[12];
    int r1;
    int r2;

    func_032060(p);
    func_034060(p);
    func_0411F0(p);
    func_048C68((char *)p);
    func_04DFB8((Object *)p);
    func_035050(p);
    func_035318(p);
    if (p->state != 0xD && p->state != 0x25)
        func_034450(p);
    if (func_066FF8() == 0x1000 && p->state != 0x37)
        func_066F98(2);
    func_032540(p);
    func_0327B0(p);
    func_0349C0((struct Obj *)p, dt);
    func_034AB8((Actor *)p);
    func_041D40(p);
    func_0423E0(p);
    func_042DE0((struct Obj *)p);
    p->t2C0 += 1.0f;
    if (p->cnt984 != 0) {
        p->cnt984 -= 1;
        if ((float)p->cnt984 < 0.0f)
            p->cnt984 = 0;
    }
    if (func_0324C8((char *)p) == 0) {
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
        func_003798();
    r2 = (int)p + 0x5EC;
    r1 = (int)p + 0x7A8;
    func_0239C8(r2, p->flags.w.hi.b0);
    func_0239C8(r1, p->flags.w.hi.b0);
    if (func_023A20(r2) != 0 || func_023A20(r1) != 0) {
        func_0DCCD8(buf, (float *)p);
        func_023AA8(r2, p->flags.w.hi.b0, 0.016666668f, buf);
        func_023AA8(r1, p->flags.w.hi.b0, 0.016666668f, buf);
        if (p->bFCC != 0)
            func_0238A0((Obj *)r2, &p->f994, 0.016666668f);
    }
    func_0570B8(p, 0);
    p->fFC0 = Clamp(p->fFC0 + p->fFC4, 0.0f, 1.0f);
    p->fFC4 = -0.047999047f;
    if (p->state != p->prev) {
        p->prev = p->state;
        p->tAA0 = 0.0f;
    } else {
        p->tAA0 += 1.0f;
    }
}
