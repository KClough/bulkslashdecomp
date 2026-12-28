/* Made by port/tools/translate.py from match/: change that, not this. */
#include "game.h"
#include "english.h"
#include "title.h"
#include "main.h"

/* 06026000 */
u32 title_title_main(void)
{
    title_title_run();
    return 0;
}

/* 06026018 */
u32 title_title_main_2(void)
{
    title_title_run();
    return 0;
}

/* 06026030 */
u32 title_title_run(void)
{
    w32s(0x060FFC3Cu, (u32)0x060B0000u);
    w8s(0x060FFC12u, (u32)1);
    (s32)main_allow_soft_reset((u32)1);
    (s32)title_title_loop();
    if ((r32s(0x06038FF4u) == 2))
    {
        w16s(0x06022518u, (u32)(-1));
    }
    else
    {
        w16s(0x06022518u, (u32)0);
    }
    (s32)main_allow_soft_reset((u32)0);
    return 0;
}

/* 06026090 */
u32 title_part_title_menu(u32 a0)
{
    const u32 fp = guest_sp -= 16u;
    s16 number_ = 0, state_ = 0;
    s32 depth_ = 0, depth2_ = 0;
    s8 part_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
    u32 t11, t12, t13, t14, t15, t16;
    (number_ = (s16)a0);
    if ((r16s((u32)((u32)0x060367F0u + (u32)number_ * 160u)) > 0))
    {
        (t1 = (u32)((u32)0x060367F0u + (u32)number_ * 160u), w16s(t1, (u32)(r16s(t1) | (-32640))));
        (t2 = ((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 2u), w16s(t2, (u32)(r16s(t2) | (-31872))));
        (t3 = (u32)((u32)0x060367F0u + (u32)number_ * 160u), w16s(t3, (u32)(r16s(t3) | 128)));
        (t4 = ((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 2u), w16s(t4, (u32)(r16s(t4) | (-31872))));
        w16s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 76u), (u32)0);
        w32s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 8u), (u32)0);
        w32s((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 8u) + 4u), (u32)5767168);
        (depth_ = ((r32s(0x060FFC68u) >> 1) | 1));
        w32s((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 8u) + 8u), (u32)depth_);
        w16u(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 78u), (u32)2);
        w16s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 84u), (u32)272);
        (part_ = r8s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 73u)));
        (t5 = (u32)((u32)0x060367F0u + (u32)part_ * 160u), w16s(t5, (u32)(r16s(t5) | 128)));
        (t6 = ((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 2u), w16s(t6, (u32)(r16s(t6) | (-31872))));
        w32s(((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 8u), (u32)0);
        w32s((((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 8u) + 4u), (u32)3670016);
        w32s((((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 8u) + 8u), (u32)depth_);
        w16u(((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 78u), (u32)3);
        w16s(((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 84u), (u32)288);
        (part_ = r8s(((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 73u)));
        w16s(((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 76u), (u32)(-1));
    }
    switch (r16s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 6u)))
    {
        case 0:
            (part_ = r8s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 73u)));
            if ((r16s(0x06038FF0u) & 32))
            {
                w16s(((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 76u), (u32)(-1));
            }
            else
            {
                w16s(((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 76u), (u32)0);
            }
            if (r16s(0x06014F84u))
            {
                (t7 = ((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 6u), t8 = (u32)r16s(t7), w16s(t7, (u32)((s32)((u32)((s16)t8) + (u32)1))), (s16)t8);
                w16s((u32)((u32)((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 144u)), (u32)0);
                w16s((u32)((u32)((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 144u) + 2u), (u32)32);
            }
            break;
            ;
        case 1:
            (state_ = r16s((u32)((u32)((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 144u))));
            if ((!state_))
            {
                (t9 = (u32)((u32)((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 144u)), t10 = (u32)r16s(t9), w16s(t9, (u32)((s32)((u32)((s16)t10) + (u32)1))), (s16)t10);
                (part_ = r8s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 73u)));
                w16s(((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 76u), (u32)0);
                w32s(((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 8u), (u32)state_);
                w32s((((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 8u) + 4u), (u32)2883584);
                (depth2_ = ((r32s(0x060FFC68u) >> 1) | 1));
                w32s((((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 8u) + 8u), (u32)depth2_);
                w16u(((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 78u), (u32)0);
                w16s(((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 84u), (u32)256);
                (part_ = r8s(((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 73u)));
                (t11 = (u32)((u32)0x060367F0u + (u32)part_ * 160u), w16s(t11, (u32)(r16s(t11) | 128)));
                (t12 = ((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 2u), w16s(t12, (u32)(r16s(t12) | (-31872))));
                w16s(((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 76u), (u32)0);
                w32s((((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 8u) + 4u), (u32)3932160);
                w32s((((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 8u) + 8u), (u32)depth2_);
                w16u(((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 78u), (u32)1);
                w16s(((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 84u), (u32)256);
            }
            (part_ = r8s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 73u)));
            (t13 = (u32)((s32)slMulFX((u32)((s32)((u32)((s32)((u32)r16s((u32)((u32)((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 144u) + 2u)) * (u32)512)) << 2)), (u32)(-14680064))), w32s(((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 8u), t13));
            if ((!r16s(0x06014F80u)))
            {
                w16s(((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 84u), (u32)256);
            }
            else
            {
                w16s(((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 84u), (u32)272);
            }
            (part_ = r8s(((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 73u)));
            (t14 = (u32)((s32)slMulFX((u32)((s32)((u32)((s32)((u32)r16s((u32)((u32)((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 144u) + 2u)) * (u32)512)) << 2)), (u32)14680064)), w32s(((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 8u), t14));
            if ((!r16s(0x06014F80u)))
            {
                w16s(((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 84u), (u32)272);
            }
            else
            {
                w16s(((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 84u), (u32)256);
            }
            if ((r16s((u32)((u32)((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 144u) + 2u)) && (!(t15 = (u32)((u32)((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 144u) + 2u), w16s(t15, (u32)((s32)((u32)r16s(t15) - (u32)1)))))))
            {
                w16s(0x06014F7Cu, (u32)0);
                (s32)title_new_part((u32)1, (u32)(fp + 0u), (u32)0, (u32)0);
            }
            break;
            ;
    }
    guest_sp = fp + 16u;
    return 0;
}

/* 060263B4 */
u32 title_part_title_cursor(u32 a0)
{
    s16 part_ = 0;
    u32 t1, t2;
    (part_ = (s16)a0);
    if ((r16s((u32)((u32)0x060367F0u + (u32)part_ * 160u)) > 0))
    {
        (t1 = (u32)((u32)0x060367F0u + (u32)part_ * 160u), w16s(t1, (u32)(r16s(t1) | (-32640))));
        (t2 = ((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 2u), w16s(t2, (u32)(r16s(t2) | (-31872))));
        w32s(((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 8u), (u32)(-2097152));
        w32s((((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 8u) + 8u), (u32)((r32s(0x060FFC68u) >> 1) | 1));
        w16u(((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 78u), (u32)4);
        w16s(((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 84u), (u32)256);
    }
    w32s((((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 8u) + 4u), (u32)((s32)((u32)((s32)((u32)r16s(0x06014F80u) * (u32)1048576)) + (u32)2883584)));
    return 0;
}

/* 06026440 */
u32 title_part_title_cursor_2(u32 a0)
{
    s16 part_ = 0;
    u32 t1, t2;
    (part_ = (s16)a0);
    if ((r16s((u32)((u32)0x060367F0u + (u32)part_ * 160u)) > 0))
    {
        (t1 = (u32)((u32)0x060367F0u + (u32)part_ * 160u), w16s(t1, (u32)(r16s(t1) | (-32640))));
        (t2 = ((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 2u), w16s(t2, (u32)(r16s(t2) | (-31872))));
        w32s(((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 8u), (u32)(-4718592));
        w32s((((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 8u) + 8u), (u32)((r32s(0x060FFC68u) >> 1) | 1));
        w16u(((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 78u), (u32)4);
        w16s(((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 84u), (u32)256);
    }
    w32s((((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 8u) + 4u), (u32)((s32)((u32)((s32)((u32)r16s(0x06014F80u) * (u32)1048576)) - (u32)6946816)));
    return 0;
}

/* 060264CC */
u32 title_part_pad_cursor(u32 a0)
{
    if (english)
        return english_part_pad_cursor(a0);
    const u32 fp = guest_sp -= 8u;
    s16 number_ = 0;
    u32 t1, t2;
    (number_ = (s16)a0);
    zero(fp + 0u, 6u);
    w16s((fp + 0u), (u32)16);
    w16s((fp + 2u), (u32)0);
    w16s((fp + 4u), (u32)48);
    if ((r16s((u32)((u32)0x060367F0u + (u32)number_ * 160u)) > 0))
    {
        (t1 = (u32)((u32)0x060367F0u + (u32)number_ * 160u), w16s(t1, (u32)(r16s(t1) | (-32640))));
        (t2 = ((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 2u), w16s(t2, (u32)(r16s(t2) | (-31872))));
        w32s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 8u), (u32)0);
        w32s((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 8u) + 4u), (u32)(-65536));
        w32s((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 8u) + 8u), (u32)((r32s(0x060FFC68u) >> 1) | 1));
        w16u(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 78u), (u32)((s32)((u32)r16s((u32)((u32)0x06014F7Cu)) + (u32)6)));
        w16s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 84u), (u32)((s32)((u32)r16s((u32)((u32)(fp + 0u) + (u32)r16s((u32)((u32)0x06014F7Cu)) * 2u)) + (u32)256)));
        w16s((u32)((u32)((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 144u)), (u32)r16s((u32)((u32)0x06014F7Cu)));
    }
    if ((r16s((u32)((u32)((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 144u))) != r16s((u32)((u32)0x06014F7Cu))))
    {
        w16u(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 78u), (u32)((s32)((u32)r16s((u32)((u32)0x06014F7Cu)) + (u32)6)));
        w16s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 84u), (u32)((s32)((u32)r16s((u32)((u32)(fp + 0u) + (u32)r16s((u32)((u32)0x06014F7Cu)) * 2u)) + (u32)256)));
        w16s((u32)((u32)((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 144u)), (u32)r16s((u32)((u32)0x06014F7Cu)));
    }
    guest_sp = fp + 8u;
    return 0;
}

/* 060265A8 */
u32 title_part_gallery_arrows(u32 a0)
{
    s16 number_ = 0, after_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7;
    (number_ = (s16)a0);
    (after_ = (s16)r8s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 73u)));
    if ((r16s((u32)((u32)0x060367F0u + (u32)number_ * 160u)) > 0))
    {
        (t1 = (u32)((u32)0x060367F0u + (u32)number_ * 160u), w16s(t1, (u32)(r16s(t1) | (-32640))));
        (t2 = ((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 2u), w16s(t2, (u32)(r16s(t2) | (-31872))));
        w32s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 8u), (u32)7864320);
        w32s((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 8u) + 4u), (u32)6291456);
        w32s((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 8u) + 8u), (u32)((r32s(0x060FFC68u) >> 1) | 1));
        w16u(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 78u), (u32)19);
        w16s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 84u), (u32)272);
        (t3 = (u32)((u32)0x060367F0u + (u32)after_ * 160u), w16s(t3, (u32)(r16s(t3) | 128)));
        (t4 = ((u32)((u32)0x060367F0u + (u32)after_ * 160u) + 2u), w16s(t4, (u32)(r16s(t4) | 768)));
        w32s(((u32)((u32)0x060367F0u + (u32)after_ * 160u) + 8u), (u32)1048576);
        (t5 = (u32)w32s((((u32)((u32)0x060367F0u + (u32)after_ * 160u) + 8u) + 8u), (u32)0), w32s((((u32)((u32)0x060367F0u + (u32)after_ * 160u) + 8u) + 4u), t5));
        w16u(((u32)((u32)0x060367F0u + (u32)after_ * 160u) + 78u), (u32)20);
        w16s(((u32)((u32)0x060367F0u + (u32)after_ * 160u) + 84u), (u32)272);
    }
    if ((r16s((u32)((u32)((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 144u) + 4u)) && (!(t6 = (u32)((u32)((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 144u) + 4u), w16s(t6, (u32)((s32)((u32)r16s(t6) - (u32)1)))))))
    {
        if ((!r16s((u32)((u32)((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 144u) + 2u))))
        {
            w16s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 84u), (u32)272);
        }
        else
        {
            w16s(((u32)((u32)0x060367F0u + (u32)after_ * 160u) + 84u), (u32)272);
        }
    }
    if (r16s(0x06014F84u))
    {
        if ((r16s(0x06014F84u) < 0))
        {
            w16s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 84u), (u32)256);
            w16s((u32)((u32)((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 144u) + 2u), (u32)0);
            w16s((u32)((u32)((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 144u) + 4u), (u32)8);
        }
        else
        {
            w16s(((u32)((u32)0x060367F0u + (u32)after_ * 160u) + 84u), (u32)256);
            w16s((u32)((u32)((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 144u) + 2u), (u32)1);
            w16s((u32)((u32)((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 144u) + 4u), (u32)8);
        }
    }
    if ((!r16s((u32)((u32)0x06014F7Cu))))
    {
        w16s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 76u), (u32)(-1));
    }
    else
    {
        w16s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 76u), (u32)0);
    }
    if ((r16s((u32)((u32)0x06014F7Cu)) == ((s32)((u32)r16s((u32)((u32)0x06014F7Cu + 2u)) - (u32)1))))
    {
        w16s(((u32)((u32)0x060367F0u + (u32)after_ * 160u) + 76u), (u32)(-1));
    }
    else
    {
        w16s(((u32)((u32)0x060367F0u + (u32)after_ * 160u) + 76u), (u32)0);
    }
    return 0;
}

/* 06026754 */
u32 title_part_gallery_number(u32 a0)
{
    s16 part2_ = 0;
    s32 part_ = 0;
    u32 t1, t2, t3, t4;
    (part2_ = (s16)a0);
    (part_ = (s32)r8s(((u32)((u32)0x060367F0u + (u32)part2_ * 160u) + 73u)));
    if ((r16s((u32)((u32)0x060367F0u + (u32)part2_ * 160u)) > 0))
    {
        (t1 = (u32)((u32)0x060367F0u + (u32)part2_ * 160u), w16s(t1, (u32)(r16s(t1) | (-32640))));
        (t2 = ((u32)((u32)0x060367F0u + (u32)part2_ * 160u) + 2u), w16s(t2, (u32)(r16s(t2) | (-31872))));
        w32s(((u32)((u32)0x060367F0u + (u32)part2_ * 160u) + 8u), (u32)(-9437184));
        w32s((((u32)((u32)0x060367F0u + (u32)part2_ * 160u) + 8u) + 4u), (u32)(-5767168));
        w32s((((u32)((u32)0x060367F0u + (u32)part2_ * 160u) + 8u) + 8u), (u32)((r32s(0x060FFC68u) >> 1) | 1));
        w16u(((u32)((u32)0x060367F0u + (u32)part2_ * 160u) + 78u), (u32)((s32)((u32)(r16s((u32)((u32)0x06036730u + (u32)r16s(0x06014F7Cu) * 2u)) / 10) + (u32)9)));
        w16s(((u32)((u32)0x060367F0u + (u32)part2_ * 160u) + 84u), (u32)256);
        (t3 = (u32)((u32)0x060367F0u + (u32)((s16)part_) * 160u), w16s(t3, (u32)(r16s(t3) | 128)));
        (t4 = ((u32)((u32)0x060367F0u + (u32)((s16)part_) * 160u) + 2u), w16s(t4, (u32)(r16s(t4) | 768)));
        w32s(((u32)((u32)0x060367F0u + (u32)((s16)part_) * 160u) + 8u), (u32)524288);
        w32s((((u32)((u32)0x060367F0u + (u32)((s16)part_) * 160u) + 8u) + 8u), (u32)0);
        w32s((((u32)((u32)0x060367F0u + (u32)((s16)part_) * 160u) + 8u) + 4u), (u32)0);
        w16u(((u32)((u32)0x060367F0u + (u32)((s16)part_) * 160u) + 78u), (u32)((s32)((u32)(r16s((u32)((u32)0x06036730u + (u32)r16s(0x06014F7Cu) * 2u)) % 10) + (u32)9)));
        w16s(((u32)((u32)0x060367F0u + (u32)((s16)part_) * 160u) + 84u), (u32)256);
    }
    if ((r16s(0x06014F7Cu) != r16s((u32)((u32)0x06014F7Cu + 6u))))
    {
        w16u(((u32)((u32)0x060367F0u + (u32)part2_ * 160u) + 78u), (u32)((s32)((u32)(r16s((u32)((u32)0x06036730u + (u32)r16s(0x06014F7Cu) * 2u)) / 10) + (u32)9)));
        w16u(((u32)((u32)0x060367F0u + (u32)((s16)part_) * 160u) + 78u), (u32)((s32)((u32)(r16s((u32)((u32)0x06036730u + (u32)r16s(0x06014F7Cu) * 2u)) % 10) + (u32)9)));
    }
    return 0;
}

/* 060268CC */
u32 title_init_title(void)
{
    const u32 fp = guest_sp -= 16u;
    library(0x0601D10Eu, (0));
    slSynch();
    (s32)title_clear_screens();
    library(0x0601D038u, (1), (u32)((u32)24));
    (s32)slDynamicFrame((u32)1);
    library(0x0601D86Cu, (1), (u32)((u32)2));
    library(0x0601D4D4u, (2), (u32)((u32)16), (u32)((u32)0));
    library(0x0601D54Cu, (3), (u32)((u32)0x25E00000u), (u32)((u32)0), (u32)((u32)49152));
    library(0x0601D5E8u, (4), (u32)((u32)635535360), (u32)((u32)635535360), (u32)((u32)635535360), (u32)((u32)635535360));
    library(0x0601D5DCu, (1), (u32)((u32)1));
    library(0x0601D4E0u, (2), (u32)((u32)16), (u32)((u32)0));
    library(0x0601D530u, (3), (u32)((u32)635830272), (u32)((u32)0), (u32)((u32)49152));
    library(0x0602B280u, (4), (u32)((u32)635928576), (u32)((u32)635928576), (u32)((u32)635928576), (u32)((u32)635928576));
    library(0x0602B334u, (1), (u32)((u32)1));
    library(0x0602B340u, (1), (u32)((u32)0));
    library(0x0602B348u, (2), (u32)((u32)1), (u32)((u32)1));
    library(0x0602B348u, (2), (u32)((u32)0), (u32)((u32)2));
    library(0x0602B348u, (2), (u32)((u32)(-7)), (u32)((u32)3));
    library(0x0602B354u, (1), (u32)((u32)2));
    library(0x0602B360u, (1), (u32)((u32)1));
    library(0x0601D0F0u, (2), (u32)((u32)635961342), (u32)((u32)32768));
    (s32)main_start_color_fade((u32)1, (u32)0, (u32)4096, (u32)2048, (u32)0, (u32)0);
    (s32)main_color_fade_task();
    (s32)main_send_palettes();
    w32s(0x060FFD30u, (u32)w32s(0x060FFD34u, (u32)w32s(0x060FFD40u, (u32)w32s(0x060FFD44u, (u32)0))));
    w16s(0x060FFD50u, (u32)w16s(0x060FFD52u, (u32)w16s(0x060FFD54u, (u32)w16s(0x060FFD56u, (u32)0))));
    (s32)title_new_part((u32)0, (u32)(fp + 0u), (u32)0, (u32)0);
    w16s(0x06014F7Cu, (u32)1);
    w16s((u32)((u32)0x06014F7Cu + 4u), (u32)0);
    w16s((u32)((u32)0x06014F7Cu + 8u), (u32)0);
    w32s(0x06038FF4u, (u32)0);
    w16s(0x060367A0u, (u32)1800);
    (s32)library(0x0601CB68u, (1), (u32)((u32)67));
    guest_sp = fp + 16u;
    return 0;
}

/* 06026A98 */
u32 title_title_step(void)
{
    if ((!(r16s(0x06038FF0u) & 3)))
    {
        if ((!r16s(0x06014F84u)))
        {
            (s32)title_read_menu_pad();
            if ((!(r16u(0x06038FF2u) & 2048)))
            {
                w16s(0x06014F84u, (u32)1);
                w16s(0x060367A0u, (u32)(-1));
                (s32)(effect_asked((u32)1, 0u), main_sound_play((u32)1));
            }
        }
        else
        {
            if ((!r16s(0x06014F7Cu)))
            {
                (s32)title_read_menu_pad();
                if ((!(r16u(0x06038FF2u) & 4096)))
                {
                    w16s((u32)((u32)0x06014F7Cu + 4u), (u32)(((s32)((u32)r16s((u32)((u32)0x06014F7Cu + 4u)) - (u32)1)) & 1));
                    (s32)(effect_asked((u32)0, 0u), main_sound_play((u32)0));
                }
                if ((!(r16u(0x06038FF2u) & 8192)))
                {
                    w16s(0x06014F80u, (u32)(((s32)((u32)r16s(0x06014F80u) + (u32)1)) & 1));
                    (s32)(effect_asked((u32)0, 0u), main_sound_play((u32)0));
                }
                if ((3584 != (r16u(0x06038FF2u) & 3584)))
                {
                    if ((!r16s(0x06014F80u)))
                    {
                        w32s(0x06038FF4u, (u32)2);
                    }
                    else
                    {
                        w32s(0x06038FF4u, (u32)(-1));
                    }
                    (s32)(effect_asked((u32)1, 0u), main_sound_play((u32)1));
                }
                if ((!(r16u(0x06038FF2u) & 256)))
                {
                    w32s(0x06038FF4u, (u32)(-2));
                    (s32)(effect_asked((u32)22, 0u), main_sound_play((u32)22));
                }
            }
        }
    }
    return 0;
}

/* 06026B9C */
u32 title_end_title(void)
{
    s32 value_ = 0;
    u32 t1;
    (s32)main_cd_music_fade_out((u32)32);
    (value_ = 0);
    do
    {
        (t1 = (u32)value_, (value_ = (s32)((u32)value_ + (u32)1)), (s32)t1);
        main_cd_music_task();
        (s32)title_menu_frame();
    }
    while ((value_ <= 31));
    (s32)main_cd_music_stop();
    library(0x0601D038u, (1), (u32)((u32)0));
    slSynch();
    return 0;
}

/* 06026C00 */
u32 title_title_loop(void)
{
    const u32 fp = guest_sp -= 40u;
    s32 value_ = 0;
    u32 last = 0;
    u32 t1, t2, t3;
    zero(fp + 0u, 12u);
    w32s((fp + 0u), (u32)(-256));
    w32s((fp + 4u), (u32)(-256));
    w32s((fp + 8u), (u32)(-256));
    zero(fp + 12u, 12u);
    w32s((fp + 12u), (u32)0);
    w32s((fp + 16u), (u32)0);
    w32s((fp + 20u), (u32)0);
    zero(fp + 24u, 12u);
    w32s((fp + 24u), (u32)(-80));
    w32s((fp + 28u), (u32)(-80));
    w32s((fp + 32u), (u32)(-80));
    do
    {
        last = title_init_title();
        (s32)(last = main_cd_music_play((u32)0));
        (s32)(last = main_start_color_offset_fade((u32)0, (u32)67, (u32)16, (u32)(fp + 0u), (u32)(fp + 12u)));
        last = slSynch();
        last = library(0x0601D104u, (0));
        last = slSynch();
        for (; ; )
        {
            if (r32s(0x06038FF4u))
            {
                break;
            }
            last = title_title_step();
            if (((r16s(0x060367A0u) > 0) && (!(t1 = 0x060367A0u, w16s(t1, (u32)((s32)((u32)r16s(t1) - (u32)1)))))))
            {
                w32s(0x06038FF4u, (u32)1);
            }
            last = main_cd_music_task();
            (s32)(last = title_menu_frame());
        }
        (s32)(last = main_start_color_offset_fade((u32)0, (u32)67, (u32)16, (u32)(fp + 12u), (u32)(fp + 0u)));
        if ((r32s(0x06038FF4u) == (-1)))
        {
            (value_ = 0);
            do
            {
                (t3 = (u32)value_, (value_ = (s32)((u32)value_ + (u32)1)), (s32)t3);
                last = main_cd_music_task();
                (s32)(last = title_menu_frame());
            }
            while ((value_ <= 17));
            (s32)(last = main_cd_music_stop());
            (s32)(last = title_options_menu());
            if (r16s(0x06023550u))
            {
                w32s(0x06038FF4u, (u32)1);
            }
        }
    }
    while ((r32s(0x06038FF4u) < 0));
    last = title_end_title();
    guest_sp = fp + 40u;
    return last;
}

/* 06026DB8 */
u32 title_init_options(void)
{
    s32 i_ = 0, j_ = 0;
    u32 t1, t2, t3;
    library(0x0601D038u, (1), (u32)((u32)24));
    (s32)slDynamicFrame((u32)1);
    library(0x0601D86Cu, (1), (u32)((u32)0));
    library(0x0601D86Cu, (1), (u32)((u32)1));
    library(0x0601D4D4u, (2), (u32)((u32)16), (u32)((u32)0));
    library(0x0601D54Cu, (3), (u32)((u32)0x25E00000u), (u32)((u32)0), (u32)((u32)49152));
    library(0x0601D5E8u, (4), (u32)((u32)635535360), (u32)((u32)635535360), (u32)((u32)635535360), (u32)((u32)635535360));
    library(0x0601D5DCu, (1), (u32)((u32)1));
    library(0x0601D4E0u, (2), (u32)((u32)0), (u32)((u32)0));
    library(0x0601D530u, (3), (u32)((u32)635568128), (u32)((u32)2048), (u32)((u32)49152));
    library(0x0602B280u, (4), (u32)((u32)635633664), (u32)((u32)635633664), (u32)((u32)635633664), (u32)((u32)635633664));
    library(0x0602B334u, (1), (u32)((u32)0));
    library(0x0602B340u, (1), (u32)((u32)0));
    library(0x0602B348u, (2), (u32)((u32)1), (u32)((u32)1));
    library(0x0602B348u, (2), (u32)((u32)0), (u32)((u32)2));
    library(0x0602B348u, (2), (u32)((u32)(-7)), (u32)((u32)3));
    w32s(0x060FFD30u, (u32)w32s(0x060FFD34u, (u32)w32s(0x060FFD40u, (u32)w32s(0x060FFD44u, (u32)0))));
    (s32)library(0x0601CB68u, (1), (u32)((u32)3));
    library(0x0602B374u, (2), (u32)((u32)(-4194304)), (u32)((u32)0));
    (s32)title_clear_menu_pad();
    (i_ = 0);
    for ((j_ = 0); (j_ <= 6); (t1 = (u32)j_, (j_ = (s32)((u32)j_ + (u32)1)), (s32)t1))
    {
        if (r8u((u32)((u32)0x06023608u + (u32)j_)))
        {
            w16s((u32)((u32)0x06036710u + (u32)i_ * 2u), (u32)j_);
            (t2 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t2);
        }
    }
    if ((!i_))
    {
        w16s((u32)((u32)0x06036710u), (u32)0);
        (i_ = 1);
        w16s(0x06036704u, (u32)20);
    }
    else
    {
        w16s(0x06036704u, (u32)((s32)((u32)i_ * (u32)76)));
    }
    for (; (i_ <= 7); (t3 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t3))
    {
        w16s((u32)((u32)0x06036710u + (u32)i_ * 2u), (u32)(-1));
    }
    w16s(0x0603670Cu, (u32)w16u(0x060366F4u, (u32)w16s(0x060366F8u, (u32)0)));
    return 0;
}

/* 06026F54 */
u32 title_text_at(u32 a0, u32 a1, u32 a2)
{
    s32 screen_ = 0, column_ = 0, row_ = 0;
    (screen_ = (s32)a0);
    (column_ = (s32)a1);
    (row_ = (s32)a2);
    return (u32)((s32)((u32)screen_ + (u32)((s32)((u32)((s32)((u32)(column_ & 63) + (u32)((s32)((u32)(row_ & 63) * (u32)64)))) * (u32)2))));
    return 0;
}

/* 06026F78 */
u32 title_draw_menu_digit(u32 a0, u32 a1, u32 a2)
{
    s32 digit_ = 0, menu_text_color_now_ = 0;
    u32 where_ = 0;
    u16 color_ = 0;
    (digit_ = (s32)a0);
    (where_ = (u32)a1);
    (color_ = (u16)a2);
    (menu_text_color_now_ = (s32)((u32)(((s32)((u32)((s32)((u32)(((s32)((u32)digit_ + (u32)1)) >> 3) * (u32)48)) + (u32)((s32)((u32)(((s32)((u32)digit_ + (u32)1)) & 7) * (u32)2)))) | color_) + (u32)r16u(0x060366F6u)));
    w16s((u32)where_, (u32)menu_text_color_now_);
    w16s((u32)((u32)where_ + 2u), (u32)((s32)((u32)menu_text_color_now_ + (u32)1)));
    w16s((u32)((u32)where_ + 128u), (u32)((s32)((u32)menu_text_color_now_ + (u32)16)));
    w16s((u32)((u32)where_ + 130u), (u32)((s32)((u32)menu_text_color_now_ + (u32)17)));
    w16s((u32)((u32)where_ + 256u), (u32)((s32)((u32)menu_text_color_now_ + (u32)32)));
    w16s((u32)((u32)where_ + 258u), (u32)((s32)((u32)menu_text_color_now_ + (u32)33)));
    return 0;
}

/* 06026FDC */
u32 title_draw_menu_letter(u32 a0, u32 a1, u32 a2)
{
    s32 letter_ = 0, menu_text_color_now_ = 0;
    u32 where_ = 0;
    u16 color_ = 0;
    (letter_ = (s32)a0);
    (where_ = (u32)a1);
    (color_ = (u16)a2);
    (menu_text_color_now_ = (s32)((u32)(((s32)((u32)((s32)((u32)((s32)((u32)(((s32)((u32)letter_ - (u32)65)) >> 3) * (u32)48)) + (u32)((s32)((u32)(((s32)((u32)letter_ - (u32)65)) & 7) * (u32)2)))) + (u32)96)) | color_) + (u32)r16u(0x060366F6u)));
    w16s((u32)where_, (u32)menu_text_color_now_);
    w16s((u32)((u32)where_ + 2u), (u32)((s32)((u32)menu_text_color_now_ + (u32)1)));
    w16s((u32)((u32)where_ + 128u), (u32)((s32)((u32)menu_text_color_now_ + (u32)16)));
    w16s((u32)((u32)where_ + 130u), (u32)((s32)((u32)menu_text_color_now_ + (u32)17)));
    w16s((u32)((u32)where_ + 256u), (u32)((s32)((u32)menu_text_color_now_ + (u32)32)));
    w16s((u32)((u32)where_ + 258u), (u32)((s32)((u32)menu_text_color_now_ + (u32)33)));
    return 0;
}

/* 06027044 */
u32 title_draw_menu_text(u32 a0, u32 a1, u32 a2)
{
    u32 text_ = 0, where_ = 0;
    u16 color_ = 0;
    s8 c_ = 0;
    u32 t1, t2;
    (text_ = (u32)a0);
    (where_ = (u32)a1);
    (color_ = (u16)a2);
    while ((c_ = r8s((u32)(t2 = (u32)text_, (text_ = ((u32)text_ + 1u)), (u32)t2))))
    {
        if ((c_ != 32))
        {
            title_draw_menu_letter((u32)c_, (u32)where_, (u32)color_);
        }
        else
        {
            w16s((u32)((u32)where_), (u32)r16s((u32)((u32)0x060366F6u)));
            w16s((u32)((u32)where_ + 2u), (u32)r16s((u32)((u32)0x060366F6u)));
            w16s((u32)((u32)where_ + 128u), (u32)r16s((u32)((u32)0x060366F6u)));
            w16s((u32)((u32)where_ + 130u), (u32)r16s((u32)((u32)0x060366F6u)));
            w16s((u32)((u32)where_ + 256u), (u32)r16s((u32)((u32)0x060366F6u)));
            w16s((u32)((u32)where_ + 258u), (u32)r16s((u32)((u32)0x060366F6u)));
        }
        (where_ = ((u32)where_ + 4u));
    }
    return 0;
}

/* 060270BC */
u32 title_draw_options(void)
{
    s32 i_ = 0;
    u32 t1, t2, t3, t4, t5;
    library(0x0602B380u, (4), (u32)((u32)0), (u32)((u32)0), (u32)((u32)640), (u32)((u32)448));
    library(0x0602B39Cu, (2), (u32)((u32)0), (u32)((u32)3));
    (s32)title_fill_text((u32)((s32)title_text_at((u32)635633664, (u32)0, (u32)0)), (u32)64, (u32)64, (u32)4096);
    for ((i_ = 0); (r8s((u32)r32u((u32)((u32)0x0602FD80u + (u32)i_ * 12u))) != 32); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        (t2 = (u32)r32u((u32)((u32)0x0602FD80u + (u32)i_ * 12u)), t3 = (u32)((s32)title_text_at((u32)635633664, (u32)((u8)((s32)((u32)r32s(((u32)((u32)0x0602FD80u + (u32)i_ * 12u) + 4u)) * (u32)2))), (u32)((u8)((s32)((u32)r32s(((u32)((u32)0x0602FD80u + (u32)i_ * 12u) + 8u)) * (u32)4))))), title_draw_menu_text((u32)((u32)t2), (u32)((s32)t3), (u32)4096));
    }
    (t4 = (u32)r32u((u32)((u32)0x0602FD80u + 96u)), t5 = (u32)((s32)title_text_at((u32)635633664, (u32)((u8)((s32)((u32)r32s(((u32)((u32)0x0602FD80u + 96u) + 4u)) * (u32)2))), (u32)((u8)((s32)((u32)r32s(((u32)((u32)0x0602FD80u + 96u) + 8u)) * (u32)4))))), title_draw_menu_text((u32)((u32)t4), (u32)((s32)t5), (u32)0));
    return 0;
}

/* 060271C4 */
u32 title_draw_difficulty(u32 a0)
{
    const u32 fp = guest_sp -= 40u;
    s32 index_ = 0;
    u32 t1, t2;
    (index_ = (s32)a0);
    zero(fp + 0u, 36u);
    w32s((fp + 0u), (u32)0x060271ACu);
    w32s((fp + 4u), (u32)20);
    w32s((fp + 8u), (u32)3);
    w32s((fp + 12u), (u32)0x060271B4u);
    w32s((fp + 16u), (u32)20);
    w32s((fp + 20u), (u32)3);
    w32s((fp + 24u), (u32)0x060271BCu);
    w32s((fp + 28u), (u32)20);
    w32s((fp + 32u), (u32)3);
    (t1 = (u32)r32s((u32)((u32)(fp + 0u) + (u32)index_ * 12u)), t2 = (u32)((s32)title_text_at((u32)635633664, (u32)((u8)((s32)((u32)r32s(((u32)((u32)(fp + 0u) + (u32)index_ * 12u) + 4u)) * (u32)2))), (u32)((u8)((s32)((u32)r32s(((u32)((u32)(fp + 0u) + (u32)index_ * 12u) + 8u)) * (u32)4))))), title_draw_menu_text((u32)((s32)t1), (u32)((s32)t2), (u32)0));
    guest_sp = fp + 40u;
    return 0;
}

/* 06027244 */
u32 title_draw_music_number(u32 a0)
{
    s32 which_ = 0;
    u32 t1, t2, t3, t4;
    (which_ = (s32)a0);
    (t1 = (u32)(which_ / 10), t2 = (u32)((s32)title_text_at((u32)635633664, (u32)40, (u32)24)), title_draw_menu_digit((u32)((s32)t1), (u32)((s32)t2), (u32)0));
    (t3 = (u32)(which_ % 10), t4 = (u32)((s32)title_text_at((u32)635633664, (u32)42, (u32)24)), title_draw_menu_digit((u32)((s32)t3), (u32)((s32)t4), (u32)0));
    return 0;
}

/* 060272BC */
u32 title_draw_sound_number(u32 a0)
{
    s32 which_ = 0;
    u32 t1, t2, t3, t4;
    (which_ = (s32)a0);
    (t1 = (u32)(which_ / 10), t2 = (u32)((s32)title_text_at((u32)635633664, (u32)40, (u32)28)), title_draw_menu_digit((u32)((s32)t1), (u32)((s32)t2), (u32)0));
    (t3 = (u32)(which_ % 10), t4 = (u32)((s32)title_text_at((u32)635633664, (u32)42, (u32)28)), title_draw_menu_digit((u32)((s32)t3), (u32)((s32)t4), (u32)0));
    return 0;
}

/* 06027334 */
u32 title_draw_voice_number(u32 a0)
{
    s32 which_ = 0;
    u32 t1, t2, t3, t4, t5, t6;
    (which_ = (s32)a0);
    (t1 = (u32)(which_ / 100), t2 = (u32)((s32)title_text_at((u32)635633664, (u32)40, (u32)32)), title_draw_menu_digit((u32)((s32)t1), (u32)((s32)t2), (u32)0));
    (t3 = (u32)((s32)((u32)(which_ / 10) - (u32)((s32)((u32)(which_ / 100) * (u32)10)))), t4 = (u32)((s32)title_text_at((u32)635633664, (u32)42, (u32)32)), title_draw_menu_digit((u32)((s32)t3), (u32)((s32)t4), (u32)0));
    (t5 = (u32)(which_ % 10), t6 = (u32)((s32)title_text_at((u32)635633664, (u32)44, (u32)32)), title_draw_menu_digit((u32)((s32)t5), (u32)((s32)t6), (u32)0));
    return 0;
}

/* 060273E4 */
u32 title_draw_unused_number(u32 a0)
{
    s32 number_ = 0;
    u32 t1, t2, t3, t4;
    (number_ = (s32)a0);
    (t1 = (u32)(number_ / 10), t2 = (u32)((s32)title_text_at((u32)635633664, (u32)48, (u32)32)), title_draw_menu_digit((u32)((s32)t1), (u32)((s32)t2), (u32)0));
    (t3 = (u32)(number_ % 10), t4 = (u32)((s32)title_text_at((u32)635633664, (u32)50, (u32)32)), title_draw_menu_digit((u32)((s32)t3), (u32)((s32)t4), (u32)0));
    return 0;
}

/* 0602746C */
u32 title_draw_stereo(u32 a0)
{
    const u32 fp = guest_sp -= 24u;
    s32 index_ = 0;
    u32 t1, t2;
    (index_ = (s32)a0);
    zero(fp + 0u, 24u);
    w32s((fp + 0u), (u32)0x07D00000u);
    w32s((fp + 4u), (u32)20);
    w32s((fp + 8u), (u32)4);
    w32s((fp + 12u), (u32)0x06027464u);
    w32s((fp + 16u), (u32)20);
    w32s((fp + 20u), (u32)4);
    (t1 = (u32)r32s((u32)((u32)(fp + 0u) + (u32)index_ * 12u)), t2 = (u32)((s32)title_text_at((u32)635633664, (u32)((u8)((s32)((u32)r32s(((u32)((u32)(fp + 0u) + (u32)index_ * 12u) + 4u)) * (u32)2))), (u32)((u8)((s32)((u32)r32s(((u32)((u32)(fp + 0u) + (u32)index_ * 12u) + 8u)) * (u32)4))))), title_draw_menu_text((u32)((s32)t1), (u32)((s32)t2), (u32)0));
    guest_sp = fp + 24u;
    return 0;
}

/* 0602757C */
u32 title_step_number(u32 a0, u32 a1, u32 a2)
{
    s16 number_ = 0, step_ = 0, highest_ = 0, result_ = 0;
    (number_ = (s16)a0);
    (step_ = (s16)a1);
    (highest_ = (s16)a2);
    (result_ = (s16)((s32)((u32)number_ + (u32)step_)));
    if ((step_ >= 0))
    {
        if ((result_ > highest_))
        {
            (result_ = 0);
        }
    }
    else
    {
        if ((result_ < 0))
        {
            (result_ = (s16)highest_);
        }
    }
    return (u32)((s32)result_);
    return 0;
}

/* 060275A4 */
u32 title_read_options(void)
{
    w16s(0x06021FC0u, (u32)r16s(0x06023538u));
    w32s(0x06036720u, (u32)r16u(0x06023610u));
    w32s(0x060366F0u, (u32)r16u(0x060235E4u));
    return 0;
}

/* 060275E0 */
u32 title_write_options(void)
{
    w16s(0x06023538u, (u32)r16s(0x06021FC0u));
    w16u(0x06023610u, (u32)r16s(0x06036722u));
    return 0;
}

/* 06027630 */
u32 title_options_menu(void)
{
    const u32 fp = guest_sp -= 88u;
    u16 wait_ = 0, pad_ = 0;
    s16 choice_ = 0, move_ = 0, fire_ = 0, step_ = 0, i_ = 0, last_ = 0;
    s32 result_ = 0;
    u32 t1, t2, t3, t4;
    zero(fp + 0u, 12u);
    w32s((fp + 0u), (u32)(-256));
    w32s((fp + 4u), (u32)(-256));
    w32s((fp + 8u), (u32)(-256));
    zero(fp + 12u, 12u);
    w32s((fp + 12u), (u32)0);
    w32s((fp + 16u), (u32)0);
    w32s((fp + 20u), (u32)0);
    zero(fp + 24u, 12u);
    w32s((fp + 24u), (u32)(-128));
    w32s((fp + 28u), (u32)(-128));
    w32s((fp + 32u), (u32)(-128));
    zero(fp + 36u, 8u);
    w8u((fp + 36u), (u32)1);
    w8u((fp + 37u), (u32)0);
    w8u((fp + 38u), (u32)0);
    w8u((fp + 39u), (u32)0);
    w8u((fp + 40u), (u32)1);
    w8u((fp + 41u), (u32)1);
    w8u((fp + 42u), (u32)0);
    w8u((fp + 43u), (u32)0);
    zero(fp + 44u, 30u);
    w8u((fp + 44u), (u32)0);
    w8u((fp + 45u), (u32)0);
    w8u((fp + 46u), (u32)0);
    w8u((fp + 47u), (u32)0);
    w8u((fp + 48u), (u32)1);
    w8u((fp + 49u), (u32)0);
    w8u((fp + 50u), (u32)2);
    w8u((fp + 51u), (u32)0);
    w8u((fp + 52u), (u32)3);
    w8u((fp + 53u), (u32)0);
    w8u((fp + 54u), (u32)4);
    w8u((fp + 55u), (u32)0);
    w8u((fp + 56u), (u32)5);
    w8u((fp + 57u), (u32)0);
    w8u((fp + 58u), (u32)6);
    w8u((fp + 59u), (u32)0);
    w8u((fp + 60u), (u32)7);
    w8u((fp + 61u), (u32)0);
    w8u((fp + 62u), (u32)8);
    w8u((fp + 63u), (u32)0);
    w8u((fp + 64u), (u32)9);
    w8u((fp + 65u), (u32)0);
    w8u((fp + 66u), (u32)1);
    w8u((fp + 67u), (u32)1);
    w8u((fp + 68u), (u32)1);
    w8u((fp + 69u), (u32)2);
    w8u((fp + 70u), (u32)1);
    w8u((fp + 71u), (u32)3);
    w8u((fp + 72u), (u32)8);
    w8u((fp + 73u), (u32)1);
    (choice_ = 0);
    do
    {
        (result_ = 0);
        title_init_options();
        (s32)main_start_color_offset_fade((u32)0, (u32)1, (u32)32, (u32)(fp + 0u), (u32)(fp + 24u));
        (s32)main_start_color_offset_fade((u32)1, (u32)66, (u32)32, (u32)(fp + 0u), (u32)(fp + 12u));
        (s32)main_backup_init();
        w16s(0x06038FF4u, (u32)0);
        w32s(0x06036700u, (u32)0);
        w32s(0x06036708u, (u32)0);
        w32s(0x060366FCu, (u32)0);
        title_read_options();
        w16u(0x060366F6u, (u32)0);
        (s32)main_voice_open((u32)((u32)0x0602FD00u + (u32)((s32)((u32)r16s((u32)((u32)0x06036710u)) * (u32)16))));
        (s32)main_load_overlay((u32)0x06027628u, (u32)(-1));
        (step_ = 0);
        (s32)title_init_parts();
        title_draw_options();
        (s32)title_menu_frame();
        title_draw_difficulty((u32)r16u(0x06021FC0u));
        title_draw_music_number((u32)0);
        title_draw_sound_number((u32)0);
        title_draw_voice_number((u32)0);
        title_draw_stereo((u32)r32s(0x06036720u));
        (s32)title_new_part((u32)2, (u32)(fp + 76u), (u32)0, (u32)0);
        (wait_ = 4u);
        do
        {
            if ((!(wait_ = (u16)((s32)((u32)wait_ - (u32)1)))))
            {
                (pad_ = (u16)(~((s32)title_read_menu_pad())));
                (wait_ = 4u);
            }
            else
            {
                (pad_ = 0u);
            }
            (move_ = 0);
            if (((pad_ >> 12) & 1))
            {
                (move_ = (-1));
            }
            if (((pad_ >> 13) & 1))
            {
                (t1 = (u32)move_, (move_ = (s16)((s32)((u32)move_ + (u32)1))), (s16)t1);
            }
            (choice_ = (s16)((s32)title_step_number((u32)choice_, (u32)move_, (u32)8)));
            if (move_)
            {
                (s32)(effect_asked((u32)0, 0u), main_sound_play((u32)0));
            }
            (fire_ = 0);
            (move_ = 0);
            if (((pad_ >> 14) & 1))
            {
                (move_ = (-1));
            }
            if (((pad_ >> 15) & 1))
            {
                (t2 = (u32)move_, (move_ = (s16)((s32)((u32)move_ + (u32)1))), (s16)t2);
            }
            if ((pad_ & 1536))
            {
                (fire_ = 1);
            }
            if ((r8u((u32)((u32)(fp + 36u) + (u32)choice_)) && move_))
            {
                (s32)(effect_asked((u32)0, 0u), main_sound_play((u32)0));
            }
            if ((!step_))
            {
                switch (choice_)
                {
                    case 0:
                        w16u(0x06021FC0u, (u32)((s32)title_step_number((u32)((s16)r16u(0x06021FC0u)), (u32)move_, (u32)2)));
                        title_draw_difficulty((u32)r16u(0x06021FC0u));
                        break;
                        ;
                    case 1:
                        w32s(0x06036720u, (u32)(((s32)((u32)r32s(0x06036720u) + (u32)move_)) & 1));
                        title_draw_stereo((u32)r32s(0x06036720u));
                        break;
                        ;
                    case 2:
                        if (fire_)
                        {
                            (result_ = 2);
                        }
                        break;
                        ;
                    case 3:
                        title_draw_music_number((u32)w32s(0x060366FCu, (u32)((s16)((s32)title_step_number((u32)((s16)r32s(0x060366FCu)), (u32)move_, (u32)14)))));
                        if (fire_)
                        {
                            if (r32s(0x060366FCu))
                            {
                                (step_ = 1);
                                (s32)main_voice_stop();
                            }
                            else
                            {
                                (s32)main_music_fade_out((u32)16);
                            }
                        }
                        break;
                        ;
                    case 4:
                        title_draw_sound_number((u32)w32s(0x06036708u, (u32)((s16)((s32)title_step_number((u32)((s16)r32s(0x06036708u)), (u32)move_, (u32)31)))));
                        if (fire_)
                        {
                            (s32)(effect_asked((u32)r32s(0x06036708u), 0u), main_sound_play((u32)r32s(0x06036708u)));
                        }
                        break;
                        ;
                    case 5:
                        {
                            (last_ = (s16)((s32)((u32)r16s(0x06036704u) - (u32)1)));
                            w16s(0x060366F8u, (u32)((s32)title_step_number((u32)r16s(0x060366F8u), (u32)move_, (u32)last_)));
                        }
                        title_draw_voice_number((u32)r16s(0x060366F8u));
                        if ((r16s(0x0603670Cu) != ((s16)(r16s(0x060366F8u) / 76))))
                        {
                            w16s(0x0603670Cu, (u32)(r16s(0x060366F8u) / 76));
                            (s32)main_voice_close();
                            (s32)main_voice_open((u32)((u32)0x0602FD00u + (u32)((s32)((u32)r16s((u32)((u32)0x06036710u + (u32)r16s(0x0603670Cu) * 2u)) * (u32)16))));
                        }
                        w16s(0x060366F4u, (u32)(r16s(0x060366F8u) % 76));
                        if ((fire_ && (((s32)main_voice_frames_played()) > 30)))
                        {
                            (s32)main_voice_play((u32)r16s(0x060366F4u), (u32)0);
                        }
                        break;
                        ;
                    case 6:
                        if (fire_)
                        {
                            (result_ = 1);
                        }
                        break;
                        ;
                    case 7:
                        if (fire_)
                        {
                            (result_ = 3);
                        }
                        break;
                        ;
                    case 8:
                        if (fire_)
                        {
                            (result_ = (-1));
                        }
                        break;
                        ;
                    case 9:
                        if (fire_)
                        {
                            (result_ = (-2));
                        }
                        break;
                        ;
                }
            }
            else
            {
                switch (step_)
                {
                    case 1:
                        (s32)main_sound_change_map_start((u32)r8u((u32)((u32)((u32)((u32)(fp + 44u) + (u32)r32s(0x060366FCu) * 2u)))), (u32)16);
                        (t3 = (u32)step_, (step_ = (s16)((s32)((u32)step_ + (u32)1))), (s16)t3);
                        break;
                        ;
                    case 2:
                        if ((r16s((u32)((u32)0x060235DEu)) >= 0))
                        {
                            (s32)main_read_section_again((u32)r8u((u32)((u32)((u32)((u32)(fp + 44u) + (u32)r32s(0x060366FCu) * 2u)))));
                            (step_ = 0);
                            (s32)main_sound_change_map_end();
                            (s16)main_music_play((u32)r8u((u32)((u32)((u32)((u32)(fp + 44u) + (u32)r32s(0x060366FCu) * 2u)) + 1u)));
                        }
                        break;
                        ;
                }
            }
            w16s(0x06014F80u, (u32)((s32)((u32)choice_ + (u32)3)));
            if ((choice_ > 6))
            {
                w16s(0x06014F80u, (u32)((s32)((u32)choice_ + (u32)4)));
            }
            if (((pad_ >> 8) & 1))
            {
                (result_ = (-1));
                (s32)(effect_asked((u32)22, 0u), main_sound_play((u32)22));
            }
            (s32)title_menu_frame();
            (s32)main_voice_task();
        }
        while (((!result_) || step_));
        title_write_options();
        (s32)main_save_game();
        (s32)main_voice_close();
        (s32)main_music_fade_out((u32)12);
        switch (result_)
        {
            case 1:
                (s32)main_sound_change_map_start((u32)r8u((u32)((u32)((u32)((u32)(fp + 44u) + 4u)))), (u32)16);
                while ((r16s((u32)((u32)0x060235DEu)) < 0))
                {
                    (s32)title_menu_frame();
                }
                (s32)main_read_section_again((u32)r8u((u32)((u32)((u32)((u32)(fp + 44u) + 4u)))));
                (s32)main_sound_change_map_end();
                (s32)main_close_stage();
                (s32)title_gallery();
                break;
                ;
            default:
                (s32)main_close_stage();
                switch (result_)
                {
                    case 2:
                        (s32)title_pad_menu();
                        break;
                        ;
                    case 3:
                        (s32)title_save_menu();
                        break;
                        ;
                }
                ;
        }
    }
    while ((result_ >= 0));
    w16s(0x06023550u, (u32)0);
    if ((result_ == (-2)))
    {
        w16s(0x06023550u, (u32)1);
    }
    (s32)main_start_color_offset_fade((u32)0, (u32)67, (u32)16, (u32)(fp + 24u), (u32)(fp + 0u));
    for ((i_ = 0); (i_ <= 15); (t4 = (u32)i_, (i_ = (s16)((s32)((u32)i_ + (u32)1))), (s16)t4))
    {
        (s32)title_menu_frame();
    }
    w16s(0x06038FF4u, (u32)(-1));
    guest_sp = fp + 88u;
    return 0;
}

/* 06027CBC */
u32 title_init_gallery(void)
{
    const u32 fp = guest_sp -= 16u;
    library(0x0601D10Eu, (0));
    slSynch();
    (s32)title_init_parts();
    library(0x0602B3A8u, (1), (u32)((u32)65536));
    library(0x0601D4E0u, (2), (u32)((u32)16), (u32)((u32)0));
    library(0x0601D530u, (3), (u32)((u32)635699200), (u32)((u32)0), (u32)((u32)0));
    library(0x0602B334u, (1), (u32)((u32)1));
    library(0x0602B280u, (4), (u32)((u32)635666432), (u32)((u32)635666432), (u32)((u32)635666432), (u32)((u32)635666432));
    library(0x0602B340u, (1), (u32)((u32)0));
    library(0x0601D0F0u, (2), (u32)((u32)635961342), (u32)((u32)32768));
    w32s(0x060FFD40u, (u32)w32s(0x060FFD44u, (u32)0));
    (s32)title_new_part((u32)12, (u32)(fp + 0u), (u32)0, (u32)0);
    (s32)title_new_part((u32)13, (u32)(fp + 0u), (u32)0, (u32)0);
    w16s(0x06014F7Cu, (u32)0);
    w16s((u32)((u32)0x06014F7Cu + 8u), (u32)0);
    (s32)main_music_play((u32)1);
    title_load_gallery_picture((u32)0);
    guest_sp = fp + 16u;
    return 0;
}

/* 06027DB0 */
u32 title_load_gallery_picture(u32 a0)
{
    s16 number_ = 0;
    (number_ = (s16)a0);
    (s32)library(0x0601CB68u, (1), (u32)((u32)131072));
    (s32)title_menu_frame();
    (s32)main_load_overlay((u32)0x06027DA8u, (u32)(-1));
    (s32)main_read_section_again((u32)((s32)((u32)r16s((u32)((u32)0x06036730u + (u32)number_ * 2u)) * (u32)3)));
    (s32)main_read_section_again((u32)((s32)((u32)((s32)((u32)r16s((u32)((u32)0x06036730u + (u32)number_ * 2u)) * (u32)3)) + (u32)1)));
    (s32)main_read_section_again((u32)((s32)((u32)((s32)((u32)r16s((u32)((u32)0x06036730u + (u32)number_ * 2u)) * (u32)3)) + (u32)2)));
    (s32)main_close_stage();
    (s32)main_start_color_fade((u32)1, (u32)3072, (u32)4608, (u32)256, (u32)0, (u32)0);
    (s32)main_color_fade_task();
    (s32)main_send_palettes();
    (s32)library(0x0601CB68u, (1), (u32)((u32)2));
    return 0;
}

/* 06027E6C */
u32 title_gallery_step(void)
{
    u32 t1, t2, t3, t4;
    (s32)title_read_menu_pad();
    if ((r16s((u32)((u32)0x06014F7Cu + 6u)) != r16s((u32)((u32)0x06014F7Cu))))
    {
        title_load_gallery_picture((u32)r16s((u32)((u32)0x06014F7Cu)));
        w16s((u32)((u32)0x06014F7Cu + 6u), (u32)r16s((u32)((u32)0x06014F7Cu)));
    }
    w16s((u32)((u32)0x06014F7Cu + 8u), (u32)0);
    if ((((~r16u(0x06038FF2u)) & 16392) && (r16s((u32)((u32)0x06014F7Cu)) > 0)))
    {
        (t1 = (u32)((u32)0x06014F7Cu), t2 = (u32)r16s(t1), w16s(t1, (u32)((s32)((u32)((s16)t2) - (u32)1))), (s16)t2);
        w16s((u32)((u32)0x06014F7Cu + 8u), (u32)(-1));
        (s32)(effect_asked((u32)0, 0u), main_sound_play((u32)0));
    }
    if ((((~r16u(0x06038FF2u)) & 32896) && (r16s((u32)((u32)0x06014F7Cu)) < ((s32)((u32)r16s((u32)((u32)0x06014F7Cu + 2u)) - (u32)1)))))
    {
        (t3 = (u32)((u32)0x06014F7Cu), t4 = (u32)r16s(t3), w16s(t3, (u32)((s32)((u32)((s16)t4) + (u32)1))), (s16)t4);
        w16s((u32)((u32)0x06014F7Cu + 8u), (u32)1);
        (s32)(effect_asked((u32)0, 0u), main_sound_play((u32)0));
    }
    if ((!(r16u(0x06038FF2u) & 256)))
    {
        (s32)(effect_asked((u32)22, 0u), main_sound_play((u32)22));
        return (u32)0;
    }
    return (u32)1;
    return 0;
}

/* 06027F3C */
u32 title_end_gallery(void)
{
    s32 i_ = 0;
    u32 t1;
    (s32)main_music_fade_out((u32)24);
    (i_ = 0);
    do
    {
        (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1);
        (s32)title_menu_frame();
    }
    while ((i_ <= 31));
    (s32)main_load_overlay((u32)0x06027F30u, (u32)(-1));
    (s32)main_read_section_again((u32)4);
    (s32)main_close_stage();
    return 0;
}

/* 06027F98 */
u32 title_gallery(void)
{
    const u32 fp = guest_sp -= 40u;
    s32 gallery_picture_ = 0, i_ = 0;
    u32 t1, t2;
    zero(fp + 0u, 12u);
    w32s((fp + 0u), (u32)(-256));
    w32s((fp + 4u), (u32)(-256));
    w32s((fp + 8u), (u32)(-256));
    zero(fp + 12u, 12u);
    w32s((fp + 12u), (u32)0);
    w32s((fp + 16u), (u32)0);
    w32s((fp + 20u), (u32)0);
    zero(fp + 24u, 12u);
    w32s((fp + 24u), (u32)(-80));
    w32s((fp + 28u), (u32)(-80));
    w32s((fp + 32u), (u32)(-80));
    (gallery_picture_ = 0);
    for ((i_ = 0); (i_ <= 21); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        if (r16s((u32)((u32)0x060235A0u + (u32)i_ * 2u)))
        {
            w16s((u32)((u32)0x06036730u + (u32)gallery_picture_ * 2u), (u32)i_);
            (t2 = (u32)gallery_picture_, (gallery_picture_ = (s32)((u32)gallery_picture_ + (u32)1)), (s32)t2);
        }
    }
    if (gallery_picture_)
    {
        w16s(0x06014F7Eu, (u32)gallery_picture_);
        title_init_gallery();
        (s32)main_start_color_offset_fade((u32)0, (u32)66, (u32)16, (u32)(fp + 0u), (u32)(fp + 12u));
        slSynch();
        library(0x0601D104u, (0));
        slSynch();
        do
        {
            (s32)title_menu_frame();
        }
        while ((s32)title_gallery_step());
        (s32)main_start_color_offset_fade((u32)0, (u32)66, (u32)16, (u32)(fp + 12u), (u32)(fp + 0u));
        title_end_gallery();
    }
    guest_sp = fp + 40u;
    return 0;
}

/* 060280EC */
u32 title_init_pad_menu(void)
{
    const u32 fp = guest_sp -= 64u;
    u32 to_ = 0, forward_ = 0, back_ = 0, left_ = 0, right_ = 0, turn_left_ = 0, turn_right_ = 0, radar_ = 0;
    u32 jump_ = 0, attack_ = 0, transform_ = 0, down_ = 0, up_ = 0, speed_ = 0;
    s16 i_ = 0, first_ = 0, length_ = 0;
    u32 t1, t2, t3;
    (forward_ = 0x07D00008u);
    (back_ = 0x07D00010u);
    (left_ = 0x07D00018u);
    (right_ = 0x07D00020u);
    (turn_left_ = 0x07D00028u);
    (turn_right_ = 0x07D00030u);
    (radar_ = 0x07D00038u);
    (jump_ = 0x07D00048u);
    (attack_ = 0x07D00054u);
    (transform_ = 0x07D0005Cu);
    (down_ = 0x07D00064u);
    (up_ = 0x07D0006Cu);
    (speed_ = 0x07D00074u);
    zero(fp + 0u, 52u);
    w32u((fp + 0u), (u32)forward_);
    w32u((fp + 4u), (u32)back_);
    w32u((fp + 8u), (u32)left_);
    w32u((fp + 12u), (u32)right_);
    w32u((fp + 16u), (u32)turn_left_);
    w32u((fp + 20u), (u32)turn_right_);
    w32u((fp + 24u), (u32)radar_);
    w32u((fp + 28u), (u32)jump_);
    w32u((fp + 32u), (u32)attack_);
    w32u((fp + 36u), (u32)transform_);
    w32u((fp + 40u), (u32)down_);
    w32u((fp + 44u), (u32)up_);
    w32u((fp + 48u), (u32)speed_);
    library(0x0601D10Eu, (0));
    slSynch();
    (s32)title_clear_screens();
    library(0x0601D038u, (1), (u32)((u32)0));
    (s32)slDynamicFrame((u32)1);
    library(0x0601D4D4u, (2), (u32)((u32)16), (u32)((u32)0));
    library(0x0601D54Cu, (3), (u32)((u32)635600896), (u32)((u32)0), (u32)((u32)49152));
    library(0x0601D5E8u, (4), (u32)((u32)635617280), (u32)((u32)635617280), (u32)((u32)635617280), (u32)((u32)635617280));
    library(0x0601D5DCu, (1), (u32)((u32)0));
    library(0x0601D4E0u, (2), (u32)((u32)0), (u32)((u32)0));
    library(0x0601D530u, (3), (u32)((u32)635568128), (u32)((u32)0), (u32)((u32)49152));
    library(0x0602B280u, (4), (u32)((u32)635666432), (u32)((u32)635666432), (u32)((u32)635666432), (u32)((u32)635666432));
    library(0x0602B334u, (1), (u32)((u32)0));
    library(0x0602B340u, (1), (u32)((u32)0));
    library(0x0602B348u, (2), (u32)((u32)1), (u32)((u32)1));
    library(0x0602B348u, (2), (u32)((u32)0), (u32)((u32)2));
    library(0x0602B348u, (2), (u32)((u32)(-7)), (u32)((u32)3));
    library(0x0602B354u, (1), (u32)((u32)2));
    library(0x0602B360u, (1), (u32)((u32)1));
    (to_ = 0x25E2BFE0u);
    for ((i_ = 0); (i_ <= 31); (t1 = (u32)i_, (i_ = (s16)((s32)((u32)i_ + (u32)1))), (s16)t1))
    {
        w8s((u32)to_, (u32)0);
        (t2 = (u32)to_, (to_ = ((u32)to_ + 1u)), (u32)t2);
    }
    (s32)title_fill_text((u32)635666432, (u32)64, (u32)64, (u32)1535);
    (i_ = 0);
    library(0x0601D0F0u, (2), (u32)((u32)635961342), (u32)((u32)32768));
    (s32)main_start_color_fade((u32)1, (u32)0, (u32)4096, (u32)2048, (u32)0, (u32)0);
    (first_ = 0);
    (s32)main_color_fade_task();
    (s32)main_send_palettes();
    w32s(0x060FFD30u, (u32)w32s(0x060FFD34u, (u32)w32s(0x060FFD40u, (u32)w32s(0x060FFD44u, (u32)0))));
    w16s(0x060FFD50u, (u32)w16s(0x060FFD52u, (u32)w16s(0x060FFD54u, (u32)w16s(0x060FFD56u, (u32)0))));
    (s32)title_new_part((u32)8, (u32)(fp + 52u), (u32)0, (u32)0);
    (to_ = 0x25E30000u);
    do
    {
        w16s((u32)((u32)0x06036760u + (u32)i_ * 2u), (u32)first_);
        (length_ = (s16)((s32)title_draw_kanji_text((u32)r32u((u32)((u32)(fp + 0u) + (u32)i_ * 4u)), (u32)to_)));
        w16s((u32)((u32)0x06036780u + (u32)i_ * 2u), (u32)length_);
        (first_ = (s16)((s32)((u32)first_ + (u32)length_)));
        (to_ = ((u32)to_ + (u32)((s32)((u32)length_ * (u32)128))));
        (t3 = (u32)i_, (i_ = (s16)((s32)((u32)i_ + (u32)1))), (s16)t3);
    }
    while ((i_ <= 12));
    w16s(0x06014F7Cu, (u32)r16s(0x060235E4u));
    title_draw_pad_menu();
    (s32)library(0x0601CB68u, (1), (u32)((u32)67));
    guest_sp = fp + 64u;
    return 0;
}

/* 06028398 */
u32 title_draw_text_cells(u32 a0, u32 a1, u32 a2)
{
    u16 character_ = 0;
    u32 to_ = 0;
    s16 count_ = 0;
    s32 i_ = 0;
    u32 t1;
    (character_ = (u16)a0);
    (to_ = (u32)a1);
    (count_ = (s16)a2);
    (character_ = (u16)((s32)((u32)((s32)((u32)character_ * (u32)4)) + (u32)2048)));
    for ((i_ = 0); (i_ < count_); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        w16s((u32)to_, (u32)character_);
        w16s((u32)((u32)to_ + 2u), (u32)((s32)((u32)character_ + (u32)1)));
        w16s((u32)((u32)to_ + 128u), (u32)((s32)((u32)character_ + (u32)2)));
        w16s((u32)((u32)to_ + 130u), (u32)((s32)((u32)character_ + (u32)3)));
        (character_ = (u16)((s32)((u32)character_ + (u32)4)));
        (to_ = ((u32)to_ + 4u));
    }
    return 0;
}

/* 060284B4 */
u32 title_draw_pad_menu(void)
{
    if (english)
        return english_draw_pad_menu();
    const u32 fp = guest_sp -= 200u;
    s16 i_ = 0, text_ = 0;
    u32 t1;
    zero(fp + 0u, 80u);
    w16s((fp + 0u), (u32)4);
    w16s((fp + 2u), (u32)2);
    w16s((fp + 4u), (u32)4);
    w16s((fp + 6u), (u32)5);
    w16s((fp + 8u), (u32)4);
    w16s((fp + 10u), (u32)8);
    w16s((fp + 12u), (u32)4);
    w16s((fp + 14u), (u32)11);
    w16s((fp + 16u), (u32)13);
    w16s((fp + 18u), (u32)1);
    w16s((fp + 20u), (u32)21);
    w16s((fp + 22u), (u32)1);
    w16s((fp + 24u), (u32)28);
    w16s((fp + 26u), (u32)2);
    w16s((fp + 28u), (u32)30);
    w16s((fp + 30u), (u32)5);
    w16s((fp + 32u), (u32)30);
    w16s((fp + 34u), (u32)8);
    w16s((fp + 36u), (u32)30);
    w16s((fp + 38u), (u32)11);
    w16s((fp + 40u), (u32)4);
    w16s((fp + 42u), (u32)16);
    w16s((fp + 44u), (u32)4);
    w16s((fp + 46u), (u32)19);
    w16s((fp + 48u), (u32)4);
    w16s((fp + 50u), (u32)22);
    w16s((fp + 52u), (u32)4);
    w16s((fp + 54u), (u32)25);
    w16s((fp + 56u), (u32)13);
    w16s((fp + 58u), (u32)15);
    w16s((fp + 60u), (u32)21);
    w16s((fp + 62u), (u32)15);
    w16s((fp + 64u), (u32)28);
    w16s((fp + 66u), (u32)16);
    w16s((fp + 68u), (u32)30);
    w16s((fp + 70u), (u32)19);
    w16s((fp + 72u), (u32)30);
    w16s((fp + 74u), (u32)22);
    w16s((fp + 76u), (u32)30);
    w16s((fp + 78u), (u32)25);
    zero(fp + 80u, 120u);
    w16s((fp + 80u), (u32)0);
    w16s((fp + 82u), (u32)1);
    w16s((fp + 84u), (u32)2);
    w16s((fp + 86u), (u32)3);
    w16s((fp + 88u), (u32)4);
    w16s((fp + 90u), (u32)5);
    w16s((fp + 92u), (u32)6);
    w16s((fp + 94u), (u32)7);
    w16s((fp + 96u), (u32)8);
    w16s((fp + 98u), (u32)9);
    w16s((fp + 100u), (u32)10);
    w16s((fp + 102u), (u32)11);
    w16s((fp + 104u), (u32)2);
    w16s((fp + 106u), (u32)3);
    w16s((fp + 108u), (u32)4);
    w16s((fp + 110u), (u32)5);
    w16s((fp + 112u), (u32)6);
    w16s((fp + 114u), (u32)12);
    w16s((fp + 116u), (u32)8);
    w16s((fp + 118u), (u32)9);
    w16s((fp + 120u), (u32)0);
    w16s((fp + 122u), (u32)1);
    w16s((fp + 124u), (u32)2);
    w16s((fp + 126u), (u32)3);
    w16s((fp + 128u), (u32)4);
    w16s((fp + 130u), (u32)5);
    w16s((fp + 132u), (u32)6);
    w16s((fp + 134u), (u32)7);
    w16s((fp + 136u), (u32)8);
    w16s((fp + 138u), (u32)9);
    w16s((fp + 140u), (u32)10);
    w16s((fp + 142u), (u32)11);
    w16s((fp + 144u), (u32)4);
    w16s((fp + 146u), (u32)5);
    w16s((fp + 148u), (u32)2);
    w16s((fp + 150u), (u32)3);
    w16s((fp + 152u), (u32)6);
    w16s((fp + 154u), (u32)12);
    w16s((fp + 156u), (u32)8);
    w16s((fp + 158u), (u32)9);
    w16s((fp + 160u), (u32)0);
    w16s((fp + 162u), (u32)1);
    w16s((fp + 164u), (u32)4);
    w16s((fp + 166u), (u32)5);
    w16s((fp + 168u), (u32)2);
    w16s((fp + 170u), (u32)3);
    w16s((fp + 172u), (u32)6);
    w16s((fp + 174u), (u32)7);
    w16s((fp + 176u), (u32)8);
    w16s((fp + 178u), (u32)9);
    w16s((fp + 180u), (u32)10);
    w16s((fp + 182u), (u32)11);
    w16s((fp + 184u), (u32)4);
    w16s((fp + 186u), (u32)5);
    w16s((fp + 188u), (u32)2);
    w16s((fp + 190u), (u32)3);
    w16s((fp + 192u), (u32)6);
    w16s((fp + 194u), (u32)12);
    w16s((fp + 196u), (u32)8);
    w16s((fp + 198u), (u32)9);
    for ((i_ = 0); (i_ <= 19); (t1 = (u32)i_, (i_ = (s16)((s32)((u32)i_ + (u32)1))), (s16)t1))
    {
        (text_ = r16s((u32)((u32)((u32)((u32)(fp + 80u) + (u32)r16s(0x06014F7Cu) * 40u)) + (u32)i_ * 2u)));
        title_draw_text_cells((u32)((u16)r16s((u32)((u32)0x06036760u + (u32)text_ * 2u))), (u32)((u32)(0x25E38000u + (u32)r16s((u32)((u32)((u32)((u32)(fp + 0u) + (u32)i_ * 4u)))) * 2u) + (u32)((s32)((u32)r16s((u32)((u32)((u32)((u32)(fp + 0u) + (u32)i_ * 4u)) + 2u)) * (u32)64)) * 2u), (u32)r16s((u32)((u32)0x06036780u + (u32)text_ * 2u)));
    }
    guest_sp = fp + 200u;
    return 0;
}

/* 06028564 */
u32 title_pad_menu_step(void)
{
    if (english)
        return english_pad_menu_step();
    u16 pad_ = 0;
    u32 t1, t2, t3, t4;
    if ((r16s(0x06038FF0u) & 3))
    {
        return (u32)0;
    }
    (pad_ = (u16)((s32)title_read_menu_pad()));
    if ((!((pad_ >> 14) & 1)))
    {
        if (((t1 = 0x06014F7Cu, w16s(t1, (u32)((s32)((u32)r16s(t1) - (u32)1)))) < 0))
        {
            w16s(0x06014F7Cu, (u32)2);
        }
        title_draw_pad_menu();
        (s32)(effect_asked((u32)0, 0u), main_sound_play((u32)0));
    }
    if ((!(pad_ >> 15)))
    {
        if (((t3 = 0x06014F7Cu, w16s(t3, (u32)((s32)((u32)r16s(t3) + (u32)1)))) > 2))
        {
            w16s(0x06014F7Cu, (u32)0);
        }
        title_draw_pad_menu();
        (s32)(effect_asked((u32)0, 0u), main_sound_play((u32)0));
    }
    if (((r16s(0x06038FF2u) & 3584) != 3584))
    {
        w16u((u32)((u32)0x060235E4u), (u32)r16s(0x06014F7Cu));
        (s32)(effect_asked((u32)1, 0u), main_sound_play((u32)1));
        return (u32)1;
    }
    if ((!(r16s(0x06038FF2u) & 256)))
    {
        (s32)(effect_asked((u32)22, 0u), main_sound_play((u32)22));
        return (u32)1;
    }
    return (u32)0;
    return 0;
}

/* 06028634 */
u32 title_end_pad_menu(void)
{
    s32 value_ = 0;
    u32 t1;
    (s32)main_cd_music_fade_out((u32)32);
    (value_ = 0);
    do
    {
        (t1 = (u32)value_, (value_ = (s32)((u32)value_ + (u32)1)), (s32)t1);
        main_cd_music_task();
        (s32)title_menu_frame();
    }
    while ((value_ <= 31));
    (s32)main_cd_music_stop();
    library(0x0601D038u, (1), (u32)((u32)0));
    slSynch();
    return 0;
}

/* 06028698 */
u32 title_pad_menu(void)
{
    const u32 fp = guest_sp -= 40u;
    zero(fp + 0u, 12u);
    w32s((fp + 0u), (u32)(-256));
    w32s((fp + 4u), (u32)(-256));
    w32s((fp + 8u), (u32)(-256));
    zero(fp + 12u, 12u);
    w32s((fp + 12u), (u32)0);
    w32s((fp + 16u), (u32)0);
    w32s((fp + 20u), (u32)0);
    zero(fp + 24u, 12u);
    w32s((fp + 24u), (u32)(-80));
    w32s((fp + 28u), (u32)(-80));
    w32s((fp + 32u), (u32)(-80));
    title_init_pad_menu();
    (s32)main_start_color_offset_fade((u32)0, (u32)67, (u32)16, (u32)(fp + 0u), (u32)(fp + 12u));
    slSynch();
    library(0x0601D104u, (0));
    slSynch();
    do
    {
        (s32)title_menu_frame();
    }
    while ((!((s32)title_pad_menu_step())));
    (s32)main_start_color_offset_fade((u32)0, (u32)67, (u32)16, (u32)(fp + 12u), (u32)(fp + 0u));
    title_end_pad_menu();
    guest_sp = fp + 40u;
    return 0;
}

/* 0602873C */
u32 title_init_save_menu(void)
{
    const u32 fp = guest_sp -= 16u;
    u32 to_ = 0;
    s16 i_ = 0;
    u32 t1, t2;
    library(0x0601D10Eu, (0));
    slSynch();
    (s32)title_clear_screens();
    library(0x0601D038u, (1), (u32)((u32)0));
    (s32)slDynamicFrame((u32)1);
    library(0x0601D4D4u, (2), (u32)((u32)0), (u32)((u32)0));
    library(0x0601D54Cu, (3), (u32)((u32)635666432), (u32)((u32)2048), (u32)((u32)32768));
    library(0x0601D5E8u, (4), (u32)((u32)635650048), (u32)((u32)635650048), (u32)((u32)635650048), (u32)((u32)635650048));
    library(0x0601D5DCu, (1), (u32)((u32)0));
    library(0x0601D4E0u, (2), (u32)((u32)0), (u32)((u32)0));
    library(0x0601D530u, (3), (u32)((u32)635568128), (u32)((u32)2048), (u32)((u32)32768));
    library(0x0602B280u, (4), (u32)((u32)635633664), (u32)((u32)635633664), (u32)((u32)635633664), (u32)((u32)635633664));
    library(0x0602B334u, (1), (u32)((u32)0));
    library(0x0602B340u, (1), (u32)((u32)0));
    library(0x0602B348u, (2), (u32)((u32)1), (u32)((u32)4));
    library(0x0602B348u, (2), (u32)((u32)0), (u32)((u32)2));
    library(0x0602B348u, (2), (u32)((u32)(-7)), (u32)((u32)3));
    library(0x0602B354u, (1), (u32)((u32)2));
    library(0x0602B360u, (1), (u32)((u32)1));
    (s32)title_fill_text((u32)635650048, (u32)64, (u32)64, (u32)0);
    (s32)title_fill_text((u32)635633664, (u32)64, (u32)64, (u32)0);
    library(0x0601D0F0u, (2), (u32)((u32)635961342), (u32)((u32)32768));
    (s32)main_color_fade_task();
    (s32)main_send_palettes();
    w32s(0x060FFD30u, (u32)w32s(0x060FFD34u, (u32)w32s(0x060FFD40u, (u32)w32s(0x060FFD44u, (u32)0))));
    w16s(0x060FFD50u, (u32)w16s(0x060FFD52u, (u32)w16s(0x060FFD54u, (u32)w16s(0x060FFD56u, (u32)0))));
    (s32)library(0x0601CB68u, (1), (u32)((u32)67));
    w16s(0x06014F7Cu, (u32)w16s((u32)((u32)0x06014F7Cu + 2u), (u32)r16s(0x060234FEu)));
    w16s(0x06039070u, (u32)0);
    (to_ = 0x25E38000u);
    for ((i_ = 0); (i_ <= 127); (t1 = (u32)i_, (i_ = (s16)((s32)((u32)i_ + (u32)1))), (s16)t1))
    {
        w8s((u32)to_, (u32)0);
        (t2 = (u32)to_, (to_ = ((u32)to_ + 1u)), (u32)t2);
    }
    (s32)title_draw_kanji_text((u32)0x0602FE10u, (u32)635588608);
    (s32)title_draw_kanji_text((u32)0x0602FE24u, (u32)635590656);
    (s32)title_draw_kanji_text((u32)0x0602FE5Cu, (u32)635594752);
    (s32)title_draw_kanji_text((u32)0x0602B054u, (u32)635666560);
    title_read_all_saves();
    title_draw_save_menu();
    guest_sp = fp + 16u;
    return 0;
}

/* 06028964 */
u32 title_read_all_saves(void)
{
    const u32 fp = guest_sp -= 144u;
    s32 i_ = 0, j_ = 0;
    u32 level_ = 0, save_ = 0;
    u32 t1, t2, t3;
    (save_ = 0x060B8000u);
    for ((i_ = 0); (i_ <= 3); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        w32s((u32)((u32)0x06039060u + (u32)i_ * 4u), (u32)0);
        for ((j_ = 0); (j_ <= 6); (t2 = (u32)j_, (j_ = (s32)((u32)j_ + (u32)1)), (s32)t2))
        {
            w8s((u32)((u32)((u32)((u32)0x06039040u + (u32)i_ * 8u)) + (u32)j_), (u32)(-1));
        }
        if ((!r16s((u32)((u32)0x06024750u + (u32)i_ * 8u))))
        {
            (s32)call_at((u32)((u32)r32s((u32)((u32)(((u32)r32u(0x06000354u)) + ((u32)4))))), (u32)r16s(((u32)((u32)0x06024750u + (u32)i_ * 8u) + 2u)), (u32)r16u(((u32)((u32)0x06024750u + (u32)i_ * 8u) + 4u)), 0u, 0u, 0u, 0u, 0u, 0u);
            if ((((((s32)call_at((u32)((u32)r32s((u32)((u32)(((u32)r32u(0x06000354u)) + ((u32)28))))), (u32)r16s(((u32)((u32)0x06024750u + (u32)i_ * 8u) + 2u)), (u32)((u32)((u32)0x06021AA0u + (u32)i_ * 12u)), (u32)4, (u32)(fp + 0u), 0u, 0u, 0u, 0u)) > 0) && (((u32)r32u(((u32)((u32)(fp + 0u)) + 28u))) == ((u32)176))) && (!((s32)call_at((u32)((u32)r32s((u32)((u32)(((u32)r32u(0x06000354u)) + ((u32)20))))), (u32)r16s(((u32)((u32)0x06024750u + (u32)i_ * 8u) + 2u)), (u32)((u32)((u32)0x06021AA0u + (u32)i_ * 12u)), (u32)save_, 0u, 0u, 0u, 0u, 0u)))))
            {
                w32s((u32)((u32)0x06039060u + (u32)i_ * 4u), (u32)r32s((u32)((u32)((u32)save_))));
                for ((j_ = 0); (j_ <= 6); (t3 = (u32)j_, (j_ = (s32)((u32)j_ + (u32)1)), (s32)t3))
                {
                    if (r8u((u32)((u32)((u32)save_ + 120u) + (u32)j_)))
                    {
                        (level_ = (u32)(((u16)r16s((u32)((u32)((u32)save_ + 128u) + (u32)j_ * 2u))) >> 13));
                        if ((((u32)level_) > ((u32)1)))
                        {
                            (level_ = 2u);
                        }
                        w8s((u32)((u32)((u32)((u32)0x06039040u + (u32)i_ * 8u)) + (u32)j_), (u32)level_);
                    }
                    else
                    {
                        w8s((u32)((u32)((u32)((u32)0x06039040u + (u32)i_ * 8u)) + (u32)j_), (u32)(-1));
                    }
                }
            }
        }
    }
    guest_sp = fp + 144u;
    return 0;
}

/* 06028A98 */
u32 title_put_picture(u32 a0, u32 a1, u32 a2, u32 a3)
{
    s32 which_ = 0, j_ = 0, amount_ = 0, value_ = 0, i_ = 0, value2_ = 0;
    u16 mode_ = 0;
    u32 p_ = 0;
    u32 t1, t2, t3;
    (which_ = (s32)a0);
    (j_ = (s32)a1);
    (amount_ = (s32)a2);
    (mode_ = (u16)a3);
    do
    {
        (p_ = (u32)which_);
        (value_ = (s32)mode_);
        (i_ = amount_);
        do
        {
            (value2_ = value_);
            (value_ = (s32)((u16)((s32)((u32)value_ + (u32)1))));
            w16s((u32)p_, (u32)value2_);
            (t1 = (u32)p_, (p_ = ((u32)p_ + 2u)), (u32)t1);
            (t2 = (u32)i_, (i_ = (s32)((u32)i_ - (u32)1)), (s32)t2);
        }
        while ((i_ > 0));
        (which_ = (s32)((u32)which_ + (u32)128));
        (mode_ = (u16)((s32)((u32)mode_ + (u32)16)));
        (t3 = (u32)j_, (j_ = (s32)((u32)j_ - (u32)1)), (s32)t3);
    }
    while ((j_ > 0));
    return 0;
}

/* 06028AD0 */
u32 title_put_kanji_row(u32 a0, u32 a1, u32 a2)
{
    u32 where_ = 0;
    u16 character_ = 0;
    s16 count_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7, t8;
    (where_ = (u32)a0);
    (character_ = (u16)a1);
    (count_ = (s16)a2);
    while (((count_ = (s16)((s32)((u32)count_ - (u32)1))) >= 0))
    {
        (t2 = (u32)(t1 = (u32)character_, (character_ = (u16)((s32)((u32)character_ + (u32)1))), (u16)t1), w16s((u32)where_, t2));
        (t4 = (u32)(t3 = (u32)character_, (character_ = (u16)((s32)((u32)character_ + (u32)1))), (u16)t3), w16s((u32)((u32)where_ + 2u), t4));
        (t6 = (u32)(t5 = (u32)character_, (character_ = (u16)((s32)((u32)character_ + (u32)1))), (u16)t5), w16s((u32)((u32)where_ + 128u), t6));
        (t8 = (u32)(t7 = (u32)character_, (character_ = (u16)((s32)((u32)character_ + (u32)1))), (u16)t7), w16s((u32)((u32)where_ + 130u), t8));
        (where_ = ((u32)where_ + 4u));
    }
    return 0;
}

/* 06028B30 */
u32 title_draw_save_score(u32 a0)
{
    const u32 fp = guest_sp -= 24u;
    s32 number_ = 0, to_ = 0, score_ = 0, digit_ = 0, started_ = 0, i_ = 0, zero_ = 0;
    u32 t1;
    (number_ = (s32)a0);
    zero(fp + 0u, 24u);
    w32s((fp + 0u), (u32)1000000);
    w32s((fp + 4u), (u32)100000);
    w32s((fp + 8u), (u32)10000);
    w32s((fp + 12u), (u32)1000);
    w32s((fp + 16u), (u32)100);
    w32s((fp + 20u), (u32)10);
    (to_ = (s32)title_text_at((u32)635633664, (u32)3, (u32)((u8)((s32)((u32)((s32)((u32)number_ * (u32)6)) + (u32)7)))));
    title_put_picture((u32)to_, (u32)2, (u32)5, (u32)409);
    (score_ = r32s((u32)((u32)0x06039060u + (u32)number_ * 4u)));
    (to_ = (s32)((u32)to_ + (u32)10));
    (zero_ = 4544);
    (started_ = 0);
    for ((i_ = 0); (i_ <= 5); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        (digit_ = (s32)divu((u32)((u32)score_), (u32)r32s((u32)((u32)(fp + 0u) + (u32)i_ * 4u))));
        if ((digit_ && (!started_)))
        {
            (started_ = 1);
        }
        if (started_)
        {
            title_put_picture((u32)to_, (u32)2, (u32)1, (u32)((u16)((s32)((u32)zero_ + (u32)digit_))));
        }
        (score_ = (s32)((u32)score_ - (u32)((s32)((u32)digit_ * (u32)r32s((u32)((u32)(fp + 0u) + (u32)i_ * 4u))))));
        (to_ = (s32)((u32)to_ + (u32)2));
    }
    title_put_picture((u32)to_, (u32)2, (u32)1, (u32)((u16)((s32)((u32)score_ + (u32)zero_))));
    (to_ = (s32)((u32)to_ + (u32)2));
    title_put_picture((u32)to_, (u32)2, (u32)1, (u32)zero_);
    guest_sp = fp + 24u;
    return 0;
}

/* 06028C2C */
u32 title_draw_save_navigators(u32 a0)
{
    const u32 fp = guest_sp -= 16u;
    s32 number_ = 0, text_ = 0, i_ = 0;
    u32 text2_ = 0, save_level_ = 0;
    u32 t1, t2, t3, t4;
    (number_ = (s32)a0);
    w16s((u32)((u32)(fp + 0u)), (u32)16720);
    w16s((u32)((u32)(fp + 0u) + 2u), (u32)16723);
    w16s((u32)((u32)(fp + 0u) + 4u), (u32)16726);
    w16s((u32)((u32)(fp + 0u) + 6u), (u32)16729);
    w16s((u32)((u32)(fp + 0u) + 8u), (u32)16732);
    w16s((u32)((u32)(fp + 0u) + 10u), (u32)16768);
    w16s((u32)((u32)(fp + 0u) + 12u), (u32)16771);
    w16s((u32)((u32)(fp + 0u) + 14u), (u32)16774);
    (text2_ = (u32)((s32)title_text_at((u32)635633664, (u32)17, (u32)((u8)((s32)((u32)((s32)((u32)number_ * (u32)6)) + (u32)5))))));
    (text_ = (s32)title_text_at((u32)635633664, (u32)17, (u32)((u8)((s32)((u32)((s32)((u32)number_ * (u32)6)) + (u32)6)))));
    for ((i_ = 0); (i_ <= 6); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        (save_level_ = (u32)((u32)((u32)0x06039040u) + (u32)number_ * 8u));
        if ((r8s((u32)((u32)((u32)save_level_) + (u32)i_)) >= 0))
        {
            w16s((u32)text2_, (u32)393);
            (t2 = (u32)text2_, (text2_ = ((u32)text2_ + 2u)), (u32)t2);
            w16s((u32)text2_, (u32)394);
            (t3 = (u32)text2_, (text2_ = ((u32)text2_ + 2u)), (u32)t3);
            w16s((u32)text2_, (u32)((s32)((u32)r8s((u32)((u32)((u32)save_level_) + (u32)i_)) + (u32)4491)));
            (t4 = (u32)text2_, (text2_ = ((u32)text2_ + 2u)), (u32)t4);
            title_put_picture((u32)text_, (u32)3, (u32)3, (u32)((u16)r16s((u32)((u32)(fp + 0u) + (u32)i_ * 2u))));
            (text_ = (s32)((u32)text_ + (u32)6));
        }
    }
    guest_sp = fp + 16u;
    return 0;
}

/* 06028D28 */
u32 title_draw_save_frame(u32 a0, u32 a1)
{
    s32 number_ = 0, chosen_ = 0, color_ = 0;
    s16 x_ = 0, y_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
    (number_ = (s32)a0);
    (chosen_ = (s32)a1);
    if ((((u16)number_) <= 3))
    {
        if (chosen_)
        {
            (color_ = 20480);
        }
        else
        {
            (color_ = 24576);
        }
        (x_ = 1);
        (y_ = (s16)((s32)((u32)((s32)((u32)number_ * (u32)6)) + (u32)4)));
        (t1 = (u32)((s32)title_text_at((u32)635633664, (u32)((u8)x_), (u32)((u8)y_))), t2 = (u32)((u16)((s32)((u32)(color_ | 480) + (u32)((s32)((u32)number_ * (u32)4))))), title_put_picture((u32)((s32)t1), (u32)2, (u32)4, (u32)((u16)t2)));
        (s32)(t3 = (u32)((s32)title_text_at((u32)635633664, (u32)((u8)((s32)((u32)x_ + (u32)4))), (u32)((u8)y_))), t4 = (u32)(color_ | 436), title_fill_text((u32)((s32)t3), (u32)1, (u32)33, (u32)((s32)t4)));
        (s32)(t5 = (u32)((s32)title_text_at((u32)635633664, (u32)((u8)((s32)((u32)x_ + (u32)1))), (u32)((u8)((s32)((u32)y_ + (u32)5))))), t6 = (u32)(color_ | 436), title_fill_text((u32)((s32)t5), (u32)1, (u32)36, (u32)((s32)t6)));
        (s32)(t7 = (u32)((s32)title_text_at((u32)635633664, (u32)((u8)x_), (u32)((u8)((s32)((u32)y_ + (u32)2))))), t8 = (u32)(color_ | 437), title_fill_text((u32)((s32)t7), (u32)3, (u32)1, (u32)((s32)t8)));
        (s32)(t9 = (u32)((s32)title_text_at((u32)635633664, (u32)((u8)((s32)((u32)x_ + (u32)37))), (u32)((u8)((s32)((u32)y_ + (u32)1))))), t10 = (u32)(color_ | 437), title_fill_text((u32)((s32)t9), (u32)4, (u32)1, (u32)((s32)t10)));
        w16s((u32)((u32)((s32)title_text_at((u32)635633664, (u32)((u8)x_), (u32)((u8)((s32)((u32)y_ + (u32)5)))))), (u32)(color_ | 434));
        w16s((u32)((u32)((s32)title_text_at((u32)635633664, (u32)((u8)((s32)((u32)x_ + (u32)37))), (u32)((u8)y_)))), (u32)(color_ | 433));
        w16s((u32)((u32)((s32)title_text_at((u32)635633664, (u32)((u8)((s32)((u32)x_ + (u32)37))), (u32)((u8)((s32)((u32)y_ + (u32)5)))))), (u32)(color_ | 435));
    }
    return 0;
}

/* 06028E54 */
u32 title_draw_save(u32 a0)
{
    s32 number_ = 0;
    u8 value_ = 0;
    u32 t1, t2;
    (number_ = (s32)a0);
    if ((((u16)number_) <= 3))
    {
        (value_ = (u8)((s32)((u32)((s32)((u32)number_ * (u32)6)) + (u32)5)));
        (s32)title_fill_text((u32)((s32)title_text_at((u32)635633664, (u32)6, (u32)value_)), (u32)2, (u32)32, (u32)0);
        (s32)title_fill_text((u32)((s32)title_text_at((u32)635633664, (u32)2, (u32)((u8)((s32)((u32)((s32)((u32)number_ * (u32)6)) + (u32)7))))), (u32)2, (u32)36, (u32)0);
        title_put_picture((u32)((s32)title_text_at((u32)635633664, (u32)6, (u32)value_)), (u32)2, (u32)9, (u32)512);
        (t1 = (u32)((s32)title_text_at((u32)635633664, (u32)15, (u32)value_)), t2 = (u32)((u16)((s32)((u32)number_ + (u32)521))), title_put_picture((u32)((s32)t1), (u32)2, (u32)1, (u32)((u16)t2)));
        title_draw_save_score((u32)number_);
        title_draw_save_navigators((u32)number_);
    }
    return 0;
}

/* 06028F18 */
u32 title_draw_empty_save(u32 a0, u32 a1)
{
    s32 number_ = 0, value_ = 0, text_ = 0, text2_ = 0;
    (number_ = (s32)a0);
    (value_ = (s32)a1);
    if ((((u16)number_) <= 3))
    {
        (s32)title_fill_text((u32)((s32)title_text_at((u32)635633664, (u32)6, (u32)((u8)((s32)((u32)((s32)((u32)number_ * (u32)6)) + (u32)5))))), (u32)2, (u32)32, (u32)0);
        (s32)title_fill_text((u32)((s32)title_text_at((u32)635633664, (u32)2, (u32)((u8)((s32)((u32)((s32)((u32)number_ * (u32)6)) + (u32)7))))), (u32)2, (u32)36, (u32)0);
        switch (value_)
        {
            case 0:
                title_put_kanji_row((u32)(text_ = (s32)title_text_at((u32)635633664, (u32)10, (u32)((u8)((s32)((u32)((s32)((u32)number_ * (u32)6)) + (u32)6))))), (u32)21120, (u32)9);
                break;
                ;
            case 1:
                title_put_kanji_row((u32)((s32)title_text_at((u32)635633664, (u32)8, (u32)((u8)((s32)((u32)((s32)((u32)number_ * (u32)6)) + (u32)5))))), (u32)21184, (u32)12);
                title_put_kanji_row((u32)((s32)title_text_at((u32)635633664, (u32)6, (u32)((u8)((s32)((u32)((s32)((u32)number_ * (u32)6)) + (u32)7))))), (u32)21232, (u32)15);
                break;
                ;
            case 2:
                title_put_kanji_row((u32)(text2_ = (s32)title_text_at((u32)635633664, (u32)8, (u32)((u8)((s32)((u32)((s32)((u32)number_ * (u32)6)) + (u32)6))))), (u32)21312, (u32)14);
                break;
                ;
        }
    }
    return 0;
}

/* 06029038 */
u32 title_show_save_message(u32 a0)
{
    const u32 fp = guest_sp -= 40u;
    s32 which_ = 0;
    (which_ = (s32)a0);
    zero(fp + 0u, 12u);
    w32s((fp + 0u), (u32)(-256));
    w32s((fp + 4u), (u32)(-256));
    w32s((fp + 8u), (u32)(-256));
    zero(fp + 12u, 12u);
    w32s((fp + 12u), (u32)0);
    w32s((fp + 16u), (u32)0);
    w32s((fp + 20u), (u32)0);
    zero(fp + 24u, 12u);
    w32s((fp + 24u), (u32)(-192));
    w32s((fp + 28u), (u32)(-192));
    w32s((fp + 32u), (u32)(-192));
    (s32)title_fill_text((u32)635650048, (u32)64, (u32)64, (u32)0);
    switch (which_)
    {
        case 0:
            (s32)title_draw_kanji_text((u32)0x0602B054u, (u32)635666560);
            title_put_kanji_row((u32)((s32)title_text_at((u32)635650048, (u32)4, (u32)38)), (u32)20480, (u32)16);
            title_put_kanji_row((u32)((s32)title_text_at((u32)635650048, (u32)4, (u32)41)), (u32)20544, (u32)16);
            title_put_kanji_row((u32)((s32)title_text_at((u32)635650048, (u32)4, (u32)44)), (u32)20608, (u32)16);
            title_put_kanji_row((u32)((s32)title_text_at((u32)635650048, (u32)4, (u32)47)), (u32)20672, (u32)16);
            title_put_kanji_row((u32)((s32)title_text_at((u32)635650048, (u32)4, (u32)50)), (u32)20736, (u32)16);
            title_put_kanji_row((u32)((s32)title_text_at((u32)635650048, (u32)4, (u32)53)), (u32)20800, (u32)16);
            title_put_kanji_row((u32)((s32)title_text_at((u32)635650048, (u32)4, (u32)56)), (u32)20864, (u32)9);
            break;
            ;
        case 1:
            (s32)title_draw_kanji_text((u32)0x0602FE7Cu, (u32)635666560);
            title_put_kanji_row((u32)((s32)title_text_at((u32)635650048, (u32)4, (u32)48)), (u32)20480, (u32)16);
            title_put_kanji_row((u32)((s32)title_text_at((u32)635650048, (u32)4, (u32)51)), (u32)20544, (u32)7);
            break;
            ;
        case 2:
            (s32)title_draw_kanji_text((u32)0x0602FEACu, (u32)635666560);
            title_put_kanji_row((u32)((s32)title_text_at((u32)635650048, (u32)4, (u32)48)), (u32)20480, (u32)16);
            title_put_kanji_row((u32)((s32)title_text_at((u32)635650048, (u32)4, (u32)51)), (u32)20544, (u32)7);
            break;
            ;
    }
    (s32)main_start_color_offset_fade((u32)0, (u32)66, (u32)16, (u32)(fp + 12u), (u32)(fp + 24u));
    library(0x0601D0F0u, (2), (u32)((u32)635961342), (u32)((u32)32768));
    w32s(0x060FFD34u, (u32)16777216);
    guest_sp = fp + 40u;
    return 0;
}

/* 060291E4 */
u32 title_hide_save_message(void)
{
    const u32 fp = guest_sp -= 40u;
    zero(fp + 0u, 12u);
    w32s((fp + 0u), (u32)(-256));
    w32s((fp + 4u), (u32)(-256));
    w32s((fp + 8u), (u32)(-256));
    zero(fp + 12u, 12u);
    w32s((fp + 12u), (u32)0);
    w32s((fp + 16u), (u32)0);
    w32s((fp + 20u), (u32)0);
    zero(fp + 24u, 12u);
    w32s((fp + 24u), (u32)(-192));
    w32s((fp + 28u), (u32)(-192));
    w32s((fp + 32u), (u32)(-192));
    (s32)main_start_color_offset_fade((u32)0, (u32)66, (u32)256, (u32)(fp + 12u), (u32)(fp + 12u));
    library(0x0601D0F0u, (2), (u32)((u32)635961342), (u32)((u32)32768));
    w32s(0x060FFD34u, (u32)0);
    guest_sp = fp + 40u;
    return 0;
}

/* 06029250 */
u32 title_draw_save_menu(void)
{
    s32 i_ = 0, value_ = 0, value2_ = 0;
    u32 t1;
    title_put_picture((u32)((s32)title_text_at((u32)635633664, (u32)8, (u32)2)), (u32)2, (u32)16, (u32)544);
    title_put_picture((u32)((s32)title_text_at((u32)635633664, (u32)24, (u32)2)), (u32)2, (u32)10, (u32)576);
    for ((i_ = 0); (i_ <= 3); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        (value_ = 0);
        if ((r16s(0x060234FEu) == i_))
        {
            (value_ = 1);
        }
        title_draw_save_frame((u32)i_, (u32)value_);
        if ((!r16s((u32)((u32)((u32)0x06024750u) + (u32)((s32)((u32)i_ * (u32)4)) * 2u))))
        {
            title_draw_save((u32)i_);
        }
        else
        {
            (value2_ = 1);
            if ((r16s((u32)((u32)((u32)0x06024750u) + (u32)((s32)((u32)i_ * (u32)4)) * 2u)) > 0))
            {
                (value2_ = 0);
            }
            if ((r16s((u32)((u32)((u32)0x06024750u) + (u32)((s32)((u32)i_ * (u32)4)) * 2u)) == (-1)))
            {
                (value2_ = 1);
            }
            if ((r16s((u32)((u32)((u32)0x06024750u) + (u32)((s32)((u32)i_ * (u32)4)) * 2u)) < (-1)))
            {
                (value2_ = 2);
            }
            title_draw_empty_save((u32)i_, (u32)value2_);
        }
    }
    return 0;
}

/* 06029328 */
u32 title_save_pad_pressed(void)
{
    u16 v_ = 0, now_ = 0;
    (now_ = r16u(0x0603901Au));
    (v_ = (u16)(now_ | (~r16u(0x06014F8Au))));
    w16u(0x06014F8Au, (u32)now_);
    (now_ = 0u);
    if (((v_ & 3840) != 3840))
    {
        (now_ = 1u);
    }
    return (u32)((s32)now_);
    return 0;
}

/* 0602935C */
u32 title_save_menu_step(void)
{
    const u32 fp = guest_sp -= 40u;
    s32 i_ = 0, chosen_ = 0, error_ = 0;
    u16 moved_ = 0, pad_ = 0, pressed_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7, t8, t9;
    zero(fp + 0u, 12u);
    w32s((fp + 0u), (u32)(-256));
    w32s((fp + 4u), (u32)(-256));
    w32s((fp + 8u), (u32)(-256));
    zero(fp + 12u, 12u);
    w32s((fp + 12u), (u32)0);
    w32s((fp + 16u), (u32)0);
    w32s((fp + 20u), (u32)0);
    zero(fp + 24u, 12u);
    w32s((fp + 24u), (u32)(-192));
    w32s((fp + 28u), (u32)(-192));
    w32s((fp + 32u), (u32)(-192));
    if ((r16s(0x06038FF0u) & 3))
    {
        { const u32 result = (u32)0; guest_sp = fp + 40u; return result; }
    }
    (moved_ = 0u);
    (pad_ = (u16)((s32)title_read_menu_pad()));
    if ((!((pad_ >> 12) & 1)))
    {
        (moved_ = 1u);
        (t1 = 0x06014F7Cu, t2 = (u32)r16s(t1), w16s(t1, (u32)((s32)((u32)((s16)t2) - (u32)1))), (s16)t2);
    }
    if ((!((pad_ >> 13) & 1)))
    {
        (t3 = 0x06014F7Cu, t4 = (u32)r16s(t3), w16s(t3, (u32)((s32)((u32)((s16)t4) + (u32)1))), (s16)t4);
        (t5 = (u32)moved_, (moved_ = (u16)((s32)((u32)moved_ + (u32)1))), (u16)t5);
    }
    (t6 = 0x06014F7Cu, w16s(t6, (u32)(r16s(t6) & 3)));
    if (moved_)
    {
        (s32)(effect_asked((u32)0, 0u), main_sound_play((u32)0));
        for ((i_ = 0); (i_ <= 3); (t7 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t7))
        {
            if ((i_ == r16s(0x06014F7Cu)))
            {
                (chosen_ = 1);
            }
            else
            {
                (chosen_ = 0);
            }
            title_draw_save_frame((u32)i_, (u32)chosen_);
        }
        if (r16s(0x06039070u))
        {
            title_hide_save_message();
            w16s(0x06039070u, (u32)0);
        }
    }
    (pad_ = (u16)r16s((u32)((u32)0x0603901Au)));
    (pressed_ = r16u(0x06038FF2u));
    w16s((u32)((u32)0x06014F8Au), (u32)pad_);
    if (r16s(0x06039070u))
    {
        if (((pressed_ & 3840) != 3840))
        {
            title_hide_save_message();
            w16s(0x06039070u, (u32)0);
        }
    }
    else
    {
        if ((!((pressed_ >> 8) & 1)))
        {
            (s32)(effect_asked((u32)22, 0u), main_sound_play((u32)22));
            { const u32 result = (u32)1; guest_sp = fp + 40u; return result; }
        }
        if (((pressed_ & 3584) != 3584))
        {
            (error_ = 0);
            if ((!r16s((u32)((u32)0x06024750u + (u32)r16s(0x06014F7Cu) * 8u))))
            {
                w16u((u32)((u32)0x060234FEu), (u32)r16s(0x06014F7Cu));
                if ((s32)main_load_game())
                {
                    title_show_save_message((u32)1);
                    w16s(0x06039070u, (u32)1);
                    (error_ = 1);
                }
            }
            else
            {
                if ((r16s((u32)((u32)0x06024750u + (u32)r16s(0x06014F7Cu) * 8u)) > 0))
                {
                    w16u((u32)((u32)0x060234FEu), (u32)r16s(0x06014F7Cu));
                    (s32)main_reset_save();
                    if ((s32)main_save_game())
                    {
                        title_show_save_message((u32)2);
                        w16s(0x06039070u, (u32)1);
                        (t8 = (u32)error_, (error_ = (s32)((u32)error_ + (u32)1)), (s32)t8);
                    }
                }
                else
                {
                    title_show_save_message((u32)0);
                    w16s(0x06039070u, (u32)1);
                    (t9 = (u32)error_, (error_ = (s32)((u32)error_ + (u32)1)), (s32)t9);
                }
            }
            if ((!error_))
            {
                (s32)(effect_asked((u32)1, 0u), main_sound_play((u32)1));
                { const u32 result = (u32)1; guest_sp = fp + 40u; return result; }
            }
            (s32)(effect_asked((u32)24, 0u), main_sound_play((u32)24));
            w16u((u32)((u32)0x060234FEu), (u32)r16s((u32)((u32)0x06014F7Cu + 2u)));
        }
    }
    { const u32 result = (u32)0; guest_sp = fp + 40u; return result; }
    guest_sp = fp + 40u;
    return 0;
}

/* 06029550 */
u32 title_end_save_menu(void)
{
    s32 i_ = 0;
    u32 t1;
    (i_ = 0);
    do
    {
        (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1);
        (s32)title_menu_frame();
    }
    while ((i_ <= 23));
    slSynch();
    return 0;
}

/* 06029588 */
u32 title_save_menu(void)
{
    const u32 fp = guest_sp -= 40u;
    zero(fp + 0u, 12u);
    w32s((fp + 0u), (u32)(-256));
    w32s((fp + 4u), (u32)(-256));
    w32s((fp + 8u), (u32)(-256));
    zero(fp + 12u, 12u);
    w32s((fp + 12u), (u32)0);
    w32s((fp + 16u), (u32)0);
    w32s((fp + 20u), (u32)0);
    zero(fp + 24u, 12u);
    w32s((fp + 24u), (u32)(-80));
    w32s((fp + 28u), (u32)(-80));
    w32s((fp + 32u), (u32)(-80));
    (s32)main_set_current_save((u32)(-1));
    (s32)main_save_game();
    (s32)main_find_saves();
    title_init_save_menu();
    (s32)main_start_color_offset_fade((u32)0, (u32)67, (u32)32, (u32)(fp + 0u), (u32)(fp + 12u));
    slSynch();
    library(0x0601D104u, (0));
    slSynch();
    do
    {
        (s32)title_menu_frame();
    }
    while ((!((s32)title_save_menu_step())));
    library(0x0601D0F0u, (2), (u32)((u32)635961342), (u32)((u32)32768));
    (s32)main_start_color_offset_fade((u32)0, (u32)67, (u32)16, (u32)(fp + 12u), (u32)(fp + 0u));
    (s32)main_load_game();
    (s32)main_set_current_save((u32)r16s(0x060234FEu));
    (s32)main_save_game();
    title_end_save_menu();
    guest_sp = fp + 40u;
    return 0;
}

/* 0602967C */
u32 title_clear_screens(void)
{
    (s32)main_clear_color_fades();
    (s32)main_color_fade_task();
    (s32)main_send_palettes();
    title_clear_menu_pad();
    (s32)title_init_parts();
    w16s(0x060FFCE2u, (u32)0);
    w16s(0x060FFD90u, (u32)w16s(0x060FFD92u, (u32)0));
    w16s(0x060FFDACu, (u32)0);
    w16s(0x060FFDD0u, (u32)0);
    title_set_window_1((u32)0, (u32)0, (u32)319, (u32)223, (u32)160, (u32)112);
    title_set_window_2((u32)0, (u32)0, (u32)319, (u32)223, (u32)160, (u32)112);
    w16s(0x06038FF0u, (u32)0);
    return 0;
}

/* 06029734 */
u32 title_fill_text(u32 a0, u32 a1, u32 a2, u32 a3)
{
    s32 which_ = 0, j_ = 0, amount_ = 0, i_ = 0;
    u16 mode_ = 0;
    u32 p_ = 0;
    u32 t1, t2, t3;
    (which_ = (s32)a0);
    (j_ = (s32)a1);
    (amount_ = (s32)a2);
    (mode_ = (u16)a3);
    do
    {
        (p_ = (u32)which_);
        (i_ = amount_);
        do
        {
            w16s((u32)p_, (u32)mode_);
            (t1 = (u32)p_, (p_ = ((u32)p_ + 2u)), (u32)t1);
            (t2 = (u32)i_, (i_ = (s32)((u32)i_ - (u32)1)), (s32)t2);
        }
        while ((i_ > 0));
        (which_ = (s32)((u32)which_ + (u32)128));
        (t3 = (u32)j_, (j_ = (s32)((u32)j_ - (u32)1)), (s32)t3);
    }
    while ((j_ > 0));
    return 0;
}

/* 0602975C */
u32 title_put_picture_row(u32 a0, u32 a1, u32 a2, u32 a3)
{
    s32 where_ = 0, rows_ = 0, columns_ = 0, i_ = 0, value_ = 0;
    u16 first_character_ = 0;
    u32 p_ = 0;
    u32 t1, t2, t3, t4;
    (where_ = (s32)a0);
    (rows_ = (s32)a1);
    (columns_ = (s32)a2);
    (first_character_ = (u16)a3);
    do
    {
        (p_ = (u32)where_);
        (i_ = columns_);
        do
        {
            (value_ = (s32)first_character_);
            (t1 = (u32)first_character_, (first_character_ = (u16)((s32)((u32)first_character_ + (u32)1))), (u16)t1);
            w16s((u32)p_, (u32)value_);
            (t2 = (u32)p_, (p_ = ((u32)p_ + 2u)), (u32)t2);
            (t3 = (u32)i_, (i_ = (s32)((u32)i_ - (u32)1)), (s32)t3);
        }
        while ((i_ > 0));
        (where_ = (s32)((u32)where_ + (u32)128));
        (t4 = (u32)rows_, (rows_ = (s32)((u32)rows_ - (u32)1)), (s32)t4);
    }
    while ((rows_ > 0));
    return 0;
}

/* 06029788 */
u32 title_put_picture_256(u32 a0, u32 a1, u32 a2, u32 a3)
{
    s32 which_ = 0, j_ = 0, amount_ = 0, i_ = 0;
    u16 mode_ = 0;
    u32 p_ = 0;
    u32 t1, t2, t3;
    (which_ = (s32)a0);
    (j_ = (s32)a1);
    (amount_ = (s32)a2);
    (mode_ = (u16)a3);
    do
    {
        (p_ = (u32)which_);
        (i_ = amount_);
        do
        {
            w16s((u32)p_, (u32)mode_);
            (t1 = (u32)p_, (p_ = ((u32)p_ + 2u)), (u32)t1);
            (mode_ = (u16)((s32)((u32)mode_ + (u32)2)));
            (t2 = (u32)i_, (i_ = (s32)((u32)i_ - (u32)1)), (s32)t2);
        }
        while ((i_ > 0));
        (which_ = (s32)((u32)which_ + (u32)128));
        (t3 = (u32)j_, (j_ = (s32)((u32)j_ - (u32)1)), (s32)t3);
    }
    while ((j_ > 0));
    return 0;
}

/* 060297B4 */
u32 title_clear_menu_pad(void)
{
    s32 i_ = 0;
    u32 t1;
    w16s(0x06039014u, (u32)0);
    for ((i_ = 0); (i_ <= 6); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        w16u((u32)((u32)0x06039000u + (u32)i_ * 2u), (u32)65535);
    }
    if ((r8u(0x0601C642u) && (r8u((u32)r32u(0x0601C63Cu)) == 2)))
    {
        w16u((u32)((u32)0x06039000u + (u32)i_ * 2u), (u32)r16u(((u32)r32u(0x0601C63Cu) + 2u)));
    }
    else
    {
        w16u((u32)((u32)0x06039000u + (u32)i_ * 2u), (u32)65535);
    }
    w16u(0x06038FF2u, (u32)65535);
    return 0;
}

/* 06029820 */
u32 title_read_menu_pad(void)
{
    s32 menu_pad_history2_ = 0, i_ = 0, value_ = 0, value3_ = 0;
    u16 result_ = 0, value2_ = 0;
    s16 menu_pad_history3_ = 0;
    u32 t1;
    (menu_pad_history2_ = (s32)((u32)r16u((u32)((u32)0x06039014u)) - (u32)1));
    if ((menu_pad_history2_ < 0))
    {
        (menu_pad_history2_ = 7);
    }
    if ((r8u(0x0601C642u) && (r8u((u32)((u32)r32s((u32)((u32)0x0601C63Cu)))) == 2)))
    {
        (result_ = r16u((u32)((u32)((s32)((u32)r32s((u32)((u32)0x0601C63Cu)) + (u32)2)))));
    }
    else
    {
        (result_ = 0xFFFFu);
    }
    w16u(0x0603901Au, (u32)result_);
    w16u(0x06038FF2u, (u32)((~r16s((u32)((u32)((u32)0x06039000u) + (u32)menu_pad_history2_ * 2u))) | result_));
    (menu_pad_history3_ = (s16)r16u((u32)((u32)0x06039014u)));
    w16u((u32)((u32)0x06039014u), (u32)((s32)((u32)menu_pad_history3_ + (u32)1)));
    w16s((u32)((u32)((u32)0x06039000u) + (u32)((u16)menu_pad_history3_) * 2u), (u32)result_);
    w16u((u32)((u32)0x06039014u), (u32)(((s32)((u32)menu_pad_history3_ + (u32)1)) & 7));
    (value2_ = 0u);
    for ((i_ = 0); (i_ <= 7); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        (value2_ = (u16)(value2_ | r16s((u32)((u32)((u32)0x06039000u) + (u32)i_ * 2u))));
    }
    (value3_ = menu_pad_history2_);
    (value_ = (s32)((u32)value3_ * (u32)2));
    (result_ = (u16)((~r16s((u32)((u32)((u32)((u32)((u32)0x06039000u)) + (u32)value_)))) | result_));
    (result_ = (u16)(value2_ & result_));
    return (u32)((s32)result_);
    return 0;
}

/* 060298CC */
u32 title_print_hex_4(u32 a0, u32 a1)
{
    u16 number_ = 0;
    u32 to_ = 0;
    u8 at_ = 0, digit_ = 0;
    u32 t1, t2, t3, t4;
    (number_ = (u16)a0);
    (to_ = (u32)a1);
    (at_ = 0u);
    (digit_ = (u8)((number_ >> 12) | 48));
    if ((digit_ > 57))
    {
        (digit_ = (u8)((s32)((u32)digit_ + (u32)7)));
    }
    w16s((u32)((u32)to_ + (u32)(t1 = (u32)at_, (at_ = (u8)((s32)((u32)at_ + (u32)1))), (u8)t1) * 2u), (u32)((s32)((u32)digit_ * (u32)2)));
    (digit_ = (u8)(((number_ >> 8) | 48) & 63));
    if ((digit_ > 57))
    {
        (digit_ = (u8)((s32)((u32)digit_ + (u32)7)));
    }
    w16s((u32)((u32)to_ + (u32)(t2 = (u32)at_, (at_ = (u8)((s32)((u32)at_ + (u32)1))), (u8)t2) * 2u), (u32)((s32)((u32)digit_ * (u32)2)));
    (digit_ = (u8)(((number_ >> 4) | 48) & 63));
    if ((digit_ > 57))
    {
        (digit_ = (u8)((s32)((u32)digit_ + (u32)7)));
    }
    w16s((u32)((u32)to_ + (u32)(t3 = (u32)at_, (at_ = (u8)((s32)((u32)at_ + (u32)1))), (u8)t3) * 2u), (u32)((s32)((u32)digit_ * (u32)2)));
    (digit_ = (u8)((number_ | 48) & 63));
    if ((digit_ > 57))
    {
        (digit_ = (u8)((s32)((u32)digit_ + (u32)7)));
    }
    w16s((u32)((u32)to_ + (u32)(t4 = (u32)at_, (at_ = (u8)((s32)((u32)at_ + (u32)1))), (u8)t4) * 2u), (u32)((s32)((u32)digit_ * (u32)2)));
    return 0;
}

/* 06029970 */
u32 title_print_hex_8(u32 a0, u32 a1)
{
    u32 number_ = 0, to_ = 0;
    u8 at_ = 0, digit_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7, t8;
    (number_ = a0);
    (to_ = (u32)a1);
    (at_ = 0u);
    (digit_ = (u8)(((u32)((u32)number_ >> 28)) | ((u32)48)));
    if ((digit_ > 57))
    {
        (digit_ = (u8)((s32)((u32)digit_ + (u32)7)));
    }
    w16s((u32)((u32)to_ + (u32)(t1 = (u32)at_, (at_ = (u8)((s32)((u32)at_ + (u32)1))), (u8)t1) * 2u), (u32)((s32)((u32)digit_ * (u32)2)));
    (digit_ = (u8)(((u32)(((u32)((u32)number_ >> 24)) | ((u32)48))) & ((u32)63)));
    if ((digit_ > 57))
    {
        (digit_ = (u8)((s32)((u32)digit_ + (u32)7)));
    }
    w16s((u32)((u32)to_ + (u32)(t2 = (u32)at_, (at_ = (u8)((s32)((u32)at_ + (u32)1))), (u8)t2) * 2u), (u32)((s32)((u32)digit_ * (u32)2)));
    (digit_ = (u8)(((u32)(((u32)((u32)number_ >> 20)) | ((u32)48))) & ((u32)63)));
    if ((digit_ > 57))
    {
        (digit_ = (u8)((s32)((u32)digit_ + (u32)7)));
    }
    w16s((u32)((u32)to_ + (u32)(t3 = (u32)at_, (at_ = (u8)((s32)((u32)at_ + (u32)1))), (u8)t3) * 2u), (u32)((s32)((u32)digit_ * (u32)2)));
    (digit_ = (u8)(((u32)(((u32)((u32)number_ >> 16)) | ((u32)48))) & ((u32)63)));
    if ((digit_ > 57))
    {
        (digit_ = (u8)((s32)((u32)digit_ + (u32)7)));
    }
    w16s((u32)((u32)to_ + (u32)(t4 = (u32)at_, (at_ = (u8)((s32)((u32)at_ + (u32)1))), (u8)t4) * 2u), (u32)((s32)((u32)digit_ * (u32)2)));
    (digit_ = (u8)(((u32)(((u32)((u32)number_ >> 12)) | ((u32)48))) & ((u32)63)));
    if ((digit_ > 57))
    {
        (digit_ = (u8)((s32)((u32)digit_ + (u32)7)));
    }
    w16s((u32)((u32)to_ + (u32)(t5 = (u32)at_, (at_ = (u8)((s32)((u32)at_ + (u32)1))), (u8)t5) * 2u), (u32)((s32)((u32)digit_ * (u32)2)));
    (digit_ = (u8)(((u32)(((u32)((u32)number_ >> 8)) | ((u32)48))) & ((u32)63)));
    if ((digit_ > 57))
    {
        (digit_ = (u8)((s32)((u32)digit_ + (u32)7)));
    }
    w16s((u32)((u32)to_ + (u32)(t6 = (u32)at_, (at_ = (u8)((s32)((u32)at_ + (u32)1))), (u8)t6) * 2u), (u32)((s32)((u32)digit_ * (u32)2)));
    (digit_ = (u8)(((u32)(((u32)((u32)number_ >> 4)) | ((u32)48))) & ((u32)63)));
    if ((digit_ > 57))
    {
        (digit_ = (u8)((s32)((u32)digit_ + (u32)7)));
    }
    w16s((u32)((u32)to_ + (u32)(t7 = (u32)at_, (at_ = (u8)((s32)((u32)at_ + (u32)1))), (u8)t7) * 2u), (u32)((s32)((u32)digit_ * (u32)2)));
    (digit_ = (u8)(((u32)(((u32)number_) | ((u32)48))) & ((u32)63)));
    if ((digit_ > 57))
    {
        (digit_ = (u8)((s32)((u32)digit_ + (u32)7)));
    }
    w16s((u32)((u32)to_ + (u32)(t8 = (u32)at_, (at_ = (u8)((s32)((u32)at_ + (u32)1))), (u8)t8) * 2u), (u32)((s32)((u32)digit_ * (u32)2)));
    return 0;
}

/* 06029AC0 */
u32 title_print_decimal(u32 a0, u32 a1)
{
    const u32 fp = guest_sp -= 16u;
    s16 which_ = 0;
    u32 to_ = 0;
    u8 at_ = 0, i_ = 0, digit_ = 0;
    u32 t1, t2, t3, t4;
    (which_ = (s16)a0);
    (to_ = (u32)a1);
    (at_ = 0u);
    zero(fp + 0u, 16u);
    w32s((fp + 0u), (u32)10000);
    w32s((fp + 4u), (u32)1000);
    w32s((fp + 8u), (u32)100);
    w32s((fp + 12u), (u32)10);
    if ((which_ < 0))
    {
        w16s((u32)((u32)to_ + (u32)(t1 = (u32)at_, (at_ = (u8)((s32)((u32)at_ + (u32)1))), (u8)t1) * 2u), (u32)90);
        (which_ = (s16)((s32)(0u - (u32)which_)));
    }
    else
    {
        w16s((u32)((u32)to_ + (u32)(t2 = (u32)at_, (at_ = (u8)((s32)((u32)at_ + (u32)1))), (u8)t2) * 2u), (u32)64);
    }
    for ((i_ = 0u); (i_ < 4); (t3 = (u32)i_, (i_ = (u8)((s32)((u32)i_ + (u32)1))), (u8)t3))
    {
        (digit_ = (u8)divs(which_, r32s((u32)((u32)(fp + 0u) + (u32)i_ * 4u))));
        w16s((u32)((u32)to_ + (u32)(t4 = (u32)at_, (at_ = (u8)((s32)((u32)at_ + (u32)1))), (u8)t4) * 2u), (u32)((s32)((u32)((s32)((u32)digit_ + (u32)48)) * (u32)2)));
        (which_ = (s16)((s32)((u32)which_ - (u32)((s32)((u32)digit_ * (u32)r32s((u32)((u32)(fp + 0u) + (u32)i_ * 4u)))))));
    }
    w16s((u32)((u32)to_ + (u32)at_ * 2u), (u32)((s32)((u32)((s32)((u32)which_ + (u32)48)) * (u32)2)));
    guest_sp = fp + 16u;
    return 0;
}

/* 06029B70 */
u32 title_print_decimal_fixed(u32 a0, u32 a1)
{
    const u32 fp = guest_sp -= 16u;
    s32 which_ = 0;
    u32 to_ = 0;
    u8 at_ = 0, i_ = 0, digit_ = 0;
    s16 v_ = 0;
    u32 t1, t2, t3, t4;
    (which_ = (s32)a0);
    (to_ = (u32)a1);
    (at_ = 0u);
    zero(fp + 0u, 16u);
    w32s((fp + 0u), (u32)10000);
    w32s((fp + 4u), (u32)1000);
    w32s((fp + 8u), (u32)100);
    w32s((fp + 12u), (u32)10);
    (v_ = (s16)(which_ >> 16));
    if ((v_ < 0))
    {
        w16s((u32)((u32)to_ + (u32)(t1 = (u32)at_, (at_ = (u8)((s32)((u32)at_ + (u32)1))), (u8)t1) * 2u), (u32)90);
        (v_ = (s16)((s32)(0u - (u32)v_)));
    }
    else
    {
        w16s((u32)((u32)to_ + (u32)(t2 = (u32)at_, (at_ = (u8)((s32)((u32)at_ + (u32)1))), (u8)t2) * 2u), (u32)64);
    }
    for ((i_ = 0u); (i_ < 4); (t3 = (u32)i_, (i_ = (u8)((s32)((u32)i_ + (u32)1))), (u8)t3))
    {
        (digit_ = (u8)divs(v_, r32s((u32)((u32)(fp + 0u) + (u32)i_ * 4u))));
        w16s((u32)((u32)to_ + (u32)(t4 = (u32)at_, (at_ = (u8)((s32)((u32)at_ + (u32)1))), (u8)t4) * 2u), (u32)((s32)((u32)((s32)((u32)digit_ + (u32)48)) * (u32)2)));
        (v_ = (s16)((s32)((u32)v_ - (u32)((s32)((u32)digit_ * (u32)r32s((u32)((u32)(fp + 0u) + (u32)i_ * 4u)))))));
    }
    w16s((u32)((u32)to_ + (u32)at_ * 2u), (u32)((s32)((u32)((s32)((u32)v_ + (u32)48)) * (u32)2)));
    guest_sp = fp + 16u;
    return 0;
}

/* 06029C24 */
u32 title_menu_frame(void)
{
    u32 t1, t2;
    (s32)title_part_task();
    (s32)title_draw_parts();
    (s32)main_color_fade_task();
    (s32)main_send_palettes();
    (s32)main_sound_task();
    (s32)main_voice_task();
    slSynch();
    (t1 = 0x06038FF0u, t2 = (u32)r16s(t1), w16s(t1, (u32)((s32)((u32)((s16)t2) + (u32)1))), (s16)t2);
    return 0;
}

/* 06029C84 */
u32 title_rotate_matrix(u32 a0, u32 a1)
{
    u8 order_ = 0;
    u32 angle_ = 0;
    (order_ = (u8)a0);
    (angle_ = (u32)a1);
    switch (order_)
    {
        case 1:
            slRotX((u32)((s16)((s32)(0u - (u32)r16s((u32)angle_)))));
            break;
            ;
        case 2:
            slRotY((u32)((s16)((s32)(0u - (u32)r16s(((u32)angle_ + 2u))))));
            break;
            ;
        case 3:
            slRotZ((u32)((s16)((s32)(0u - (u32)r16s(((u32)angle_ + 4u))))));
            break;
            ;
        case 4:
            slRotX((u32)((s16)((s32)(0u - (u32)r16s((u32)angle_)))));
            slRotY((u32)((s16)((s32)(0u - (u32)r16s(((u32)angle_ + 2u))))));
            break;
            ;
        case 5:
            slRotX((u32)((s16)((s32)(0u - (u32)r16s((u32)angle_)))));
            slRotZ((u32)((s16)((s32)(0u - (u32)r16s(((u32)angle_ + 4u))))));
            break;
            ;
        case 6:
            slRotY((u32)((s16)((s32)(0u - (u32)r16s(((u32)angle_ + 2u))))));
            slRotX((u32)((s16)((s32)(0u - (u32)r16s((u32)angle_)))));
            break;
            ;
        case 7:
            slRotY((u32)((s16)((s32)(0u - (u32)r16s(((u32)angle_ + 2u))))));
            slRotZ((u32)((s16)((s32)(0u - (u32)r16s(((u32)angle_ + 4u))))));
            break;
            ;
        case 9:
            slRotZ((u32)((s16)((s32)(0u - (u32)r16s(((u32)angle_ + 4u))))));
            slRotX((u32)((s16)((s32)(0u - (u32)r16s((u32)angle_)))));
            break;
            ;
        case 8:
            slRotZ((u32)((s16)((s32)(0u - (u32)r16s(((u32)angle_ + 4u))))));
            slRotY((u32)((s16)((s32)(0u - (u32)r16s(((u32)angle_ + 2u))))));
            break;
            ;
        case 10:
            slRotX((u32)((s16)((s32)(0u - (u32)r16s((u32)angle_)))));
            slRotY((u32)((s16)((s32)(0u - (u32)r16s(((u32)angle_ + 2u))))));
            slRotZ((u32)((s16)((s32)(0u - (u32)r16s(((u32)angle_ + 4u))))));
            break;
            ;
        case 11:
            slRotX((u32)((s16)((s32)(0u - (u32)r16s((u32)angle_)))));
            slRotZ((u32)((s16)((s32)(0u - (u32)r16s(((u32)angle_ + 4u))))));
            slRotY((u32)((s16)((s32)(0u - (u32)r16s(((u32)angle_ + 2u))))));
            break;
            ;
        case 12:
            slRotY((u32)((s16)((s32)(0u - (u32)r16s(((u32)angle_ + 2u))))));
            slRotX((u32)((s16)((s32)(0u - (u32)r16s((u32)angle_)))));
            slRotZ((u32)((s16)((s32)(0u - (u32)r16s(((u32)angle_ + 4u))))));
            break;
            ;
        case 13:
            slRotY((u32)((s16)((s32)(0u - (u32)r16s(((u32)angle_ + 2u))))));
            slRotZ((u32)((s16)((s32)(0u - (u32)r16s(((u32)angle_ + 4u))))));
            slRotX((u32)((s16)((s32)(0u - (u32)r16s((u32)angle_)))));
            break;
            ;
        case 14:
            slRotZ((u32)((s16)((s32)(0u - (u32)r16s(((u32)angle_ + 4u))))));
            slRotX((u32)((s16)((s32)(0u - (u32)r16s((u32)angle_)))));
            slRotY((u32)((s16)((s32)(0u - (u32)r16s(((u32)angle_ + 2u))))));
            break;
            ;
        case 15:
            slRotZ((u32)((s16)((s32)(0u - (u32)r16s(((u32)angle_ + 4u))))));
            slRotY((u32)((s16)((s32)(0u - (u32)r16s(((u32)angle_ + 2u))))));
            slRotX((u32)((s16)((s32)(0u - (u32)r16s((u32)angle_)))));
            break;
            ;
    }
    return 0;
}

/* 06029E38 */
u32 title_kanji_place(u32 a0, u32 a1)
{
    u32 to_ = 0, to2_ = 0;
    u32 t1, t2, t3;
    (to_ = (u32)a0);
    (to2_ = (u32)a1);
    if ((r32s((u32)to_) <= 159))
    {
        if ((r32s((u32)to2_) <= 158))
        {
            w32s((u32)to_, (u32)((s32)((u32)((s32)((u32)r32s((u32)to_) * (u32)2)) - (u32)225)));
        }
        else
        {
            w32s((u32)to_, (u32)((s32)((u32)((s32)((u32)r32s((u32)to_) * (u32)2)) - (u32)224)));
        }
    }
    else
    {
        if ((r32s((u32)to2_) <= 158))
        {
            w32s((u32)to_, (u32)((s32)((u32)((s32)((u32)r32s((u32)to_) * (u32)2)) - (u32)353)));
        }
        else
        {
            w32s((u32)to_, (u32)((s32)((u32)((s32)((u32)r32s((u32)to_) * (u32)2)) - (u32)352)));
        }
    }
    if ((r32s((u32)to2_) <= 126))
    {
        (t1 = (u32)to2_, w32s(t1, (u32)((s32)((u32)r32s(t1) - (u32)31))));
    }
    else
    {
        if ((r32s((u32)to2_) <= 158))
        {
            (t2 = (u32)to2_, w32s(t2, (u32)((s32)((u32)r32s(t2) - (u32)32))));
        }
        else
        {
            (t3 = (u32)to2_, w32s(t3, (u32)((s32)((u32)r32s(t3) - (u32)126))));
        }
    }
    return 0;
}

/* 06029EA8 */
u32 title_draw_kanji(u32 a0, u32 a1)
{
    const u32 fp = guest_sp -= 8u;
    u32 character_ = 0, to_ = 0, line_ = 0, p_ = 0, code_ = 0;
    s32 x_ = 0, y_ = 0, mask_ = 0, pixel_ = 0;
    u8 high_ = 0, low_ = 0;
    u32 t1, t2, t3, t4, t5;
    (character_ = (u32)a0);
    (to_ = (u32)a1);
    (high_ = r8u((u32)(t2 = (u32)character_, (character_ = ((u32)character_ + 1u)), (u32)t2)));
    (low_ = r8u((u32)character_));
    (code_ = (u32)(((s32)((u32)high_ << 8)) | low_));
    w32s((fp + 0u), (u32)((u32)code_ >> 8));
    w32s((fp + 4u), (u32)(((u32)code_) - ((u32)((s32)((u32)r32s((fp + 0u)) << 8)))));
    title_kanji_place((u32)(fp + 0u), (u32)(fp + 4u));
    (line_ = (u32)((s32)((u32)((s32)((u32)((s32)((u32)((s32)((u32)((s32)((u32)r32s((fp + 0u)) - (u32)33)) * (u32)94)) + (u32)((s32)((u32)r32s((fp + 4u)) - (u32)33)))) * (u32)32)) + (u32)2097152)));
    for ((y_ = 0); (y_ <= 15); (t3 = (u32)y_, (y_ = (s32)((u32)y_ + (u32)1)), (s32)t3))
    {
        (mask_ = 32768);
        for ((x_ = 0); (x_ <= 15); (t4 = (u32)x_, (x_ = (s32)((u32)x_ + (u32)1)), (s32)t4))
        {
            (p_ = ((u32)((u32)((u32)((u32)to_ + (u32)((x_ % 8) >> 1)) + (u32)((s32)((u32)(x_ & 65528) * (u32)4))) + (u32)((s32)((u32)(y_ % 8) * (u32)4))) + (u32)((s32)((u32)(y_ & 65528) * (u32)8))));
            if ((r16u((u32)line_) & mask_))
            {
                if ((!((x_ % 8) & 1)))
                {
                    (pixel_ = 16);
                }
                else
                {
                    w8s((u32)p_, (u32)(pixel_ | 1));
                }
            }
            else
            {
                if ((!((x_ % 8) & 1)))
                {
                    (pixel_ = 0);
                }
                else
                {
                    w8s((u32)p_, (u32)pixel_);
                }
            }
            (mask_ = (mask_ >> 1));
        }
        (t5 = (u32)line_, (line_ = ((u32)line_ + 2u)), (u32)t5);
    }
    guest_sp = fp + 8u;
    return 0;
}

/* 06029FD8 */
u32 title_draw_kanji_256(u32 a0, u32 a1)
{
    const u32 fp = guest_sp -= 8u;
    u32 character_ = 0, to_ = 0, line_ = 0, p_ = 0;
    s32 x_ = 0, y_ = 0, mask_ = 0;
    u32 t1, t2, t3;
    (character_ = (u32)a0);
    (to_ = (u32)a1);
    w32s((fp + 0u), (u32)r8u((u32)character_));
    w32s((fp + 4u), (u32)((s32)((u32)r16u((u32)((u32)character_)) - (u32)((s32)((u32)r32s((fp + 0u)) << 8)))));
    title_kanji_place((u32)(fp + 0u), (u32)(fp + 4u));
    (line_ = (u32)((s32)((u32)((s32)((u32)((s32)((u32)((s32)((u32)((s32)((u32)r32s((fp + 0u)) - (u32)33)) * (u32)94)) + (u32)((s32)((u32)r32s((fp + 4u)) - (u32)33)))) * (u32)32)) + (u32)2097152)));
    for ((y_ = 0); (y_ <= 15); (t1 = (u32)y_, (y_ = (s32)((u32)y_ + (u32)1)), (s32)t1))
    {
        (mask_ = 32768);
        for ((x_ = 0); (x_ <= 15); (t2 = (u32)x_, (x_ = (s32)((u32)x_ + (u32)1)), (s32)t2))
        {
            (p_ = ((u32)((u32)((u32)((u32)to_ + (u32)(x_ % 8)) + (u32)((s32)((u32)(x_ & 65528) * (u32)8))) + (u32)((s32)((u32)(y_ % 8) * (u32)8))) + (u32)((s32)((u32)(y_ & 65528) * (u32)16))));
            if ((r16u((u32)line_) & mask_))
            {
                w8s((u32)p_, (u32)1);
            }
            else
            {
                w8s((u32)p_, (u32)0);
            }
            (mask_ = (mask_ >> 1));
        }
        (t3 = (u32)line_, (line_ = ((u32)line_ + 2u)), (u32)t3);
    }
    guest_sp = fp + 8u;
    return 0;
}

/* 0602A0B8 */
u32 title_put_kanji_16(u32 a0, u32 a1)
{
    u16 number_ = 0, value_ = 0;
    u32 where_ = 0;
    (number_ = (u16)a0);
    (where_ = (u32)a1);
    (value_ = (u16)(((s32)((u32)number_ * (u32)4)) | 2048));
    w16s((u32)where_, (u32)value_);
    w16s((u32)((u32)where_ + 2u), (u32)((s32)((u32)value_ + (u32)1)));
    w16s((u32)((u32)where_ + 128u), (u32)((s32)((u32)value_ + (u32)2)));
    w16s((u32)((u32)where_ + 130u), (u32)((s32)((u32)value_ + (u32)3)));
    return 0;
}

/* 0602A0EC */
u32 title_put_kanji_256(u32 a0, u32 a1)
{
    u16 first_character_ = 0;
    u32 where_ = 0;
    (first_character_ = (u16)a0);
    (where_ = (u32)a1);
    w16s((u32)where_, (u32)first_character_);
    w16s((u32)((u32)where_ + 2u), (u32)((s32)((u32)first_character_ + (u32)2)));
    w16s((u32)((u32)where_ + 128u), (u32)((s32)((u32)first_character_ + (u32)4)));
    w16s((u32)((u32)where_ + 130u), (u32)((s32)((u32)first_character_ + (u32)6)));
    return 0;
}

/* 0602A114 */
u32 title_draw_kanji_text(u32 a0, u32 a1)
{
    u32 to_ = 0;
    s32 value_ = 0, result_ = 0;
    u32 t1;
    (to_ = (u32)a0);
    (value_ = (s32)a1);
    (result_ = 0);
    while (r8u((u32)to_))
    {
        title_draw_kanji((u32)to_, (u32)value_);
        (value_ = (s32)((u32)value_ + (u32)128));
        (to_ = ((u32)to_ + 2u));
        (t1 = (u32)result_, (result_ = (s32)((u32)result_ + (u32)1)), (s32)t1);
    }
    return (u32)result_;
    return 0;
}

/* 0602A164 */
u32 title_set_window_1(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)
{
    s16 left_ = 0, top_ = 0, right_ = 0, bottom_ = 0, middle_x_ = 0, y_ = 0;
    (left_ = (s16)a0);
    (top_ = (s16)a1);
    (right_ = (s16)a2);
    (bottom_ = (s16)a3);
    (middle_x_ = (s16)a4);
    (y_ = (s16)a5);
    w16s((u32)((u32)0x06039020u), (u32)left_);
    w16s((u32)((u32)0x06039020u + 2u), (u32)top_);
    w16s((u32)((u32)0x06039020u + 4u), (u32)right_);
    w16s((u32)((u32)0x06039020u + 6u), (u32)bottom_);
    w16s((u32)((u32)0x06039020u + 8u), (u32)middle_x_);
    w16s((u32)((u32)0x06039020u + 10u), (u32)y_);
    return 0;
}

/* 0602A194 */
u32 title_set_window_2(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)
{
    s16 which_ = 0, value_ = 0, amount_ = 0, mode_ = 0, extra_ = 0, extra2_ = 0;
    (which_ = (s16)a0);
    (value_ = (s16)a1);
    (amount_ = (s16)a2);
    (mode_ = (s16)a3);
    (extra_ = (s16)a4);
    (extra2_ = (s16)a5);
    w16s((u32)((u32)0x06039020u + 12u), (u32)which_);
    w16s((u32)((u32)0x06039020u + 14u), (u32)value_);
    w16s((u32)((u32)0x06039020u + 16u), (u32)amount_);
    w16s((u32)((u32)0x06039020u + 18u), (u32)mode_);
    w16s((u32)((u32)0x06039020u + 20u), (u32)extra_);
    w16s((u32)((u32)0x06039020u + 22u), (u32)extra2_);
    return 0;
}

/* 0602A1C8 */
u32 title_init_parts(void)
{
    s32 i_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7, t8;
    for ((i_ = 0); (i_ <= 63); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        w16s((u32)((u32)0x060367F0u + (u32)i_ * 160u), (u32)0);
        w16s(((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 2u), (u32)0);
        w16s(((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 6u), (u32)0);
        w32s(((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 8u), (u32)0);
        w32s((((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 8u) + 4u), (u32)0);
        w32s((((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 8u) + 8u), (u32)0);
        w32s(((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 20u), (u32)0);
        w32s((((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 20u) + 4u), (u32)0);
        w32s((((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 20u) + 8u), (u32)0);
        w16s(((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 56u), (u32)0);
        w16s((((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 56u) + 2u), (u32)0);
        w16s((((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 56u) + 4u), (u32)0);
        w32s(((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 32u), (u32)0);
        w32s((((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 32u) + 4u), (u32)0);
        w32s((((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 32u) + 8u), (u32)0);
        w16s(((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 64u), (u32)0);
        w16s((((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 64u) + 2u), (u32)0);
        w16s((((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 64u) + 4u), (u32)0);
        w32s(((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 44u), (u32)0);
        w32s((((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 44u) + 4u), (u32)0);
        w32s((((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 44u) + 8u), (u32)0);
        w16u(((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 62u), (u32)0);
        w8u(((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 70u), (u32)0);
        w8s(((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 71u), (u32)0);
        w8s(((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 72u), (u32)0);
        w8s(((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 73u), (u32)0);
        w8u(((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 74u), (u32)0);
        w8u(((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 75u), (u32)0);
        w16s(((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 76u), (u32)0);
        w16u(((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 78u), (u32)0);
        w16u(((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 80u), (u32)0);
        w16s(((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 82u), (u32)0);
        w16s(((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 84u), (u32)0);
        w32s(((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 88u), (u32)0);
        w16s(((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 86u), (u32)0);
        w16s(((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 92u), (u32)0);
        (t4 = (u32)(t3 = (u32)(t2 = (u32)w16s((u32)((u32)((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 144u) + 6u), (u32)0), w16s((u32)((u32)((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 144u) + 4u), t2)), w16s((u32)((u32)((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 144u) + 2u), t3)), w16s((u32)((u32)((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 144u)), t4));
        (t7 = (u32)(t6 = (u32)(t5 = (u32)w16s((u32)((u32)((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 144u) + 14u), (u32)0), w16s((u32)((u32)((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 144u) + 12u), t5)), w16s((u32)((u32)((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 144u) + 10u), t6)), w16s((u32)((u32)((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 144u) + 8u), t7));
    }
    w8u(0x06039038u, (u32)64);
    for ((i_ = 0); (i_ <= 63); (t8 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t8))
    {
        w8s((u32)((u32)0x060367B0u + (u32)i_), (u32)i_);
    }
    return 0;
}

/* 0602A2F0 */
u32 title_run_part(u32 a0, u32 a1)
{
    s32 routine_ = 0, number_ = 0;
    (routine_ = (s32)a0);
    (number_ = (s32)a1);
    call_at((u32)((u32)routine_), (u32)number_, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    return 0;
}

/* 0602A304 */
u32 title_make_part_matrices(void)
{
    const u32 fp = guest_sp -= 3088u;
    s8 i_ = 0, number_ = 0;
    u32 t1;
    (s32)slPushMatrix();
    for ((i_ = 0); (i_ <= 63); (t1 = (u32)i_, (i_ = (s8)((s32)((u32)i_ + (u32)1))), (s8)t1))
    {
        if ((((r16s((u32)((u32)0x060367F0u + (u32)i_ * 160u)) & 1) && (r16s((u32)((u32)0x060367F0u + (u32)i_ * 160u)) & 2)) && (r16s((u32)((u32)0x060367F0u + (u32)i_ * 160u)) < 0)))
        {
            library(0x0601EF32u, (1), (u32)((u32)0));
            (number_ = (s8)i_);
            do
            {
                if (r8u(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 74u)))
                {
                    slLoadMatrix((u32)((u32)((u32)(fp + 0u) + (u32)r8u(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 75u)) * 48u)));
                }
                else
                {
                    if ((r16s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 2u)) & 1))
                    {
                        slLoadMatrix((u32)((u32)((u32)0x060367F0u + (u32)r8u(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 75u)) * 160u) + 96u));
                    }
                }
                if ((r16s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 2u)) < 0))
                {
                    library(0x0602B53Cu, (3), (u32)((u32)((s32)((u32)((s32)((u32)r16s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 56u)) << 16)) + (u32)r32s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 8u))))), (u32)((u32)((s32)((u32)((s32)((u32)r16s((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 56u) + 2u)) << 16)) + (u32)r32s((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 8u) + 4u))))), (u32)((u32)((s32)((u32)((s32)((u32)r16s((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 56u) + 4u)) << 16)) + (u32)r32s((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 8u) + 8u))))));
                }
                else
                {
                    slTranslate((u32)((s32)((u32)((s32)((u32)r16s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 56u)) << 16)) + (u32)r32s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 8u)))), (u32)((s32)((u32)((s32)((u32)r16s((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 56u) + 2u)) << 16)) + (u32)r32s((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 8u) + 4u)))), (u32)((s32)((u32)((s32)((u32)r16s((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 56u) + 4u)) << 16)) + (u32)r32s((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 8u) + 8u)))));
                }
                if ((((s8)r16s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 2u))) < 0))
                {
                    library(0x0602B598u, (1), (u32)((u32)0));
                }
                (s32)title_rotate_matrix((u32)r16u(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 62u)), (u32)((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 64u));
                slTranslate((u32)((s32)(0u - (u32)((s32)((u32)r16s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 56u)) << 16)))), (u32)((s32)(0u - (u32)((s32)((u32)r16s((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 56u) + 2u)) << 16)))), (u32)((s32)(0u - (u32)((s32)((u32)r16s((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 56u) + 4u)) << 16)))));
                if ((r8u(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 75u)) == 255))
                {
                    library(0x0602B5D0u, (1), (u32)((u32)(fp + 3072u)));
                    slMultiMatrix((u32)((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 96u));
                    library(0x0602B53Cu, (3), (u32)((u32)r32s((fp + 3072u))), (u32)((u32)r32s((fp + 3076u))), (u32)((u32)r32s((fp + 3080u))));
                }
                slGetMatrix((u32)((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 96u));
                slGetMatrix((u32)((u32)((u32)(fp + 0u) + (u32)r8u(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 74u)) * 48u)));
                (number_ = r8s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 73u)));
            }
            while ((number_ >= 0));
        }
    }
    (s32)slPopMatrix();
    guest_sp = fp + 3088u;
    return 0;
}

/* 0602A554 */
u32 title_part_task(void)
{
    s32 i_ = 0, j_ = 0;
    u32 t1, t2, t3;
    (i_ = 0);
    for ((j_ = 0); (j_ <= 63); (t1 = (u32)j_, (j_ = (s32)((u32)j_ + (u32)1)), (s32)t1))
    {
        if ((!(r16s((u32)((u32)0x060367F0u + (u32)j_ * 160u)) & 1)))
        {
            w8s((u32)((u32)0x060367B0u + (u32)i_), (u32)j_);
            (t2 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t2);
        }
    }
    w8u(0x06039038u, (u32)i_);
    for ((i_ = 0); (i_ <= 63); (t3 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t3))
    {
        if (((r16s((u32)((u32)0x060367F0u + (u32)i_ * 160u)) & 1) && (r16s((u32)((u32)0x060367F0u + (u32)i_ * 160u)) & 2)))
        {
            title_run_part((u32)r32s((u32)((u32)0x0602FCB0u + (u32)r16u(((u32)((u32)0x060367F0u + (u32)i_ * 160u) + 4u)) * 4u)), (u32)i_);
        }
    }
    title_make_part_matrices();
    return 0;
}

/* 0602A5F4 */
u32 title_free_part(u32 a0)
{
    s8 part_ = 0;
    (part_ = (s8)a0);
    while ((part_ >= 0))
    {
        w16s((u32)((u32)0x060367F0u + (u32)part_ * 160u), (u32)0);
        (part_ = r8s(((u32)((u32)0x060367F0u + (u32)part_ * 160u) + 73u)));
    }
    return 0;
}

/* 0602A624 */
u32 title_fill_parts(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)
{
    u16 kind_ = 0;
    u32 place_ = 0, numbers_ = 0;
    s16 argument_ = 0;
    u8 at_ = 0;
    s8 count_ = 0, first_ = 0, number_ = 0, before_ = 0, i_ = 0;
    s32 flags_ = 0;
    u32 last = 0;
    u32 t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
    u32 t11, t12, t13, t14, t15, t16, t17, t18, t19;
    (kind_ = (u16)a0);
    (place_ = (u32)a1);
    (argument_ = (s16)a2);
    (numbers_ = (u32)a3);
    (at_ = (u8)a4);
    (count_ = (s8)a5);
    (flags_ = ((count_ > 1) ? 7 : 3));
    (first_ = r8s((u32)((u32)numbers_ + (u32)at_)));
    (before_ = (-1));
    for ((i_ = 0); (i_ < count_); )
    {
        (number_ = r8s((u32)((u32)numbers_ + (u32)(t1 = (u32)at_, (at_ = (u8)((s32)((u32)at_ + (u32)1))), (u8)t1))));
        w16s((u32)((u32)0x060367F0u + (u32)number_ * 160u), (u32)flags_);
        w16s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 2u), (u32)0);
        w16u(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 4u), (u32)kind_);
        w16s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 6u), (u32)0);
        w32s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 8u), (u32)r32s((u32)place_));
        w32s((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 8u) + 4u), (u32)r32s(((u32)place_ + 4u)));
        w32s((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 8u) + 8u), (u32)r32s(((u32)place_ + 8u)));
        (t3 = (u32)(t2 = (u32)w32s((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 20u) + 8u), (u32)0), w32s((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 20u) + 4u), t2)), w32s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 20u), t3));
        (t5 = (u32)(t4 = (u32)w16s((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 56u) + 4u), (u32)0), w16s((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 56u) + 2u), t4)), w16s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 56u), t5));
        (t7 = (u32)(t6 = (u32)w32s((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 32u) + 8u), (u32)0), w32s((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 32u) + 4u), t6)), w32s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 32u), t7));
        (t9 = (u32)(t8 = (u32)w32s((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 44u) + 8u), (u32)65536), w32s((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 44u) + 4u), t8)), w32s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 44u), t9));
        (t11 = (u32)(t10 = (u32)w16s((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 64u) + 4u), (u32)0), w16s((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 64u) + 2u), t10)), w16s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 64u), t11));
        w16u(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 62u), (u32)0);
        w8u(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 70u), (u32)r8s((u32)((u32)0x0602FCF0u + (u32)kind_)));
        w8s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 71u), (u32)first_);
        w8s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 72u), (u32)before_);
        w8s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 73u), (u32)r8s((u32)((u32)numbers_ + (u32)at_)));
        (t13 = (u32)(t12 = (u32)i_, (i_ = (s8)((s32)((u32)i_ + (u32)1))), (s8)t12), w8u(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 74u), t13));
        w8u(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 75u), (u32)0);
        w16s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 76u), (u32)0);
        w16u(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 80u), (u32)0);
        w16s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 82u), (u32)0);
        w16s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 84u), (u32)0);
        w32s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 88u), (u32)65535);
        w16s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 86u), (u32)0);
        w16s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 92u), (u32)argument_);
        (t16 = (u32)(t15 = (u32)(t14 = (u32)w16s((u32)((u32)((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 144u) + 6u), (u32)0), w16s((u32)((u32)((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 144u) + 4u), t14)), w16s((u32)((u32)((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 144u) + 2u), t15)), w16s((u32)((u32)((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 144u)), t16));
        (t19 = (u32)(t18 = (u32)(t17 = (u32)w16s((u32)((u32)((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 144u) + 14u), (u32)0), w16s((u32)((u32)((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 144u) + 12u), t17)), w16s((u32)((u32)((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 144u) + 10u), t18)), w16s((u32)((u32)((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 144u) + 8u), t19));
        (flags_ = (flags_ & 65533));
        (before_ = (s8)number_);
    }
    w8s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 73u), (u32)(-1));
    return last;
}

/* 0602A7DC */
u32 title_new_part_from(u32 a0, u32 a1, u32 a2, u32 a3)
{
    u8 part_count_ = 0, mode_ = 0;
    s32 value2_ = 0, free_part4_ = 0, result_ = 0;
    u16 amount_ = 0;
    s8 free_part2_ = 0, i_ = 0, free_part3_ = 0, value_ = 0;
    u32 t1, t2, t3;
    (part_count_ = (u8)a0);
    (value2_ = (s32)a1);
    (amount_ = (u16)a2);
    (mode_ = (u8)a3);
    if ((r8u((u32)((u32)((u32)0x0602FCF0u) + (u32)part_count_)) > r8u(0x06039038u)))
    {
        return (u32)(-1);
    }
    (free_part3_ = (s8)free_part3_);
    if ((!mode_))
    {
        (free_part3_ = 0);
    }
    else
    {
        (free_part3_ = (s8)((s32)((u32)r8u(0x06039038u) - (u32)r8u((u32)((u32)((u32)0x0602FCF0u) + (u32)part_count_)))));
    }
    (free_part2_ = r8s((u32)((u32)0x060367B0u + (u32)free_part3_)));
    (s32)title_fill_parts((u32)part_count_, (u32)value2_, (u32)((s16)amount_), (u32)0x060367B0u, (u32)((u8)free_part3_), (u32)((s8)r8u((u32)((u32)((u32)0x0602FCF0u) + (u32)part_count_))));
    (t1 = 0x06039038u, w8u(t1, (u32)((s32)((u32)r8u(t1) - (u32)r8u((u32)((u32)((u32)0x0602FCF0u) + (u32)part_count_))))));
    if ((!mode_))
    {
        if (r8u(0x06039038u))
        {
            (free_part3_ = (s8)((s32)r8u((u32)((u32)((u32)0x0602FCF0u) + (u32)part_count_))));
            for ((i_ = 0); (i_ < r8u(0x06039038u)); (t2 = (u32)i_, (i_ = (s8)((s32)((u32)i_ + (u32)1))), (s8)t2))
            {
                (free_part4_ = (s32)free_part3_);
                (t3 = (u32)free_part3_, (free_part3_ = (s8)((s32)((u32)free_part3_ + (u32)1))), (s8)t3);
                w8s((u32)((u32)0x060367B0u + (u32)i_), (u32)r8s((u32)((u32)0x060367B0u + (u32)free_part4_)));
            }
        }
    }
    (value_ = (s8)free_part2_);
    (result_ = (s32)value_);
    return (u32)result_;
    return 0;
}

/* 0602A89C */
u32 title_new_part(u32 a0, u32 a1, u32 a2, u32 a3)
{
    u8 kind_ = 0, the_end_ = 0;
    s32 position_ = 0;
    u16 argument_ = 0;
    (kind_ = (u8)a0);
    (position_ = (s32)a1);
    (argument_ = (u16)a2);
    (the_end_ = (u8)a3);
    (s32)title_new_part_from((u32)kind_, (u32)position_, (u32)argument_, (u32)the_end_);
    return 0;
}

/* 0602A8B8 */
u32 title_new_part_of(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4)
{
    u8 kind_ = 0, from_end_ = 0, count_ = 0;
    u32 place_ = 0;
    u16 argument_ = 0;
    s8 at_ = 0, first_ = 0, i_ = 0;
    u32 t1, t2, t3, t4;
    (kind_ = (u8)a0);
    (place_ = (u32)a1);
    (argument_ = (u16)a2);
    (from_end_ = (u8)a3);
    (count_ = (u8)a4);
    if ((count_ > r8u(0x06039038u)))
    {
        return (u32)(-1);
    }
    (at_ = 0);
    if (from_end_)
    {
        (at_ = (s8)((s32)((u32)r8u(0x06039038u) - (u32)count_)));
    }
    (first_ = r8s((u32)((u32)0x060367B0u + (u32)at_)));
    (s32)title_fill_parts((u32)kind_, (u32)place_, (u32)((s16)argument_), (u32)0x060367B0u, (u32)((u8)at_), (u32)((s8)count_));
    (t1 = 0x06039038u, w8u(t1, (u32)((s32)((u32)r8u(t1) - (u32)count_))));
    if (((!from_end_) && r8u(0x06039038u)))
    {
        (at_ = (s8)count_);
        for ((i_ = 0); (i_ < r8u(0x06039038u)); (t2 = (u32)i_, (i_ = (s8)((s32)((u32)i_ + (u32)1))), (s8)t2))
        {
            (t4 = (u32)r8s((u32)((u32)0x060367B0u + (u32)(t3 = (u32)at_, (at_ = (s8)((s32)((u32)at_ + (u32)1))), (s8)t3))), w8s((u32)((u32)0x060367B0u + (u32)i_), t4));
        }
    }
    return (u32)((s32)first_);
    return 0;
}

/* 0602A960 */
u32 title_draw_part(u32 a0)
{
    const u32 fp = guest_sp -= 72u;
    s8 number_ = 0;
    u32 models_ = 0, p_ = 0;
    s32 model_ = 0, shape_ = 0;
    (number_ = (s8)a0);
    while ((number_ >= 0))
    {
        if ((r16s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 76u)) >= 0))
        {
            library(0x0601EF32u, (1), (u32)((u32)0));
            if ((((s8)r16s((u32)((u32)0x060367F0u + (u32)number_ * 160u))) < 0))
            {
                w32s((u32)((u32)(fp + 0u)), (u32)((s32)((u32)r32s((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 96u) + 36u)) + (u32)r32s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 32u)))));
                w32s((u32)((u32)(fp + 0u) + 4u), (u32)((s32)((u32)r32s(((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 96u) + 36u) + 4u)) + (u32)r32s((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 32u) + 4u)))));
                w32s((u32)((u32)(fp + 0u) + 8u), (u32)((s32)((u32)r32s(((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 96u) + 36u) + 8u)) + (u32)r32s((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 32u) + 8u)))));
                w32s((u32)((u32)(fp + 0u) + 12u), (u32)r32s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 88u)));
                w16u((fp + 56u), (u32)((s32)((u32)r16u(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 78u)) + (u32)r16u(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 80u)))));
                w16u((fp + 58u), (u32)(((s32)((u32)(r16s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 82u)) & 4) << 6)) | 4224));
                w16u((fp + 60u), (u32)r16s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 84u)));
                w16u((fp + 62u), (u32)0);
                w16u((fp + 64u), (u32)((r16s((u32)((u32)0x060366D0u + (u32)((((u16)r16s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 82u))) >> 8) & 15) * 2u)) | ((s32)((u32)(r16s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 82u)) & 3) << 4))) | 2));
                switch ((r16s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 2u)) & 768))
                {
                    case 0:
                        (s32)draw_sprite_by(1, 1, (int)(-1), 0, 0x0602B80Eu, (u32)(fp + 0u), (u32)(fp + 56u), (u32)r16s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 86u)));
                        break;
                        ;
                    case 256:
                        w32s((u32)((u32)(fp + 0u) + 8u), (u32)((s32)library(0x0601E59Cu, (2), (u32)((u32)(fp + 0u)), (u32)((u32)(fp + 48u)))));
                        w32s((u32)((u32)(fp + 0u)), (u32)((s32)((u32)r32s((u32)((u32)(fp + 48u))) << 16)));
                        w32s((u32)((u32)(fp + 0u) + 4u), (u32)((s32)((u32)r32s((u32)((u32)(fp + 48u) + 4u)) << 16)));
                        draw_sprite_by(2, 8, (int)(-1), 0, 0x0602B70Cu, (u32)(fp + 0u), (u32)(fp + 56u), (u32)r16s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 86u)));
                        break;
                        ;
                    case 512:
                        w32s((u32)((u32)(fp + 0u) + 12u), (u32)((s32)(0u - (u32)r32s((u32)((u32)(fp + 0u) + 12u)))));
                        draw_sprite_by(3, 8, (int)(-1), 0, 0x0602B70Cu, (u32)(fp + 0u), (u32)(fp + 56u), (u32)r16s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 86u)));
                        break;
                        ;
                    case 768:
                        draw_sprite_by(4, 8, (int)(-1), 0, 0x0602B70Cu, (u32)(fp + 0u), (u32)(fp + 56u), (u32)r16s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 86u)));
                        break;
                        ;
                }
            }
            else
            {
                slMultiMatrix((u32)((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 96u));
                slTranslate((u32)r32s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 32u)), (u32)r32s((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 32u) + 4u)), (u32)r32s((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 32u) + 8u)));
                slScale((u32)r32s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 44u)), (u32)r32s((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 44u) + 4u)), (u32)r32s((((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 44u) + 8u)));
                (model_ = (s32)((u32)r16u(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 78u)) + (u32)r16u(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 80u))));
                (p_ = (u32)(0x6056000u + (u32)model_ * 4u));
                if ((r16s((u32)((u32)0x060367F0u + (u32)number_ * 160u)) & 2048))
                {
                    (shape_ = r32s((u32)(0x6056000u + (u32)model_ * 4u)));
                }
                else
                {
                    (shape_ = r32s((u32)p_));
                }
                (s32)(drawn_by(5, 0, (int)(-1), 0), slPutPolygonS((u32)shape_));
            }
        }
        (number_ = r8s(((u32)((u32)0x060367F0u + (u32)number_ * 160u) + 73u)));
    }
    guest_sp = fp + 72u;
    return 0;
}

/* 0602AB80 */
u32 title_draw_parts(void)
{
    s8 i_ = 0;
    u32 t1, t2;
    (s32)slPushMatrix();
    (s32)library(0x0602BA88u, (7), (u32)((u32)r16s((u32)((u32)0x06039020u))), (u32)((u32)r16s((u32)((u32)0x06039020u + 2u))), (u32)((u32)r16s((u32)((u32)0x06039020u + 4u))), (u32)((u32)r16s((u32)((u32)0x06039020u + 6u))), (u32)((u32)r16s(0x060FFC70u)), (u32)((u32)r16s((u32)((u32)0x06039020u + 8u))), (u32)((u32)r16s((u32)((u32)0x06039020u + 10u))));
    for ((i_ = 0); (i_ <= 63); (t1 = (u32)i_, (i_ = (s8)((s32)((u32)i_ + (u32)1))), (s8)t1))
    {
        if (((((r16s((u32)((u32)0x060367F0u + (u32)i_ * 160u)) & 1) && (r16s((u32)((u32)0x060367F0u + (u32)i_ * 160u)) & 2)) && (r16s((u32)((u32)0x060367F0u + (u32)i_ * 160u)) < 0)) && (!(r16s((u32)((u32)0x060367F0u + (u32)i_ * 160u)) & 2048))))
        {
            title_draw_part((u32)i_);
        }
    }
    (s32)library(0x0602BA88u, (7), (u32)((u32)r16s((u32)((u32)0x06039020u + 12u))), (u32)((u32)r16s((u32)((u32)0x06039020u + 14u))), (u32)((u32)r16s((u32)((u32)0x06039020u + 16u))), (u32)((u32)r16s((u32)((u32)0x06039020u + 18u))), (u32)((u32)r16s(0x060FFC70u)), (u32)((u32)r16s((u32)((u32)0x06039020u + 20u))), (u32)((u32)r16s((u32)((u32)0x06039020u + 22u))));
    for ((i_ = 0); (i_ <= 63); (t2 = (u32)i_, (i_ = (s8)((s32)((u32)i_ + (u32)1))), (s8)t2))
    {
        if (((((r16s((u32)((u32)0x060367F0u + (u32)i_ * 160u)) & 1) && (r16s((u32)((u32)0x060367F0u + (u32)i_ * 160u)) & 2)) && (r16s((u32)((u32)0x060367F0u + (u32)i_ * 160u)) < 0)) && (r16s((u32)((u32)0x060367F0u + (u32)i_ * 160u)) & 2048)))
        {
            title_draw_part((u32)i_);
        }
    }
    (s32)slPopMatrix();
    return 0;
}
