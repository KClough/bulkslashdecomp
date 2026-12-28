/* Made by port/tools/translate.py from match/: change that, not this. */
#include "game.h"
#include "english.h"
#include "ranking.h"
#include "main.h"

/* 06026000 */
u32 ranking_ranking_main(void)
{
    ranking_ranking_loop();
    return 0;
}

/* 06026018 */
u32 ranking_ranking_loop(void)
{
    w32s(0x060FFC3Cu, (u32)0x060B0000u);
    w8s(0x060FFC12u, (u32)1);
    (s32)main_sound_reset_requests();
    if ((!r16s(0x06023524u)))
    {
        if ((r16u(0x060234F0u) == 7))
        {
            (s32)ranking_show_result();
            if ((r16s(0x06039E04u) > 0))
            {
                (s32)ranking_name_entry();
                if ((r16s(0x06039E04u) > 0))
                {
                    (s32)ranking_show_ranking();
                }
            }
        }
        else
        {
            (s32)ranking_name_entry();
            if ((r16s(0x06039E04u) > 0))
            {
                (s32)ranking_show_ranking();
            }
        }
    }
    else
    {
        (s32)ranking_show_ranking();
    }
    if ((r16s(0x06039E04u) < 0))
    {
        w16s(0x06022518u, (u32)(-1));
        return 0u;
    }
    w16s(0x06022518u, (u32)0);
    return 0;
}

/* 060260C0 */
u32 ranking_init_ranking(void)
{
    u32 to_ = 0;
    s32 i_ = 0, picture_ = 0;
    u32 t1, t2, t3, t4, t5;
    library(0x0601D10Eu, (0));
    slSynch();
    (s32)ranking_clear_screens();
    (s32)library(0x0601CB68u, (1), (u32)((u32)2031616));
    slInitSynch();
    library(0x0601D038u, (1), (u32)((u32)24));
    (s32)slDynamicFrame((u32)1);
    library(0x0601D86Cu, (1), (u32)((u32)1));
    library(0x0601D4D4u, (2), (u32)((u32)16), (u32)((u32)0));
    library(0x0601D54Cu, (3), (u32)((u32)635699200), (u32)((u32)0), (u32)((u32)0));
    library(0x0601D5DCu, (1), (u32)((u32)1));
    library(0x0601D5E8u, (4), (u32)((u32)635666432), (u32)((u32)635666432), (u32)((u32)635666432), (u32)((u32)635666432));
    library(0x0601D4E0u, (2), (u32)((u32)0), (u32)((u32)0));
    library(0x0601D530u, (3), (u32)((u32)635518976), (u32)((u32)0), (u32)((u32)49152));
    library(0x0602A060u, (1), (u32)((u32)3));
    library(0x0602A06Cu, (4), (u32)((u32)635568128), (u32)((u32)635568128), (u32)((u32)635568128), (u32)((u32)635568128));
    library(0x0602A120u, (4), (u32)((u32)0), (u32)((u32)128), (u32)((u32)640), (u32)((u32)400));
    library(0x0602A13Cu, (2), (u32)((u32)0), (u32)((u32)3));
    library(0x0601D4ECu, (2), (u32)((u32)0), (u32)((u32)0));
    library(0x0601D538u, (3), (u32)((u32)635518976), (u32)((u32)0), (u32)((u32)49152));
    library(0x0602A148u, (1), (u32)((u32)1));
    library(0x0602A158u, (4), (u32)((u32)635551744), (u32)((u32)635551744), (u32)((u32)635551744), (u32)((u32)635551744));
    library(0x0602A208u, (1), (u32)((u32)0));
    library(0x0602A210u, (1), (u32)((u32)2));
    library(0x0602A220u, (1), (u32)((u32)2));
    library(0x0602A22Cu, (2), (u32)((u32)0), (u32)((u32)2));
    library(0x0602A238u, (2), (u32)((u32)0), (u32)((u32)2));
    library(0x0602A238u, (2), (u32)((u32)3), (u32)((u32)3));
    library(0x0602A238u, (2), (u32)((u32)1), (u32)((u32)1));
    library(0x0601D0F0u, (2), (u32)((u32)635961342), (u32)((u32)32768));
    (to_ = 0x25E20000u);
    for ((i_ = 0); (i_ <= 16383); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        w16s((u32)to_, (u32)2560);
        (t2 = (u32)to_, (to_ = ((u32)to_ + 2u)), (u32)t2);
    }
    (to_ = 0x25E1C000u);
    for ((i_ = 0); (i_ <= 8191); (t3 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t3))
    {
        w16s((u32)to_, (u32)2560);
        (t4 = (u32)to_, (to_ = ((u32)to_ + 2u)), (u32)t4);
    }
    (s32)main_start_color_fade((u32)1, (u32)0, (u32)4096, (u32)2048, (u32)0, (u32)0);
    (picture_ = (-1));
    if ((r8u(((u32)((u32)0x06021FD0u) + 5u)) <= 6))
    {
        for ((i_ = 0); (i_ <= 2); (t5 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t5))
        {
            if (r16s((u32)((u32)0x060235A0u + (u32)((s32)((u32)((s32)((u32)r8u(((u32)((u32)0x06021FD0u) + 5u)) * (u32)3)) + (u32)i_)) * 2u)))
            {
                (picture_ = i_);
            }
        }
    }
    if ((picture_ >= 0))
    {
        (s32)library(0x0601CB68u, (1), (u32)((u32)458752));
        slSynch();
        (s32)main_load_overlay((u32)0x060260B8u, (u32)(-1));
        main_read_section_again((u32)((s32)((u32)((s32)((u32)((s32)((u32)r8u(((u32)((u32)0x06021FD0u) + 5u)) * (u32)3)) + (u32)picture_)) * (u32)3)));
        main_read_section_again((u32)((s32)((u32)((s32)((u32)((s32)((u32)((s32)((u32)r8u(((u32)((u32)0x06021FD0u) + 5u)) * (u32)3)) + (u32)picture_)) * (u32)3)) + (u32)1)));
        main_read_section_again((u32)((s32)((u32)((s32)((u32)((s32)((u32)((s32)((u32)r8u(((u32)((u32)0x06021FD0u) + 5u)) * (u32)3)) + (u32)picture_)) * (u32)3)) + (u32)2)));
    }
    else
    {
        (s32)library(0x0601CB68u, (1), (u32)((u32)458752));
        slSynch();
        (s32)main_load_overlay((u32)0x060260B8u, (u32)(-1));
        main_read_section_again((u32)63);
        main_read_section_again((u32)64);
        main_read_section_again((u32)65);
    }
    (s32)main_close_stage();
    (s32)main_start_color_fade((u32)1, (u32)3072, (u32)4608, (u32)256, (u32)0, (u32)0);
    (s32)main_color_fade_task();
    (s32)main_send_palettes();
    w32s(0x060FFD30u, (u32)w32s(0x060FFD34u, (u32)w32s(0x060FFD40u, (u32)w32s(0x060FFD44u, (u32)0))));
    w16u(0x060FFD50u, (u32)w16s(0x060FFD52u, (u32)w16s(0x060FFD54u, (u32)w16s(0x060FFD56u, (u32)0))));
    w32s(0x060FFD40u, (u32)(-4194304));
    w32s(0x060FFD44u, (u32)20971520);
    w16u(0x060FFD50u, (u32)65472);
    ranking_draw_ranking();
    if ((r16s(0x06023438u) >= 0))
    {
        (s32)main_start_color_fade((u32)4, (u32)33, (u32)4129, (u32)15, (u32)65535, (u32)12);
        (s32)main_start_color_fade((u32)4, (u32)49, (u32)4145, (u32)15, (u32)65535, (u32)12);
    }
    w16s(0x06014F7Cu, (u32)448);
    w16s(0x06014F7Eu, (u32)64);
    w16s(0x06039E04u, (u32)0);
    w16s(0x060375B0u, (u32)720);
    (s32)library(0x0601CB68u, (1), (u32)((u32)7));
    return 0;
}

/* 06026498 */
u32 ranking_draw_ranking_digit(u32 a0, u32 a1, u32 a2)
{
    s32 digit_ = 0, value_ = 0;
    u32 where_ = 0;
    u16 color_ = 0;
    (digit_ = (s32)a0);
    (where_ = (u32)a1);
    (color_ = (u16)a2);
    (value_ = (((s32)((u32)((s32)((u32)(((s32)((u32)digit_ + (u32)1)) >> 3) * (u32)48)) + (u32)((s32)((u32)(((s32)((u32)digit_ + (u32)1)) & 7) * (u32)2)))) | (color_ | 2560)));
    w16s((u32)where_, (u32)value_);
    w16s((u32)((u32)where_ + 2u), (u32)((s32)((u32)value_ + (u32)1)));
    w16s((u32)((u32)where_ + 128u), (u32)((s32)((u32)value_ + (u32)16)));
    w16s((u32)((u32)where_ + 130u), (u32)((s32)((u32)value_ + (u32)17)));
    w16s((u32)((u32)where_ + 256u), (u32)((s32)((u32)value_ + (u32)32)));
    w16s((u32)((u32)where_ + 258u), (u32)((s32)((u32)value_ + (u32)33)));
    return 0;
}

/* 060264F8 */
u32 ranking_draw_ranking_letter(u32 a0, u32 a1, u32 a2)
{
    s32 letter_ = 0, value_ = 0;
    u32 where_ = 0;
    u16 color_ = 0;
    (letter_ = (s32)a0);
    (where_ = (u32)a1);
    (color_ = (u16)a2);
    (value_ = (((s32)((u32)((s32)((u32)((s32)((u32)(((s32)((u32)letter_ - (u32)65)) >> 3) * (u32)48)) + (u32)((s32)((u32)(((s32)((u32)letter_ - (u32)65)) & 7) * (u32)2)))) + (u32)96)) | (color_ | 2560)));
    w16s((u32)where_, (u32)value_);
    w16s((u32)((u32)where_ + 2u), (u32)((s32)((u32)value_ + (u32)1)));
    w16s((u32)((u32)where_ + 128u), (u32)((s32)((u32)value_ + (u32)16)));
    w16s((u32)((u32)where_ + 130u), (u32)((s32)((u32)value_ + (u32)17)));
    w16s((u32)((u32)where_ + 256u), (u32)((s32)((u32)value_ + (u32)32)));
    w16s((u32)((u32)where_ + 258u), (u32)((s32)((u32)value_ + (u32)33)));
    return 0;
}

/* 06026558 */
u32 ranking_draw_ranking_text(u32 a0, u32 a1, u32 a2)
{
    u32 text_ = 0;
    s32 where_ = 0;
    u16 color_ = 0;
    s8 value_ = 0;
    u32 t1;
    (text_ = (u32)a0);
    (where_ = (s32)a1);
    (color_ = (u16)a2);
    while (r8s((u32)text_))
    {
        (value_ = r8s((u32)text_));
        (t1 = (u32)text_, (text_ = ((u32)text_ + 1u)), (u32)t1);
        if ((value_ != 32))
        {
            ranking_draw_ranking_letter((u32)value_, (u32)where_, (u32)color_);
        }
        (where_ = (s32)((u32)where_ + (u32)4));
    }
    return 0;
}

/* 060265A4 */
u32 ranking_draw_ranking_line(u32 a0, u32 a1, u32 a2)
{
    const u32 fp = guest_sp -= 48u;
    s8 place_ = 0;
    u32 to_ = 0, score_ = 0;
    u16 color_ = 0;
    s32 i_ = 0, digit_ = 0, shown_ = 0;
    u32 t1, t2;
    (place_ = (s8)a0);
    (to_ = (u32)a1);
    (color_ = (u16)a2);
    zero(fp + 0u, 28u);
    w32s((fp + 0u), (u32)10000000);
    w32s((fp + 4u), (u32)1000000);
    w32s((fp + 8u), (u32)100000);
    w32s((fp + 12u), (u32)10000);
    w32s((fp + 16u), (u32)1000);
    w32s((fp + 20u), (u32)100);
    w32s((fp + 24u), (u32)10);
    zero(fp + 28u, 16u);
    w16s((fp + 28u), (u32)336);
    w16s((fp + 30u), (u32)339);
    w16s((fp + 32u), (u32)342);
    w16s((fp + 34u), (u32)345);
    w16s((fp + 36u), (u32)348);
    w16s((fp + 38u), (u32)384);
    w16s((fp + 40u), (u32)387);
    w16s((fp + 42u), (u32)390);
    if ((place_ > 8))
    {
        ranking_draw_ranking_digit((u32)(((s32)((u32)place_ + (u32)1)) / 10), (u32)to_, (u32)((u16)((s32)((u32)color_ + (u32)4096))));
        (to_ = ((u32)to_ + 4u));
        ranking_draw_ranking_digit((u32)(((s32)((u32)place_ + (u32)1)) % 10), (u32)to_, (u32)((u16)((s32)((u32)color_ + (u32)4096))));
        (to_ = ((u32)to_ + 12u));
    }
    else
    {
        (to_ = ((u32)to_ + 4u));
        ranking_draw_ranking_digit((u32)((s32)((u32)place_ + (u32)1)), (u32)to_, (u32)((u16)((s32)((u32)color_ + (u32)4096))));
        (to_ = ((u32)to_ + 12u));
    }
    (score_ = (u32)r32s((u32)((u32)0x06021FD0u + (u32)place_ * 12u)));
    (shown_ = 0);
    for ((i_ = 0); (i_ <= 6); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        (digit_ = (s32)divu((u32)score_, (u32)r32s((u32)((u32)(fp + 0u) + (u32)i_ * 4u))));
        if ((digit_ && (!shown_)))
        {
            (shown_ = 1);
        }
        if (shown_)
        {
            ranking_draw_ranking_digit((u32)digit_, (u32)to_, (u32)color_);
        }
        (score_ = (((u32)score_) - ((u32)((s32)((u32)digit_ * (u32)r32s((u32)((u32)(fp + 0u) + (u32)i_ * 4u)))))));
        (to_ = ((u32)to_ + 4u));
    }
    ranking_draw_ranking_digit((u32)score_, (u32)to_, (u32)color_);
    (to_ = ((u32)to_ + 4u));
    ranking_draw_ranking_digit((u32)0, (u32)to_, (u32)color_);
    (to_ = ((u32)to_ + 10u));
    if ((r8u(((u32)((u32)0x06021FD0u + (u32)place_ * 12u) + 4u)) <= 6))
    {
        (to_ = ((u32)to_ + 4u));
        ranking_draw_ranking_digit((u32)((s32)((u32)r8u(((u32)((u32)0x06021FD0u + (u32)place_ * 12u) + 4u)) + (u32)1)), (u32)to_, (u32)((u16)((s32)((u32)color_ + (u32)4096))));
        (to_ = ((u32)to_ + 20u));
    }
    else
    {
        ranking_draw_ranking_text((u32)0x060265A0u, (u32)to_, (u32)color_);
        (to_ = ((u32)to_ + 24u));
    }
    (digit_ = (s32)((u16)(r16s((u32)((u32)(fp + 28u) + (u32)r8u(((u32)((u32)0x06021FD0u + (u32)place_ * 12u) + 5u)) * 2u)) | 18944)));
    w16u((u32)((u32)to_), (u32)digit_);
    w16u((u32)((u32)to_ + 2u), (u32)((s32)((u32)digit_ + (u32)1)));
    w16u((u32)((u32)to_ + 4u), (u32)((s32)((u32)digit_ + (u32)2)));
    w16u((u32)((u32)to_ + 128u), (u32)((s32)((u32)digit_ + (u32)16)));
    w16u((u32)((u32)to_ + 130u), (u32)((s32)((u32)digit_ + (u32)17)));
    w16u((u32)((u32)to_ + 132u), (u32)((s32)((u32)digit_ + (u32)18)));
    w16u((u32)((u32)to_ + 256u), (u32)((s32)((u32)digit_ + (u32)32)));
    w16u((u32)((u32)to_ + 258u), (u32)((s32)((u32)digit_ + (u32)33)));
    w16u((u32)((u32)to_ + 260u), (u32)((s32)((u32)digit_ + (u32)34)));
    (to_ = ((u32)to_ + 16u));
    for ((i_ = 0); (i_ <= 2); (t2 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t2))
    {
        if ((!r8u((u32)((u32)((u32)((u32)0x06021FD0u + (u32)place_ * 12u) + 6u) + (u32)i_))))
        {
            break;
        }
        ranking_draw_ranking_letter((u32)r8u((u32)((u32)((u32)((u32)0x06021FD0u + (u32)place_ * 12u) + 6u) + (u32)i_)), (u32)to_, (u32)color_);
        (to_ = ((u32)to_ + 4u));
    }
    guest_sp = fp + 48u;
    return 0;
}

/* 0602684C */
u32 ranking_draw_ranking(void)
{
    const u32 fp = guest_sp -= 56u;
    s32 i_ = 0, value_ = 0;
    u32 t1;
    zero(fp + 0u, 18u);
    w8u(fp + 0u, 84u);
    w8u(fp + 1u, 72u);
    w8u(fp + 2u, 69u);
    w8u(fp + 3u, 32u);
    w8u(fp + 4u, 66u);
    w8u(fp + 5u, 69u);
    w8u(fp + 6u, 83u);
    w8u(fp + 7u, 84u);
    w8u(fp + 8u, 32u);
    w8u(fp + 9u, 83u);
    w8u(fp + 10u, 76u);
    w8u(fp + 11u, 65u);
    w8u(fp + 12u, 83u);
    w8u(fp + 13u, 72u);
    w8u(fp + 14u, 69u);
    w8u(fp + 15u, 82u);
    w8u(fp + 16u, 83u);
    zero(fp + 20u, 30u);
    w8u(fp + 20u, 82u);
    w8u(fp + 21u, 65u);
    w8u(fp + 22u, 78u);
    w8u(fp + 23u, 75u);
    w8u(fp + 24u, 32u);
    w8u(fp + 25u, 32u);
    w8u(fp + 26u, 83u);
    w8u(fp + 27u, 67u);
    w8u(fp + 28u, 79u);
    w8u(fp + 29u, 82u);
    w8u(fp + 30u, 69u);
    w8u(fp + 31u, 32u);
    w8u(fp + 32u, 32u);
    w8u(fp + 33u, 32u);
    w8u(fp + 34u, 83u);
    w8u(fp + 35u, 84u);
    w8u(fp + 36u, 65u);
    w8u(fp + 37u, 71u);
    w8u(fp + 38u, 69u);
    w8u(fp + 39u, 32u);
    w8u(fp + 40u, 77u);
    w8u(fp + 41u, 73u);
    w8u(fp + 42u, 83u);
    w8u(fp + 43u, 83u);
    w8u(fp + 44u, 32u);
    w8u(fp + 45u, 78u);
    w8u(fp + 46u, 65u);
    w8u(fp + 47u, 77u);
    w8u(fp + 48u, 69u);
    ranking_draw_ranking_text((u32)(fp + 0u), (u32)635552288, (u32)4096);
    ranking_draw_ranking_text((u32)(fp + 20u), (u32)635553032, (u32)0);
    for ((i_ = 0); (i_ <= 9); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        if ((r16s(0x06023438u) >= 0))
        {
            if ((r16s(0x06023438u) == i_))
            {
                (value_ = 8192);
            }
            else
            {
                (value_ = 0);
            }
        }
        else
        {
            (value_ = 0);
        }
        ranking_draw_ranking_line((u32)((s8)i_), (u32)((s32)((u32)((s32)((u32)i_ * (u32)640)) + (u32)635568138)), (u32)value_);
    }
    guest_sp = fp + 56u;
    return 0;
}

/* 060268E8 */
u32 ranking_ranking_step(void)
{
    const u32 fp = guest_sp -= 40u;
    u32 t1, t2, t3, t4, t5;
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
    if (r16s(0x06014F7Eu))
    {
        if ((!(t1 = 0x06014F7Eu, w16s(t1, (u32)((s32)((u32)r16s(t1) - (u32)1))))))
        {
            (s32)main_start_color_offset_fade((u32)0, (u32)1, (u32)16, (u32)(fp + 12u), (u32)(fp + 24u));
        }
    }
    else
    {
        (s32)ranking_read_menu_pad();
        if ((!(r16s(0x06039E02u) & 2048)))
        {
            w16s(0x06039E04u, (u32)(-1));
        }
    }
    if (r16s(0x06014F7Cu))
    {
        (t3 = 0x060FFD44u, w32s(t3, (u32)((s32)((u32)r32s(t3) - (u32)65536))));
        (t4 = 0x06014F7Cu, t5 = (u32)r16s(t4), w16s(t4, (u32)((s32)((u32)((s16)t5) - (u32)1))), (s16)t5);
    }
    guest_sp = fp + 40u;
    return 0;
}

/* 06026994 */
u32 ranking_end_ranking(void)
{
    s32 i_ = 0;
    u32 t1;
    (i_ = 0);
    do
    {
        (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1);
        (s32)ranking_menu_frame();
    }
    while ((i_ <= 31));
    w16s(0x06023438u, (u32)(-1));
    w16s(0x060FFD90u, (u32)0);
    return 0;
}

/* 060269D4 */
u32 ranking_show_ranking(void)
{
    const u32 fp = guest_sp -= 40u;
    u32 last = 0;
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
    if (r16s(0x06023524u))
    {
        goto L_6026A34_;
    }
    (s32)(last = main_backup_init());
    last = slSynch();
    last = slSynch();
    last = slSynch();
    last = slSynch();
    if ((s32)main_save_game())
    {
        (s32)(last = ranking_save_failed());
        if ((r16s(0x06039E04u) >= 0))
        {
            L_6026A34_:
            last = ranking_init_ranking();
            (s32)(last = main_start_color_offset_fade((u32)0, (u32)7, (u32)16, (u32)(fp + 0u), (u32)(fp + 12u)));
            last = slSynch();
            last = library(0x0601D104u, (0));
            last = slSynch();
            while ((!r16s(0x06039E04u)))
            {
                last = ranking_ranking_step();
                if ((!(t1 = 0x060375B0u, w16s(t1, (u32)((s32)((u32)r16s(t1) - (u32)1))))))
                {
                    w16s(0x06039E04u, (u32)1);
                }
                (s32)(last = ranking_menu_frame());
                if ((s32)main_soft_reset_asked())
                {
                    w16s(0x06039E04u, (u32)(-1));
                }
            }
            (s32)(last = main_start_color_offset_fade((u32)0, (u32)7, (u32)16, (u32)(fp + 12u), (u32)(fp + 0u)));
            last = ranking_end_ranking();
        }
    }
    else
    {
        goto L_6026A34_;
    }
    guest_sp = fp + 40u;
    return last;
}

/* 06026B04 */
u32 ranking_init_name_entry(void)
{
    const u32 fp = guest_sp -= 16u;
    library(0x0601D10Eu, (0));
    slSynch();
    (s32)ranking_clear_screens();
    library(0x0601D038u, (1), (u32)((u32)0));
    (s32)slDynamicFrame((u32)1);
    library(0x0601D86Cu, (1), (u32)((u32)3));
    library(0x0601D4D4u, (2), (u32)((u32)16), (u32)((u32)0));
    library(0x0601D54Cu, (3), (u32)((u32)0x25E00000u), (u32)((u32)512), (u32)((u32)49152));
    library(0x0601D5E8u, (4), (u32)((u32)635510784), (u32)((u32)635510784), (u32)((u32)635510784), (u32)((u32)635510784));
    library(0x0601D5DCu, (1), (u32)((u32)0));
    library(0x0602A208u, (1), (u32)((u32)0));
    library(0x0602A238u, (2), (u32)((u32)1), (u32)((u32)1));
    library(0x0602A238u, (2), (u32)((u32)(-7)), (u32)((u32)2));
    library(0x0602A244u, (1), (u32)((u32)2));
    library(0x0602A250u, (1), (u32)((u32)1));
    library(0x0601D0F0u, (2), (u32)((u32)635961342), (u32)((u32)32768));
    library(0x0602A264u, (1), (u32)((u32)16384));
    (s32)main_start_color_fade((u32)1, (u32)0, (u32)4096, (u32)2048, (u32)0, (u32)0);
    (s32)main_color_fade_task();
    (s32)main_send_palettes();
    w32s(0x060FFD30u, (u32)w32s(0x060FFD34u, (u32)w32s(0x060FFD40u, (u32)w32s(0x060FFD44u, (u32)0))));
    w16s(0x060FFD50u, (u32)w16s(0x060FFD52u, (u32)w16s(0x060FFD54u, (u32)w16s(0x060FFD56u, (u32)0))));
    w16s(0x06014F7Eu, (u32)0);
    w16s(0x06014F80u, (u32)0);
    w16s((u32)((u32)((u32)((u32)0x06014F82u))), (u32)0);
    w16s((u32)((u32)((u32)((u32)0x06014F82u + 2u))), (u32)0);
    w16s(0x06014F86u, (u32)0);
    w16s(0x06014F88u, (u32)0);
    ranking_new_part((u32)8, (u32)(fp + 0u), (u32)0, (u32)0);
    ranking_new_part((u32)10, (u32)(fp + 0u), (u32)0, (u32)0);
    ranking_new_part((u32)9, (u32)(fp + 0u), (u32)0, (u32)0);
    w16s(0x06039E04u, (u32)0);
    w16s(0x060375B0u, (u32)3600);
    if ((r16s(0x0602343Eu) >= 0))
    {
        (s32)main_voice_open((u32)0x06026AF8u);
        (s32)main_voice_play((u32)((s32)((u32)((s32)((u32)r16s(0x0602343Eu) * (u32)8)) + (u32)2)), (u32)0);
    }
    (s32)library(0x0601CB68u, (1), (u32)((u32)65));
    guest_sp = fp + 16u;
    return 0;
}

/* 06026CF8 */
u32 ranking_find_place(u32 a0)
{
    s32 score2_ = 0, result_ = 0, i_ = 0;
    u32 t1;
    (score2_ = (s32)a0);
    (result_ = (-1));
    for ((i_ = 0); (i_ <= 9); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        if ((((u32)((u32)r32s((u32)((u32)0x06021FD0u + (u32)i_ * 12u)))) <= ((u32)score2_)))
        {
            (result_ = i_);
        }
        else
        {
            continue;
        }
        break;
    }
    return (u32)result_;
    return 0;
}

/* 06026D2C */
u32 ranking_add_to_ranking(u32 a0, u32 a1, u32 a2)
{
    u16 place_ = 0;
    s32 score_ = 0, i_ = 0;
    u32 name_ = 0;
    u32 t1;
    (place_ = (u16)a0);
    (score_ = (s32)a1);
    (name_ = (u32)a2);
    for ((i_ = 9); (i_ > place_); (t1 = (u32)i_, (i_ = (s32)((u32)i_ - (u32)1)), (s32)t1))
    {
        w32s((u32)((u32)0x06021FD0u + (u32)i_ * 12u), (u32)r32s((u32)((u32)0x06021FD0u + (u32)((s32)((u32)i_ - (u32)1)) * 12u)));
        w8s(((u32)((u32)0x06021FD0u + (u32)i_ * 12u) + 4u), (u32)r8s(((u32)((u32)0x06021FD0u + (u32)((s32)((u32)i_ - (u32)1)) * 12u) + 4u)));
        w8s(((u32)((u32)0x06021FD0u + (u32)i_ * 12u) + 5u), (u32)r8s(((u32)((u32)0x06021FD0u + (u32)((s32)((u32)i_ - (u32)1)) * 12u) + 5u)));
        w8s((u32)((u32)((u32)((u32)0x06021FD0u + (u32)i_ * 12u) + 6u)), (u32)r8s((u32)((u32)((u32)((u32)0x06021FD0u + (u32)((s32)((u32)i_ - (u32)1)) * 12u) + 6u))));
        w8s((u32)((u32)((u32)((u32)0x06021FD0u + (u32)i_ * 12u) + 6u) + 1u), (u32)r8s((u32)((u32)((u32)((u32)0x06021FD0u + (u32)((s32)((u32)i_ - (u32)1)) * 12u) + 6u) + 1u)));
        w8s((u32)((u32)((u32)((u32)0x06021FD0u + (u32)i_ * 12u) + 6u) + 2u), (u32)r8s((u32)((u32)((u32)((u32)0x06021FD0u + (u32)((s32)((u32)i_ - (u32)1)) * 12u) + 6u) + 2u)));
        w8s((u32)((u32)((u32)((u32)0x06021FD0u + (u32)i_ * 12u) + 6u) + 3u), (u32)r8s((u32)((u32)((u32)((u32)0x06021FD0u + (u32)((s32)((u32)i_ - (u32)1)) * 12u) + 6u) + 3u)));
    }
    w32s((u32)((u32)0x06021FD0u + (u32)i_ * 12u), (u32)score_);
    if ((r16u(0x060234F0u) <= 6))
    {
        w8s(((u32)((u32)0x06021FD0u + (u32)i_ * 12u) + 4u), (u32)r8s(0x06022513u));
    }
    else
    {
        w8s(((u32)((u32)0x06021FD0u + (u32)i_ * 12u) + 4u), (u32)7);
    }
    if ((r16s(0x0602343Eu) >= 0))
    {
        w8s(((u32)((u32)0x06021FD0u + (u32)i_ * 12u) + 5u), (u32)r16s(0x0602343Eu));
    }
    else
    {
        w8s(((u32)((u32)0x06021FD0u + (u32)i_ * 12u) + 5u), (u32)7);
    }
    w8s((u32)((u32)((u32)((u32)0x06021FD0u + (u32)i_ * 12u) + 6u)), (u32)r8s((u32)((u32)name_)));
    w8s((u32)((u32)((u32)((u32)0x06021FD0u + (u32)i_ * 12u) + 6u) + 1u), (u32)r8s((u32)((u32)name_ + 1u)));
    w8s((u32)((u32)((u32)((u32)0x06021FD0u + (u32)i_ * 12u) + 6u) + 2u), (u32)r8s((u32)((u32)name_ + 2u)));
    w8s((u32)((u32)((u32)((u32)0x06021FD0u + (u32)i_ * 12u) + 6u) + 3u), (u32)0);
    return 0;
}

/* 06026E54 */
u32 ranking_check_name(u32 a0)
{
    const u32 fp = guest_sp -= 32u;
    u32 name_ = 0;
    s32 found_ = 0, i_ = 0, j_ = 0, differs_ = 0;
    u32 t1, t2, t3;
    (name_ = (u32)a0);
    zero(fp + 0u, 16u);
    w8s((fp + 0u), (u32)0);
    w8s((fp + 1u), (u32)0);
    w8s((fp + 2u), (u32)0);
    w8s((fp + 3u), (u32)0);
    w8s((fp + 4u), (u32)65);
    w8s((fp + 5u), (u32)65);
    w8s((fp + 6u), (u32)65);
    w8s((fp + 7u), (u32)0);
    w8s((fp + 8u), (u32)83);
    w8s((fp + 9u), (u32)69);
    w8s((fp + 10u), (u32)88);
    w8s((fp + 11u), (u32)0);
    w8s((fp + 12u), (u32)65);
    w8s((fp + 13u), (u32)72);
    w8s((fp + 14u), (u32)79);
    w8s((fp + 15u), (u32)0);
    zero(fp + 16u, 16u);
    w8s((fp + 16u), (u32)67);
    w8s((fp + 17u), (u32)65);
    w8s((fp + 18u), (u32)80);
    w8s((fp + 19u), (u32)0);
    w8s((fp + 20u), (u32)67);
    w8s((fp + 21u), (u32)65);
    w8s((fp + 22u), (u32)80);
    w8s((fp + 23u), (u32)0);
    w8s((fp + 24u), (u32)83);
    w8s((fp + 25u), (u32)79);
    w8s((fp + 26u), (u32)88);
    w8s((fp + 27u), (u32)0);
    w8s((fp + 28u), (u32)89);
    w8s((fp + 29u), (u32)79);
    w8s((fp + 30u), (u32)85);
    w8s((fp + 31u), (u32)0);
    (found_ = (-1));
    for ((i_ = 0); (i_ <= 3); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        (differs_ = 0);
        for ((j_ = 0); (j_ <= 2); (t2 = (u32)j_, (j_ = (s32)((u32)j_ + (u32)1)), (s32)t2))
        {
            if ((r8s((u32)((u32)name_ + (u32)j_)) != r8s((u32)((u32)((u32)((u32)(fp + 0u) + (u32)i_ * 4u)) + (u32)j_))))
            {
                (differs_ = 1);
            }
        }
        if ((!differs_))
        {
            for ((j_ = 0); (j_ <= 2); (t3 = (u32)j_, (j_ = (s32)((u32)j_ + (u32)1)), (s32)t3))
            {
                w8s((u32)((u32)name_ + (u32)j_), (u32)r8s((u32)((u32)((u32)((u32)(fp + 16u) + (u32)i_ * 4u)) + (u32)j_)));
            }
            (found_ = i_);
            break;
        }
    }
    if ((r16s(0x0602343Eu) >= 0))
    {
        if ((found_ < 0))
        {
            (s32)main_voice_play((u32)((s32)((u32)((s32)((u32)r16s(0x0602343Eu) * (u32)8)) + (u32)3)), (u32)0);
        }
        else
        {
            if ((found_ > 1))
            {
                (s32)main_voice_play((u32)((s32)((u32)((s32)((u32)r16s(0x0602343Eu) * (u32)8)) + (u32)4)), (u32)0);
            }
            else
            {
                (s32)main_voice_play((u32)((s32)((u32)((s32)((u32)r16s(0x0602343Eu) * (u32)8)) + (u32)5)), (u32)0);
            }
        }
    }
    guest_sp = fp + 32u;
    return 0;
}

/* 06026FC4 */
u32 ranking_name_entry_step(void)
{
    u32 name_ = 0;
    u16 pad_ = 0;
    u32 t1, t2, t3, t4, t5, t6;
    (name_ = 0x06014F82u);
    if ((!(r16s(0x06039E00u) & 1)))
    {
        (pad_ = (u16)((s32)ranking_read_menu_pad()));
        w16s(0x06014F88u, (u32)0);
        if ((!((pad_ >> 14) & 1)))
        {
            w16s(0x06014F88u, (u32)(-1));
        }
        if ((!(pad_ >> 15)))
        {
            w16s(0x06014F88u, (u32)1);
        }
        if (((1536 != (r16s(0x06039E02u) & 1536)) && (!r16s(0x06014F86u))))
        {
            switch (r16s(0x06014F80u))
            {
                case 38:
                    if (r16s(0x06014F7Eu))
                    {
                        (t1 = 0x06014F7Eu, t2 = (u32)r16s(t1), w16s(t1, (u32)((s32)((u32)((s16)t2) - (u32)1))), (s16)t2);
                        w16s(0x06014F80u, (u32)((s32)((u32)r8u((u32)((u32)name_ + (u32)r16s(0x06014F7Eu))) - (u32)65)));
                        w8u((u32)((u32)name_ + (u32)r16s(0x06014F7Eu)), (u32)0);
                    }
                    break;
                    ;
                case 39:
                    w8u((u32)((u32)name_ + (u32)r16s(0x06014F7Eu)), (u32)0);
                    ranking_check_name((u32)name_);
                    (s32)ranking_add_to_ranking((u32)((u16)r16s(0x06014F7Cu)), (u32)r32s(0x060235E0u), (u32)name_);
                    w16s(0x06039E04u, (u32)1);
                    break;
                    ;
                default:
                    w8u((u32)((u32)name_ + (u32)r16s(0x06014F7Eu)), (u32)((s32)((u32)r16s(0x06014F80u) + (u32)65)));
                    (t3 = 0x06014F7Eu, t4 = (u32)r16s(t3), w16s(t3, (u32)((s32)((u32)((s16)t4) + (u32)1))), (s16)t4);
                    if ((r16s(0x06014F7Eu) == 3))
                    {
                        w16s(0x06014F80u, (u32)39);
                    }
                    break;
                    ;
            }
            (s32)(effect_asked((u32)1, 0u), main_sound_play((u32)1));
        }
        if ((!(t5 = 0x060375B0u, w16s(t5, (u32)((s32)((u32)r16s(t5) - (u32)1))))))
        {
            ranking_check_name((u32)name_);
            (s32)ranking_add_to_ranking((u32)((u16)r16s(0x06014F7Cu)), (u32)r32s(0x060235E0u), (u32)name_);
            w16s(0x06039E04u, (u32)1);
        }
    }
    return 0;
}

/* 06027114 */
u32 ranking_end_name_entry(void)
{
    s32 i_ = 0;
    u32 t1;
    if ((r16s(0x0602343Eu) >= 0))
    {
        for (; ; )
        {
            if ((!((s32)main_voice_frames_left())))
            {
                break;
            }
            (s32)ranking_menu_frame();
        }
        (s32)main_voice_close();
    }
    (i_ = 0);
    do
    {
        (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1);
        (s32)ranking_menu_frame();
    }
    while ((i_ <= 31));
    w32s(0x060235E0u, (u32)0);
    w16s(0x0602343Eu, (u32)(-1));
    w16s(0x06023438u, (u32)r16s((u32)((u32)0x06014F7Cu)));
    return 0;
}

/* 06027190 */
u32 ranking_name_entry(void)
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
    if ((w16s(0x06014F7Cu, (u32)((s32)ranking_find_place((u32)r32s(0x060235E0u)))) < 0))
    {
        w16s(0x06023438u, (u32)(-1));
    }
    else
    {
        ranking_init_name_entry();
        (s32)main_start_color_offset_fade((u32)0, (u32)65, (u32)16, (u32)(fp + 0u), (u32)(fp + 12u));
        slSynch();
        library(0x0601D104u, (0));
        slSynch();
        while ((!r16s(0x06039E04u)))
        {
            if ((r16s(0x06039E00u) > 16))
            {
                ranking_name_entry_step();
            }
            (s32)ranking_menu_frame();
            if ((s32)main_soft_reset_asked())
            {
                w16s(0x06039E04u, (u32)(-1));
            }
        }
        (s32)main_start_color_offset_fade((u32)0, (u32)65, (u32)16, (u32)(fp + 12u), (u32)(fp + 0u));
        ranking_end_name_entry();
    }
    guest_sp = fp + 40u;
    return 0;
}

/* 06027294 */
u32 ranking_init_prize(void)
{
    s32 picture_ = 0;
    library(0x0601D10Eu, (0));
    slSynch();
    (s32)ranking_clear_screens();
    library(0x0601D038u, (1), (u32)((u32)24));
    (s32)slDynamicFrame((u32)1);
    library(0x0601D86Cu, (1), (u32)((u32)1));
    library(0x0601D4D4u, (2), (u32)((u32)16), (u32)((u32)0));
    library(0x0601D54Cu, (3), (u32)((u32)635699200), (u32)((u32)0), (u32)((u32)0));
    library(0x0601D5DCu, (1), (u32)((u32)1));
    library(0x0601D5E8u, (4), (u32)((u32)635666432), (u32)((u32)635666432), (u32)((u32)635666432), (u32)((u32)635666432));
    library(0x0602A208u, (1), (u32)((u32)0));
    library(0x0602A2D0u, (1), (u32)((u32)1));
    library(0x0602A2DCu, (2), (u32)((u32)16), (u32)((u32)16));
    library(0x0601D0F0u, (2), (u32)((u32)635961342), (u32)((u32)32768));
    (picture_ = (s32)(((u32)(((u32)((u32)r32s(0x060235E0u))) / (u32)100000)) - ((u32)1)));
    if ((picture_ > 2))
    {
        (picture_ = 2);
    }
    if ((r16s(0x0602343Eu) >= 0))
    {
        (s32)library(0x0601CB68u, (1), (u32)((u32)65536));
        slSynch();
        (s32)main_load_overlay((u32)0x0602728Cu, (u32)(-1));
        main_read_section_again((u32)((s32)((u32)((s32)((u32)((s32)((u32)r16s(0x0602343Eu) * (u32)3)) + (u32)picture_)) * (u32)3)));
        main_read_section_again((u32)((s32)((u32)((s32)((u32)((s32)((u32)((s32)((u32)r16s(0x0602343Eu) * (u32)3)) + (u32)picture_)) * (u32)3)) + (u32)1)));
        main_read_section_again((u32)((s32)((u32)((s32)((u32)((s32)((u32)((s32)((u32)r16s(0x0602343Eu) * (u32)3)) + (u32)picture_)) * (u32)3)) + (u32)2)));
        (s32)main_close_stage();
        w16s((u32)((u32)0x060235A0u + (u32)((s32)((u32)((s32)((u32)r16s(0x0602343Eu) * (u32)3)) + (u32)picture_)) * 2u), (u32)1);
    }
    else
    {
        (s32)library(0x0601CB68u, (1), (u32)((u32)65536));
        slSynch();
        (s32)main_load_overlay((u32)0x0602728Cu, (u32)(-1));
        main_read_section_again((u32)63);
        main_read_section_again((u32)64);
        main_read_section_again((u32)65);
        (s32)main_close_stage();
        w16s((u32)((u32)0x060235A0u + 42u), (u32)1);
    }
    (s32)main_start_color_fade((u32)1, (u32)3072, (u32)4608, (u32)256, (u32)0, (u32)0);
    (s32)main_color_fade_task();
    (s32)main_send_palettes();
    w32s(0x060FFD30u, (u32)w32s(0x060FFD34u, (u32)0));
    w16s(0x06014F7Cu, (u32)16);
    w16s(0x06039E04u, (u32)0);
    (s32)library(0x0601CB68u, (1), (u32)((u32)1));
    return 0;
}

/* 060274A4 */
u32 ranking_prize_step(void)
{
    s32 result_ = 0;
    u32 t1, t2;
    if ((r16s(0x06014F7Cu) && (!(r16s(0x06039E00u) & 1))))
    {
        library(0x0602A2DCu, (2), (u32)((u32)((u16)r16s(0x06014F7Cu))), (u32)((u32)((u16)r16s(0x06014F7Cu))));
        if ((!(t1 = 0x06014F7Cu, w16s(t1, (u32)((s32)((u32)r16s(t1) - (u32)1))))))
        {
            library(0x0602A2D0u, (1), (u32)((u32)0));
        }
    }
    (s32)ranking_read_menu_pad();
    if (((~r16u(0x06039E02u)) & 3840))
    {
        if (r16s(0x06014F7Cu))
        {
            (result_ = 0);
        }
        else
        {
            (result_ = 1);
        }
    }
    else
    {
        (result_ = 0);
    }
    return (u32)result_;
    return 0;
}

/* 06027524 */
u32 ranking_end_prize(void)
{
    s32 i_ = 0;
    u32 t1;
    for ((i_ = 0); (i_ < 32); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        (s32)ranking_menu_frame();
    }
    return 0;
}

/* 06027550 */
u32 ranking_show_prize(void)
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
    if ((((u32)((u32)r32s(0x060235E0u))) > ((u32)99999)))
    {
        ranking_init_prize();
        (s32)main_start_color_offset_fade((u32)0, (u32)1, (u32)16, (u32)(fp + 0u), (u32)(fp + 12u));
        slSynch();
        library(0x0601D104u, (0));
        slSynch();
        while ((!r16s(0x06039E04u)))
        {
            w16s(0x06039E04u, (u32)((s32)ranking_prize_step()));
            (s32)ranking_menu_frame();
            if ((s32)main_soft_reset_asked())
            {
                w16s(0x06039E04u, (u32)(-1));
            }
        }
        (s32)main_start_color_offset_fade((u32)0, (u32)1, (u32)16, (u32)(fp + 12u), (u32)(fp + 0u));
        ranking_end_prize();
    }
    guest_sp = fp + 40u;
    return 0;
}

/* 06027634 */
u32 ranking_part_name_entry_head(u32 a0)
{
    s16 number_ = 0;
    u32 text_ = 0;
    s32 x_ = 0, i_ = 0, part_ = 0;
    u32 t1, t2, t3, t4;
    (number_ = (s16)a0);
    (text_ = 0x06027628u);
    if ((r16s((u32)((u32)0x06037600u + (u32)number_ * 160u)) > 0))
    {
        (t1 = (u32)((u32)0x06037600u + (u32)number_ * 160u), w16s(t1, (u32)(r16s(t1) | (-32768))));
        (x_ = (-16515072));
        (part_ = (s32)number_);
        for ((i_ = 0); (part_ >= 0); (t2 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t2))
        {
            (t3 = ((u32)((u32)0x06037600u + (u32)part_ * 160u) + 2u), w16s(t3, (u32)(r16s(t3) | (-32640))));
            if ((r8s((u32)((u32)text_ + (u32)i_)) == 32))
            {
                (t4 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t4);
                (x_ = (s32)((u32)x_ + (u32)4194304));
            }
            w16u(((u32)((u32)0x06037600u + (u32)part_ * 160u) + 78u), (u32)((s32)((u32)r8s((u32)((u32)text_ + (u32)i_)) - (u32)49)));
            w32s(((u32)((u32)0x06037600u + (u32)part_ * 160u) + 8u), (u32)x_);
            w32s((((u32)((u32)0x06037600u + (u32)part_ * 160u) + 8u) + 4u), (u32)(-12582912));
            w32s((((u32)((u32)0x06037600u + (u32)part_ * 160u) + 8u) + 8u), (u32)25165824);
            (x_ = (s32)((u32)x_ + (u32)3670016));
            (part_ = (s32)r8s(((u32)((u32)0x06037600u + (u32)part_ * 160u) + 73u)));
        }
    }
    return 0;
}

/* 060276E4 */
u32 ranking_part_letter_wheel(u32 a0)
{
    s16 number_ = 0, angle_ = 0;
    s8 part_ = 0;
    s32 i_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
    u32 t11, t12, t13, t14, t15, t16, t17, t18;
    (number_ = (s16)a0);
    if ((r16s((u32)((u32)0x06037600u + (u32)number_ * 160u)) > 0))
    {
        (t1 = (u32)((u32)0x06037600u + (u32)number_ * 160u), w16s(t1, (u32)(r16s(t1) | (-32768))));
        w32s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 8u), (u32)0);
        w32s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 8u) + 4u), (u32)0);
        w32s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 8u) + 8u), (u32)33554432);
        w16u(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 62u), (u32)4);
        w16s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 64u) + 2u), (u32)(-16384));
        w16s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 64u), (u32)(-2560));
        w16s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 76u), (u32)0);
        (part_ = r8s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 73u)));
        for ((i_ = 0); (i_ <= 39); (t2 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t2))
        {
            w16u(((u32)((u32)0x06037600u + (u32)part_ * 160u) + 78u), (u32)((s32)((u32)i_ + (u32)16)));
            w16u(((u32)((u32)0x06037600u + (u32)part_ * 160u) + 62u), (u32)2);
            w16s((((u32)((u32)0x06037600u + (u32)part_ * 160u) + 64u) + 2u), (u32)((s32)((u32)((s32)((u32)i_ * (u32)1638)) + (u32)16384)));
            (angle_ = (s16)((s32)((u32)i_ * (u32)1638)));
            (t3 = (u32)((s32)slMulFX((u32)22282240, (u32)((s32)slCos((u32)angle_)))), w32s(((u32)((u32)0x06037600u + (u32)part_ * 160u) + 8u), t3));
            w32s((((u32)((u32)0x06037600u + (u32)part_ * 160u) + 8u) + 4u), (u32)0);
            (t4 = (u32)((s32)slMulFX((u32)22282240, (u32)((s32)slSin((u32)angle_)))), w32s((((u32)((u32)0x06037600u + (u32)part_ * 160u) + 8u) + 8u), t4));
            (part_ = r8s(((u32)((u32)0x06037600u + (u32)part_ * 160u) + 73u)));
        }
        w16s((u32)((u32)((u32)((u32)0x06037600u + (u32)number_ * 160u) + 144u) + 4u), (u32)r16s(((u32)((u32)0x06014F7Cu) + 4u)));
    }
    if (r16s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 6u)))
    {
        if ((r16s((u32)((u32)((u32)((u32)0x06037600u + (u32)number_ * 160u) + 144u) + 6u)) > 0))
        {
            (t7 = (u32)(t5 = (u32)r16s((u32)((u32)((u32)((u32)0x06037600u + (u32)number_ * 160u) + 144u) + 2u)), t6 = (u32)((s32)slMulFX((u32)((s32)((u32)r16s((u32)((u32)((u32)((u32)0x06037600u + (u32)number_ * 160u) + 144u))) << 14)), (u32)(-1638))), (s32)((u32)((s16)t5) + (u32)((s32)t6))), w16s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 64u) + 2u), t7));
        }
        else
        {
            (t10 = (u32)(t8 = (u32)r16s((u32)((u32)((u32)((u32)0x06037600u + (u32)number_ * 160u) + 144u) + 2u)), t9 = (u32)((s32)slMulFX((u32)((s32)((u32)r16s((u32)((u32)((u32)((u32)0x06037600u + (u32)number_ * 160u) + 144u))) << 14)), (u32)(-1638))), (s32)((u32)((s16)t8) - (u32)((s32)t9))), w16s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 64u) + 2u), t10));
        }
        if (((t11 = (u32)((u32)((u32)((u32)0x06037600u + (u32)number_ * 160u) + 144u)), w16s(t11, (u32)((s32)((u32)r16s(t11) + (u32)1)))) > 4))
        {
            w16s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 6u), (u32)0);
            w16s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 64u) + 2u), (u32)((s32)((u32)((s32)((u32)r16s(((u32)((u32)0x06014F7Cu) + 4u)) * (u32)(-1638))) - (u32)16384)));
            w16s(((u32)((u32)0x06014F7Cu) + 10u), (u32)0);
        }
        for ((part_ = r8s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 73u))); (part_ >= 0); (part_ = r8s(((u32)((u32)0x06037600u + (u32)part_ * 160u) + 73u))))
        {
            (t13 = (u32)w32s((((u32)((u32)0x06037600u + (u32)part_ * 160u) + 44u) + 4u), (u32)65536), w32s(((u32)((u32)0x06037600u + (u32)part_ * 160u) + 44u), t13));
        }
        w16s((u32)((u32)((u32)((u32)0x06037600u + (u32)number_ * 160u) + 144u) + 14u), (u32)0);
    }
    else
    {
        (part_ = r8s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 73u)));
        if (r16s(((u32)((u32)0x06014F7Cu) + 4u)))
        {
            for ((i_ = 0); (i_ < r16s(((u32)((u32)0x06014F7Cu) + 4u))); (t14 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t14))
            {
                (part_ = r8s(((u32)((u32)0x06037600u + (u32)part_ * 160u) + 73u)));
            }
        }
        (t16 = (u32)(t15 = (u32)((s32)((u32)((s32)slSin((u32)(r16s((u32)((u32)((u32)((u32)0x06037600u + (u32)number_ * 160u) + 144u) + 14u)) & 32767))) + (u32)65536)), w32s((((u32)((u32)0x06037600u + (u32)part_ * 160u) + 44u) + 4u), t15)), w32s(((u32)((u32)0x06037600u + (u32)part_ * 160u) + 44u), t16));
        (t17 = (u32)((u32)((u32)((u32)0x06037600u + (u32)number_ * 160u) + 144u) + 14u), w16s(t17, (u32)((s32)((u32)r16s(t17) + (u32)512))));
    }
    if ((!r16s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 6u))))
    {
        if ((r16s((u32)((u32)((u32)((u32)0x06037600u + (u32)number_ * 160u) + 144u) + 4u)) != r16s(((u32)((u32)0x06014F7Cu) + 4u))))
        {
            w16s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 64u) + 2u), (u32)((s32)((u32)((s32)((u32)r16s(((u32)((u32)0x06014F7Cu) + 4u)) * (u32)(-1638))) - (u32)16384)));
        }
        w16s((u32)((u32)((u32)((u32)0x06037600u + (u32)number_ * 160u) + 144u) + 4u), (u32)r16s(((u32)((u32)0x06014F7Cu) + 4u)));
        if (r16s(((u32)((u32)0x06014F7Cu) + 12u)))
        {
            w16s((u32)((u32)((u32)((u32)0x06037600u + (u32)number_ * 160u) + 144u) + 2u), (u32)((s32)((u32)((s32)((u32)r16s(((u32)((u32)0x06014F7Cu) + 4u)) * (u32)(-1638))) - (u32)16384)));
            (t18 = ((u32)((u32)0x06014F7Cu) + 4u), w16s(t18, (u32)((s32)((u32)r16s(t18) + (u32)r16s(((u32)((u32)0x06014F7Cu) + 12u))))));
            (i_ = 0);
            if ((r16s(((u32)((u32)0x06014F7Cu) + 2u)) != 3))
            {
                if ((r16s(((u32)((u32)0x06014F7Cu) + 4u)) < 0))
                {
                    w16s(((u32)((u32)0x06014F7Cu) + 4u), (u32)39);
                }
                if ((r16s(((u32)((u32)0x06014F7Cu) + 4u)) > 39))
                {
                    w16s(((u32)((u32)0x06014F7Cu) + 4u), (u32)0);
                }
            }
            else
            {
                if ((r16s(((u32)((u32)0x06014F7Cu) + 4u)) <= 37))
                {
                    w16s(((u32)((u32)0x06014F7Cu) + 12u), (u32)0);
                    w16s(((u32)((u32)0x06014F7Cu) + 4u), (u32)39);
                    (i_ = 1);
                }
                if ((r16s(((u32)((u32)0x06014F7Cu) + 4u)) > 39))
                {
                    w16s(((u32)((u32)0x06014F7Cu) + 12u), (u32)0);
                    w16s(((u32)((u32)0x06014F7Cu) + 4u), (u32)38);
                    (i_ = 1);
                }
            }
            if ((!i_))
            {
                w16s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 6u), (u32)1);
                w16s((u32)((u32)((u32)((u32)0x06037600u + (u32)number_ * 160u) + 144u)), (u32)0);
                w16s((u32)((u32)((u32)((u32)0x06037600u + (u32)number_ * 160u) + 144u) + 6u), (u32)r16s(((u32)((u32)0x06014F7Cu) + 12u)));
                w16s(((u32)((u32)0x06014F7Cu) + 10u), (u32)1);
                (s32)(effect_asked((u32)0, 0u), main_sound_play((u32)0));
            }
        }
    }
    return 0;
}

/* 06027AB4 */
u32 ranking_part_name(u32 a0)
{
    s16 number_ = 0;
    u32 name_ = 0;
    s32 i_ = 0, x_ = 0, part_ = 0;
    u32 t1, t2, t3;
    (number_ = (s16)a0);
    (name_ = ((u32)((u32)0x06014F7Cu) + 6u));
    if ((r16s((u32)((u32)0x06037600u + (u32)number_ * 160u)) > 0))
    {
        (t1 = (u32)((u32)0x06037600u + (u32)number_ * 160u), w16s(t1, (u32)(r16s(t1) | (-32768))));
        (x_ = (-4194304));
        for ((part_ = (s32)number_); (part_ >= 0); (part_ = (s32)r8s(((u32)((u32)0x06037600u + (u32)part_ * 160u) + 73u))))
        {
            (t2 = ((u32)((u32)0x06037600u + (u32)part_ * 160u) + 2u), w16s(t2, (u32)(r16s(t2) | (-32640))));
            w16s(((u32)((u32)0x06037600u + (u32)part_ * 160u) + 76u), (u32)(-1));
            w16u(((u32)((u32)0x06037600u + (u32)part_ * 160u) + 78u), (u32)0);
            w32s(((u32)((u32)0x06037600u + (u32)part_ * 160u) + 8u), (u32)x_);
            w32s((((u32)((u32)0x06037600u + (u32)part_ * 160u) + 8u) + 4u), (u32)(-1048576));
            w32s((((u32)((u32)0x06037600u + (u32)part_ * 160u) + 8u) + 8u), (u32)8388608);
            (x_ = (s32)((u32)x_ + (u32)4194304));
        }
        w16s((u32)((u32)((u32)((u32)0x06037600u + (u32)number_ * 160u) + 144u)), (u32)0);
    }
    else
    {
        if ((r16s((u32)((u32)((u32)((u32)0x06037600u + (u32)number_ * 160u) + 144u))) != r16s(((u32)((u32)0x06014F7Cu) + 2u))))
        {
            (part_ = (s32)number_);
            if (r16s(((u32)((u32)0x06014F7Cu) + 2u)))
            {
                for ((i_ = 0); (i_ < ((s32)((u32)r16s(((u32)((u32)0x06014F7Cu) + 2u)) - (u32)1))); (t3 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t3))
                {
                    w16s(((u32)((u32)0x06037600u + (u32)part_ * 160u) + 76u), (u32)0);
                    (part_ = (s32)r8s(((u32)((u32)0x06037600u + (u32)part_ * 160u) + 73u)));
                }
                w16s(((u32)((u32)0x06037600u + (u32)part_ * 160u) + 76u), (u32)0);
                w16u(((u32)((u32)0x06037600u + (u32)part_ * 160u) + 78u), (u32)((s32)((u32)r8u((u32)((u32)name_ + (u32)((s32)((u32)r16s(((u32)((u32)0x06014F7Cu) + 2u)) - (u32)1)))) - (u32)49)));
                (part_ = (s32)r8s(((u32)((u32)0x06037600u + (u32)part_ * 160u) + 73u)));
            }
            for (; (part_ >= 0); (part_ = (s32)r8s(((u32)((u32)0x06037600u + (u32)part_ * 160u) + 73u))))
            {
                w16s(((u32)((u32)0x06037600u + (u32)part_ * 160u) + 76u), (u32)(-1));
            }
            w16s((u32)((u32)((u32)((u32)0x06037600u + (u32)number_ * 160u) + 144u)), (u32)r16s(((u32)((u32)0x06014F7Cu) + 2u)));
        }
    }
    return 0;
}

/* 06027C0C */
u32 ranking_init_result(void)
{
    u32 p_ = 0;
    s32 i_ = 0;
    u32 t1, t2;
    library(0x0601D10Eu, (0));
    slSynch();
    (s32)ranking_clear_screens();
    library(0x0601D038u, (1), (u32)((u32)0));
    library(0x0601D86Cu, (1), (u32)((u32)3));
    library(0x0601D4D4u, (2), (u32)((u32)0), (u32)((u32)0));
    library(0x0601D54Cu, (3), (u32)((u32)0x25E00000u), (u32)((u32)1024), (u32)((u32)49152));
    (p_ = 0x25E20000u);
    library(0x0601D5E8u, (4), (u32)((u32)635568128), (u32)((u32)635568128), (u32)((u32)635568128), (u32)((u32)635568128));
    library(0x0601D5DCu, (1), (u32)((u32)0));
    library(0x0602A208u, (1), (u32)((u32)0));
    library(0x0601D0F0u, (2), (u32)((u32)635961342), (u32)((u32)32768));
    (s32)main_start_color_fade((u32)1, (u32)0, (u32)4096, (u32)2048, (u32)0, (u32)0);
    (s32)main_color_fade_task();
    (s32)main_send_palettes();
    for ((i_ = 0); (i_ <= 8191); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        w16s((u32)p_, (u32)3327);
        (t2 = (u32)p_, (p_ = ((u32)p_ + 2u)), (u32)t2);
    }
    w32s(0x060FFD30u, (u32)w32s(0x060FFD34u, (u32)0));
    w16s(0x06039E04u, (u32)0);
    w16s(0x060375B0u, (u32)3600);
    w16s(0x06014F7Cu, (u32)0);
    w16s(0x06014F7Eu, (u32)128);
    w16s(0x06014F82u, (u32)0);
    ranking_draw_result_frame();
    (s32)library(0x0601CB68u, (1), (u32)((u32)1));
    return 0;
}

/* 06027F10 */
u32 ranking_draw_result_frame(void)
{
    const u32 fp = guest_sp -= 456u;
    u32 where_ = 0;
    s16 at_ = 0, x_ = 0, y_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7;
    zero(fp + 0u, 456u);
    w16u((fp + 0u), (u32)160);
    w16u((fp + 2u), (u32)161);
    w16u((fp + 4u), (u32)162);
    w16u((fp + 6u), (u32)163);
    w16u((fp + 8u), (u32)164);
    w16u((fp + 10u), (u32)106);
    w16u((fp + 12u), (u32)0);
    w16u((fp + 14u), (u32)0);
    w16u((fp + 16u), (u32)0);
    w16u((fp + 18u), (u32)0);
    w16u((fp + 20u), (u32)0);
    w16u((fp + 22u), (u32)0);
    w16u((fp + 24u), (u32)176);
    w16u((fp + 26u), (u32)177);
    w16u((fp + 28u), (u32)178);
    w16u((fp + 30u), (u32)179);
    w16u((fp + 32u), (u32)180);
    w16u((fp + 34u), (u32)122);
    w16u((fp + 36u), (u32)12356);
    w16u((fp + 38u), (u32)12357);
    w16u((fp + 40u), (u32)12358);
    w16u((fp + 42u), (u32)12358);
    w16u((fp + 44u), (u32)12359);
    w16u((fp + 46u), (u32)12360);
    w16u((fp + 48u), (u32)192);
    w16u((fp + 50u), (u32)193);
    w16u((fp + 52u), (u32)194);
    w16u((fp + 54u), (u32)195);
    w16u((fp + 56u), (u32)196);
    w16u((fp + 58u), (u32)196);
    w16u((fp + 60u), (u32)197);
    w16u((fp + 62u), (u32)12492);
    w16u((fp + 64u), (u32)12493);
    w16u((fp + 66u), (u32)12494);
    w16u((fp + 68u), (u32)12495);
    w16u((fp + 70u), (u32)12376);
    w16u((fp + 72u), (u32)0);
    w16u((fp + 74u), (u32)0);
    w16u((fp + 76u), (u32)0);
    w16u((fp + 78u), (u32)0);
    w16u((fp + 80u), (u32)0);
    w16u((fp + 82u), (u32)0);
    w16u((fp + 84u), (u32)12372);
    w16u((fp + 86u), (u32)12492);
    w16u((fp + 88u), (u32)12493);
    w16u((fp + 90u), (u32)12494);
    w16u((fp + 92u), (u32)12495);
    w16u((fp + 94u), (u32)12376);
    w16u((fp + 96u), (u32)0);
    w16u((fp + 98u), (u32)0);
    w16u((fp + 100u), (u32)0);
    w16u((fp + 102u), (u32)0);
    w16u((fp + 104u), (u32)0);
    w16u((fp + 106u), (u32)0);
    w16u((fp + 108u), (u32)12372);
    w16u((fp + 110u), (u32)12492);
    w16u((fp + 112u), (u32)12493);
    w16u((fp + 114u), (u32)12494);
    w16u((fp + 116u), (u32)12495);
    w16u((fp + 118u), (u32)12376);
    w16u((fp + 120u), (u32)4256);
    w16u((fp + 122u), (u32)4257);
    w16u((fp + 124u), (u32)4258);
    w16u((fp + 126u), (u32)4259);
    w16u((fp + 128u), (u32)4260);
    w16u((fp + 130u), (u32)4201);
    w16u((fp + 132u), (u32)12372);
    w16u((fp + 134u), (u32)12492);
    w16u((fp + 136u), (u32)12493);
    w16u((fp + 138u), (u32)12494);
    w16u((fp + 140u), (u32)12495);
    w16u((fp + 142u), (u32)12376);
    w16u((fp + 144u), (u32)4272);
    w16u((fp + 146u), (u32)4273);
    w16u((fp + 148u), (u32)4274);
    w16u((fp + 150u), (u32)4275);
    w16u((fp + 152u), (u32)4276);
    w16u((fp + 154u), (u32)4217);
    w16u((fp + 156u), (u32)12372);
    w16u((fp + 158u), (u32)12492);
    w16u((fp + 160u), (u32)12493);
    w16u((fp + 162u), (u32)12494);
    w16u((fp + 164u), (u32)12495);
    w16u((fp + 166u), (u32)12376);
    w16u((fp + 168u), (u32)4288);
    w16u((fp + 170u), (u32)4289);
    w16u((fp + 172u), (u32)4290);
    w16u((fp + 174u), (u32)4291);
    w16u((fp + 176u), (u32)4292);
    w16u((fp + 178u), (u32)4292);
    w16u((fp + 180u), (u32)4293);
    w16u((fp + 182u), (u32)12492);
    w16u((fp + 184u), (u32)12493);
    w16u((fp + 186u), (u32)12494);
    w16u((fp + 188u), (u32)12495);
    w16u((fp + 190u), (u32)12376);
    w16u((fp + 192u), (u32)0);
    w16u((fp + 194u), (u32)0);
    w16u((fp + 196u), (u32)0);
    w16u((fp + 198u), (u32)0);
    w16u((fp + 200u), (u32)0);
    w16u((fp + 202u), (u32)0);
    w16u((fp + 204u), (u32)12372);
    w16u((fp + 206u), (u32)12492);
    w16u((fp + 208u), (u32)12493);
    w16u((fp + 210u), (u32)12494);
    w16u((fp + 212u), (u32)12495);
    w16u((fp + 214u), (u32)12376);
    w16u((fp + 216u), (u32)0);
    w16u((fp + 218u), (u32)0);
    w16u((fp + 220u), (u32)0);
    w16u((fp + 222u), (u32)0);
    w16u((fp + 224u), (u32)0);
    w16u((fp + 226u), (u32)0);
    w16u((fp + 228u), (u32)12372);
    w16u((fp + 230u), (u32)12492);
    w16u((fp + 232u), (u32)12493);
    w16u((fp + 234u), (u32)12494);
    w16u((fp + 236u), (u32)12495);
    w16u((fp + 238u), (u32)12376);
    w16u((fp + 240u), (u32)8352);
    w16u((fp + 242u), (u32)8353);
    w16u((fp + 244u), (u32)8354);
    w16u((fp + 246u), (u32)8355);
    w16u((fp + 248u), (u32)8356);
    w16u((fp + 250u), (u32)8267);
    w16u((fp + 252u), (u32)12372);
    w16u((fp + 254u), (u32)12492);
    w16u((fp + 256u), (u32)12493);
    w16u((fp + 258u), (u32)12494);
    w16u((fp + 260u), (u32)12495);
    w16u((fp + 262u), (u32)12376);
    w16u((fp + 264u), (u32)8368);
    w16u((fp + 266u), (u32)8369);
    w16u((fp + 268u), (u32)8370);
    w16u((fp + 270u), (u32)8371);
    w16u((fp + 272u), (u32)8372);
    w16u((fp + 274u), (u32)8283);
    w16u((fp + 276u), (u32)12372);
    w16u((fp + 278u), (u32)12492);
    w16u((fp + 280u), (u32)12493);
    w16u((fp + 282u), (u32)12494);
    w16u((fp + 284u), (u32)12495);
    w16u((fp + 286u), (u32)12376);
    w16u((fp + 288u), (u32)8384);
    w16u((fp + 290u), (u32)8385);
    w16u((fp + 292u), (u32)8386);
    w16u((fp + 294u), (u32)8387);
    w16u((fp + 296u), (u32)8388);
    w16u((fp + 298u), (u32)8388);
    w16u((fp + 300u), (u32)8389);
    w16u((fp + 302u), (u32)12492);
    w16u((fp + 304u), (u32)12493);
    w16u((fp + 306u), (u32)12494);
    w16u((fp + 308u), (u32)12495);
    w16u((fp + 310u), (u32)12376);
    w16u((fp + 312u), (u32)0);
    w16u((fp + 314u), (u32)0);
    w16u((fp + 316u), (u32)0);
    w16u((fp + 318u), (u32)0);
    w16u((fp + 320u), (u32)0);
    w16u((fp + 322u), (u32)0);
    w16u((fp + 324u), (u32)12372);
    w16u((fp + 326u), (u32)12492);
    w16u((fp + 328u), (u32)12493);
    w16u((fp + 330u), (u32)12494);
    w16u((fp + 332u), (u32)12495);
    w16u((fp + 334u), (u32)12376);
    w16u((fp + 336u), (u32)0);
    w16u((fp + 338u), (u32)0);
    w16u((fp + 340u), (u32)0);
    w16u((fp + 342u), (u32)0);
    w16u((fp + 344u), (u32)0);
    w16u((fp + 346u), (u32)0);
    w16u((fp + 348u), (u32)12372);
    w16u((fp + 350u), (u32)12492);
    w16u((fp + 352u), (u32)12493);
    w16u((fp + 354u), (u32)12494);
    w16u((fp + 356u), (u32)12495);
    w16u((fp + 358u), (u32)12376);
    w16u((fp + 360u), (u32)0);
    w16u((fp + 362u), (u32)0);
    w16u((fp + 364u), (u32)0);
    w16u((fp + 366u), (u32)0);
    w16u((fp + 368u), (u32)0);
    w16u((fp + 370u), (u32)0);
    w16u((fp + 372u), (u32)12372);
    w16u((fp + 374u), (u32)12492);
    w16u((fp + 376u), (u32)12493);
    w16u((fp + 378u), (u32)12494);
    w16u((fp + 380u), (u32)12495);
    w16u((fp + 382u), (u32)12376);
    w16u((fp + 384u), (u32)0);
    w16u((fp + 386u), (u32)0);
    w16u((fp + 388u), (u32)0);
    w16u((fp + 390u), (u32)0);
    w16u((fp + 392u), (u32)0);
    w16u((fp + 394u), (u32)0);
    w16u((fp + 396u), (u32)12372);
    w16u((fp + 398u), (u32)12492);
    w16u((fp + 400u), (u32)12493);
    w16u((fp + 402u), (u32)12494);
    w16u((fp + 404u), (u32)12495);
    w16u((fp + 406u), (u32)12376);
    w16u((fp + 408u), (u32)0);
    w16u((fp + 410u), (u32)0);
    w16u((fp + 412u), (u32)0);
    w16u((fp + 414u), (u32)0);
    w16u((fp + 416u), (u32)0);
    w16u((fp + 418u), (u32)0);
    w16u((fp + 420u), (u32)12372);
    w16u((fp + 422u), (u32)12492);
    w16u((fp + 424u), (u32)12493);
    w16u((fp + 426u), (u32)12494);
    w16u((fp + 428u), (u32)12495);
    w16u((fp + 430u), (u32)12376);
    w16u((fp + 432u), (u32)0);
    w16u((fp + 434u), (u32)0);
    w16u((fp + 436u), (u32)0);
    w16u((fp + 438u), (u32)0);
    w16u((fp + 440u), (u32)0);
    w16u((fp + 442u), (u32)0);
    w16u((fp + 444u), (u32)12388);
    w16u((fp + 446u), (u32)12389);
    w16u((fp + 448u), (u32)12390);
    w16u((fp + 450u), (u32)12390);
    w16u((fp + 452u), (u32)12391);
    w16u((fp + 454u), (u32)12392);
    (at_ = 0);
    for ((y_ = 0); (y_ <= 18); (t1 = (u32)y_, (y_ = (s16)((s32)((u32)y_ + (u32)1))), (s16)t1))
    {
        for ((x_ = 0); (x_ <= 11); (t2 = (u32)x_, (x_ = (s16)((s32)((u32)x_ + (u32)1))), (s16)t2))
        {
            (where_ = (u32)((s32)library(0x0601D796u, (2), (u32)((u32)((u16)((s32)((u32)x_ + (u32)27)))), (u32)((u32)((u16)((s32)((u32)y_ + (u32)7)))))));
            if (r16u((u32)((u32)(fp + 0u) + (u32)at_ * 2u)))
            {
                (t4 = (u32)((s32)((u32)r16u((u32)((u32)(fp + 0u) + (u32)(t3 = (u32)at_, (at_ = (s16)((s32)((u32)at_ + (u32)1))), (s16)t3) * 2u)) + (u32)3072)), w16s((u32)where_, t4));
            }
            else
            {
                (t5 = (u32)at_, (at_ = (s16)((s32)((u32)at_ + (u32)1))), (s16)t5);
            }
        }
    }
    for ((y_ = 0); (y_ <= 1); (t6 = (u32)y_, (y_ = (s16)((s32)((u32)y_ + (u32)1))), (s16)t6))
    {
        for ((x_ = 0); (x_ <= 9); (t7 = (u32)x_, (x_ = (s16)((s32)((u32)x_ + (u32)1))), (s16)t7))
        {
            (where_ = (u32)((s32)library(0x0601D796u, (2), (u32)((u32)((u16)((s32)((u32)x_ + (u32)14)))), (u32)((u32)((u16)((s32)((u32)y_ + (u32)3)))))));
            w16s((u32)where_, (u32)((s32)((u32)((s16)((s32)((u32)x_ + (u32)11392))) + (u32)((s32)((u32)y_ * (u32)16)))));
        }
    }
    guest_sp = fp + 456u;
    return 0;
}

/* 06027FF0 */
u32 ranking_draw_result_digit(u32 a0, u32 a1)
{
    s32 digit_ = 0;
    u32 where_ = 0;
    u16 value_ = 0;
    (digit_ = (s32)a0);
    (where_ = (u32)a1);
    (value_ = (u16)((s32)((u32)((s32)((u32)((s32)((u32)(digit_ / 8) * (u32)64)) + (u32)((s32)((u32)(digit_ % 8) * (u32)2)))) + (u32)3072)));
    w16s((u32)where_, (u32)value_);
    w16s((u32)((u32)where_ + 2u), (u32)((s32)((u32)value_ + (u32)1)));
    w16s((u32)((u32)where_ + 128u), (u32)((s32)((u32)value_ + (u32)16)));
    w16s((u32)((u32)where_ + 130u), (u32)((s32)((u32)value_ + (u32)17)));
    w16s((u32)((u32)where_ + 256u), (u32)((s32)((u32)value_ + (u32)32)));
    w16s((u32)((u32)where_ + 258u), (u32)((s32)((u32)value_ + (u32)33)));
    w16s((u32)((u32)where_ + 384u), (u32)((s32)((u32)value_ + (u32)48)));
    w16s((u32)((u32)where_ + 386u), (u32)((s32)((u32)value_ + (u32)49)));
    return 0;
}

/* 06028074 */
u32 ranking_draw_result_score(u32 a0, u32 a1)
{
    const u32 fp = guest_sp -= 32u;
    s32 points_ = 0, where_ = 0, started_ = 0;
    s16 i_ = 0, digit_ = 0;
    u32 t1;
    (points_ = (s32)a0);
    (where_ = (s32)a1);
    zero(fp + 0u, 28u);
    w32s((fp + 0u), (u32)10000000);
    w32s((fp + 4u), (u32)1000000);
    w32s((fp + 8u), (u32)100000);
    w32s((fp + 12u), (u32)10000);
    w32s((fp + 16u), (u32)1000);
    w32s((fp + 20u), (u32)100);
    w32s((fp + 24u), (u32)10);
    (started_ = 0);
    for ((i_ = 0); (i_ <= 6); (t1 = (u32)i_, (i_ = (s16)((s32)((u32)i_ + (u32)1))), (s16)t1))
    {
        (digit_ = (s16)divu((u32)((u32)points_), (u32)r32s((u32)((u32)(fp + 0u) + (u32)i_ * 4u))));
        if ((digit_ && (!started_)))
        {
            (started_ = 1);
        }
        if (started_)
        {
            ranking_draw_result_digit((u32)digit_, (u32)where_);
        }
        (points_ = (s32)((u32)points_ - (u32)((s32)((u32)digit_ * (u32)r32s((u32)((u32)(fp + 0u) + (u32)i_ * 4u))))));
        (where_ = (s32)((u32)where_ + (u32)4));
    }
    ranking_draw_result_digit((u32)points_, (u32)where_);
    (where_ = (s32)((u32)where_ + (u32)4));
    ranking_draw_result_digit((u32)0, (u32)where_);
    guest_sp = fp + 32u;
    return 0;
}

/* 0602812C */
u32 ranking_draw_result_letter(u32 a0, u32 a1, u32 a2)
{
    s32 letter_ = 0, color_ = 0;
    u32 where_ = 0;
    u16 value_ = 0;
    u32 last = 0;
    (letter_ = (s32)a0);
    (where_ = (u32)a1);
    (color_ = (s32)a2);
    (value_ = (u16)(((s32)((u32)((s32)((u32)((s32)((u32)(letter_ % 5) * (u32)3)) + (u32)3328)) + (u32)((s32)((u32)(letter_ / 5) * (u32)48)))) | color_));
    w16s((u32)where_, (u32)value_);
    w16s((u32)((u32)where_ + 2u), (u32)((s32)((u32)value_ + (u32)1)));
    w16s((u32)((u32)where_ + 4u), (u32)((s32)((u32)value_ + (u32)2)));
    w16s((u32)((u32)where_ + 128u), (u32)((s32)((u32)value_ + (u32)16)));
    w16s((u32)((u32)where_ + 130u), (u32)((s32)((u32)value_ + (u32)17)));
    w16s((u32)((u32)where_ + 132u), (u32)((s32)((u32)value_ + (u32)18)));
    w16s((u32)((u32)where_ + 256u), (u32)((s32)((u32)value_ + (u32)32)));
    w16s((u32)((u32)where_ + 258u), (u32)((s32)((u32)value_ + (u32)33)));
    w16s((u32)((u32)where_ + 260u), (u32)((s32)((u32)value_ + (u32)34)));
    return last;
}

/* 060281B8 */
u32 ranking_draw_result_rank(u32 a0)
{
    const u32 fp = guest_sp -= 48u;
    s16 rank_ = 0, i_ = 0, at_ = 0;
    u32 letters_ = 0;
    u32 t1, t2, t3, t4, t5;
    (rank_ = (s16)a0);
    zero(fp + 0u, 5u);
    w8s((fp + 0u), (u32)0);
    w8s((fp + 1u), (u32)1);
    w8s((fp + 2u), (u32)1);
    w8s((fp + 3u), (u32)2);
    w8s((fp + 4u), (u32)3);
    zero(fp + 8u, 10u);
    w8s((fp + 8u), (u32)5);
    w8s((fp + 9u), (u32)1);
    w8s((fp + 10u), (u32)6);
    w8s((fp + 11u), (u32)2);
    w8s((fp + 12u), (u32)7);
    w8s((fp + 13u), (u32)8);
    w8s((fp + 14u), (u32)9);
    w8s((fp + 15u), (u32)10);
    w8s((fp + 16u), (u32)11);
    w8s((fp + 17u), (u32)3);
    zero(fp + 20u, 10u);
    w8s((fp + 20u), (u32)7);
    w8s((fp + 21u), (u32)12);
    w8s((fp + 22u), (u32)13);
    w8s((fp + 23u), (u32)7);
    w8s((fp + 24u), (u32)11);
    w8s((fp + 25u), (u32)11);
    w8s((fp + 26u), (u32)7);
    w8s((fp + 27u), (u32)6);
    w8s((fp + 28u), (u32)14);
    w8s((fp + 29u), (u32)3);
    zero(fp + 32u, 12u);
    w32u((fp + 32u), (u32)(fp + 0u));
    w32u((fp + 36u), (u32)(fp + 8u));
    w32u((fp + 40u), (u32)(fp + 20u));
    zero(fp + 44u, 3u);
    w8u((fp + 44u), (u32)5);
    w8u((fp + 45u), (u32)10);
    w8u((fp + 46u), (u32)10);
    (letters_ = (u32)r32u((u32)((u32)(fp + 32u) + (u32)rank_ * 4u)));
    (at_ = 0);
    for ((i_ = 0); (i_ < r8u((u32)((u32)(fp + 44u) + (u32)rank_))); (t1 = (u32)i_, (i_ = (s16)((s32)((u32)i_ + (u32)1))), (s16)t1))
    {
        (s32)(t3 = (u32)r8u((u32)((u32)letters_ + (u32)(t2 = (u32)at_, (at_ = (s16)((s32)((u32)at_ + (u32)1))), (s16)t2))), t4 = (u32)((s32)library(0x0601D796u, (2), (u32)((u32)((u16)((s32)((u32)((s32)((u32)((s32)((u32)i_ * (u32)3)) + (u32)2)) + (u32)((s32)((u32)(((s32)((u32)10 - (u32)r8u((u32)((u32)(fp + 44u) + (u32)rank_)))) / 2) * (u32)3)))))), (u32)((u32)22))), t5 = (u32)((u16)((s32)((u32)((s32)((u32)2 - (u32)rank_)) << 12))), ranking_draw_result_letter((u32)((u8)t3), (u32)((s32)t4), (u32)((u16)t5)));
    }
    guest_sp = fp + 48u;
    return 0;
}

/* 06028344 */
u32 ranking_draw_result_gauge(u32 a0)
{
    u32 points_ = 0, where_ = 0;
    s16 length_ = 0, i_ = 0;
    u32 t1;
    (points_ = a0);
    if ((((u32)points_) > ((u32)300000)))
    {
        (points_ = 0x493E0u);
    }
    (length_ = (s16)(((u32)(((u32)(((u32)points_) / (u32)3000)) * ((u32)128))) / (u32)100));
    (where_ = (u32)((s32)library(0x0601D796u, (2), (u32)((u32)34), (u32)((u32)24))));
    for ((i_ = 0); (i_ < ((s16)(length_ / 8))); (t1 = (u32)i_, (i_ = (s16)((s32)((u32)i_ + (u32)1))), (s16)t1))
    {
        w16s((u32)where_, (u32)15436);
        w16s((u32)((u32)where_ + 2u), (u32)15437);
        w16s((u32)((u32)where_ + 4u), (u32)15438);
        w16s((u32)((u32)where_ + 6u), (u32)15439);
        (where_ = ((u32)where_ - 128u));
    }
    (length_ = (s16)(length_ % 8));
    if (length_)
    {
        (length_ = (s16)((s32)((u32)15564 - (u32)((s32)((u32)((s16)(length_ % 8)) * (u32)16)))));
        w16s((u32)where_, (u32)length_);
        w16s((u32)((u32)where_ + 2u), (u32)((s32)((u32)length_ + (u32)1)));
        w16s((u32)((u32)where_ + 4u), (u32)((s32)((u32)length_ + (u32)2)));
        w16s((u32)((u32)where_ + 6u), (u32)((s32)((u32)length_ + (u32)3)));
    }
    return 0;
}

/* 06028438 */
u32 ranking_result_step(void)
{
    s32 points_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
    if ((r16s(0x06039E00u) & 1))
    {
        return 0u;
    }
    switch (r16s((u32)((u32)0x06014F7Cu)))
    {
        case 0:
            (points_ = (s32)((u32)((u32)((s32)((u32)r32s(0x060235E0u) * (u32)((s32)((u32)128 - (u32)r16s(((u32)((u32)0x06014F7Cu) + 2u))))))) >> 7));
            ranking_draw_result_gauge((u32)points_);
            (t1 = (u32)points_, t2 = (u32)((s32)library(0x0601D796u, (2), (u32)((u32)8), (u32)((u32)8))), ranking_draw_result_score((u32)((s32)t1), (u32)((s32)t2)));
            (s32)(effect_asked((u32)0, 0u), main_sound_play((u32)0));
            if (((t3 = ((u32)((u32)0x06014F7Cu) + 2u), w16s(t3, (u32)((s32)((u32)r16s(t3) - (u32)1)))) < 0))
            {
                (t5 = (u32)((u32)0x06014F7Cu), t6 = (u32)r16s(t5), w16s(t5, (u32)((s32)((u32)((s16)t6) + (u32)1))), (s16)t6);
                w16s(((u32)((u32)0x06014F7Cu) + 2u), (u32)32);
                w16s(((u32)((u32)0x06014F7Cu) + 4u), (u32)32);
                w16s(((u32)((u32)0x06014F7Cu) + 6u), (u32)(((u32)((u32)r32s(0x060235E0u))) / (u32)100000));
                if ((r16s(((u32)((u32)0x06014F7Cu) + 6u)) > 3))
                {
                    w16s(((u32)((u32)0x06014F7Cu) + 6u), (u32)3);
                }
            }
            break;
            ;
        case 1:
            if ((r16s(((u32)((u32)0x06014F7Cu) + 6u)) && r16s(((u32)((u32)0x06014F7Cu) + 2u))))
            {
                if ((!(t7 = ((u32)((u32)0x06014F7Cu) + 2u), w16s(t7, (u32)((s32)((u32)r16s(t7) - (u32)1))))))
                {
                    ranking_draw_result_rank((u32)((s16)((s32)((u32)r16s(((u32)((u32)0x06014F7Cu) + 6u)) - (u32)1))));
                    (s32)(effect_asked((u32)24, 0u), main_sound_play((u32)24));
                }
            }
            else
            {
                if ((!(t9 = ((u32)((u32)0x06014F7Cu) + 4u), w16s(t9, (u32)((s32)((u32)r16s(t9) - (u32)1))))))
                {
                    w16s(0x06039E04u, (u32)1);
                }
            }
            break;
            ;
    }
    return 0;
}

/* 06028568 */
u32 ranking_end_result(void)
{
    s32 i_ = 0;
    u32 t1;
    for ((i_ = 0); (i_ < 32); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        (s32)ranking_menu_frame();
    }
    return 0;
}

/* 06028594 */
u32 ranking_show_result(void)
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
    ranking_init_result();
    (s32)main_start_color_offset_fade((u32)0, (u32)1, (u32)16, (u32)(fp + 0u), (u32)(fp + 12u));
    slSynch();
    library(0x0601D104u, (0));
    slSynch();
    while ((!r16s(0x06039E04u)))
    {
        if ((r16s(0x06039E00u) > 16))
        {
            ranking_result_step();
        }
        (s32)ranking_menu_frame();
        if ((s32)main_soft_reset_asked())
        {
            w16s(0x06039E04u, (u32)(-1));
        }
    }
    (s32)main_start_color_offset_fade((u32)0, (u32)1, (u32)16, (u32)(fp + 12u), (u32)(fp + 0u));
    ranking_end_result();
    if ((r16s(0x06039E04u) > 0))
    {
        (s32)ranking_show_prize();
    }
    guest_sp = fp + 40u;
    return 0;
}

/* 06028678 */
u32 ranking_put_kanji(u32 a0, u32 a1)
{
    u16 number_ = 0, value_ = 0;
    u32 where_ = 0;
    (number_ = (u16)a0);
    (where_ = (u32)a1);
    (value_ = (u16)((s32)((u32)number_ * (u32)4)));
    w16s((u32)where_, (u32)value_);
    w16s((u32)((u32)where_ + 2u), (u32)((s32)((u32)value_ + (u32)1)));
    w16s((u32)((u32)where_ + 128u), (u32)((s32)((u32)value_ + (u32)2)));
    w16s((u32)((u32)where_ + 130u), (u32)((s32)((u32)value_ + (u32)3)));
    return 0;
}

/* 06028720 */
u32 ranking_init_save_failed(void)
{
    u32 map_ = 0, to_ = 0, message_ = 0;
    s16 i_ = 0, character_ = 0, length_ = 0, x_ = 0, y_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7, t8;
    (message_ = (u32)0x060286A4u);
    library(0x0601D10Eu, (0));
    slSynch();
    (s32)ranking_clear_screens();
    library(0x0601D038u, (1), (u32)((u32)0));
    (s32)slDynamicFrame((u32)1);
    library(0x0601D86Cu, (1), (u32)((u32)3));
    library(0x0601D4D4u, (2), (u32)((u32)0), (u32)((u32)0));
    library(0x0601D54Cu, (3), (u32)((u32)635568128), (u32)((u32)512), (u32)((u32)49152));
    library(0x0601D5E8u, (4), (u32)((u32)635625472), (u32)((u32)635625472), (u32)((u32)635625472), (u32)((u32)635625472));
    library(0x0601D5DCu, (1), (u32)((u32)0));
    library(0x0601D4E0u, (2), (u32)((u32)16), (u32)((u32)0));
    library(0x0601D530u, (3), (u32)((u32)0x25E00000u), (u32)((u32)512), (u32)((u32)49152));
    library(0x0602A06Cu, (4), (u32)((u32)635510784), (u32)((u32)635510784), (u32)((u32)635510784), (u32)((u32)635510784));
    library(0x0602A060u, (1), (u32)((u32)0));
    library(0x0601D0FCu, (1), (u32)((u32)2));
    library(0x0601E524u, (3), (u32)((u32)(-64)), (u32)((u32)(-64)), (u32)((u32)(-64)));
    library(0x0602A208u, (1), (u32)((u32)0));
    library(0x0602A238u, (2), (u32)((u32)1), (u32)((u32)5));
    library(0x0602A238u, (2), (u32)((u32)0), (u32)((u32)4));
    (to_ = 0x25E2DFE0u);
    for ((i_ = 0); (i_ <= 31); (t1 = (u32)i_, (i_ = (s16)((s32)((u32)i_ + (u32)1))), (s16)t1))
    {
        w8s((u32)to_, (u32)0);
        (t2 = (u32)to_, (to_ = ((u32)to_ + 1u)), (u32)t2);
    }
    (map_ = 0x25E2E000u);
    for ((i_ = 0); (i_ <= 4095); (t3 = (u32)i_, (i_ = (s16)((s32)((u32)i_ + (u32)1))), (s16)t3))
    {
        w16s((u32)map_, (u32)1791);
        (t4 = (u32)map_, (map_ = ((u32)map_ + 2u)), (u32)t4);
    }
    (character_ = 0);
    (length_ = (s16)((s32)ranking_draw_kanji_text((u32)message_, (u32)635568128)));
    (x_ = 0);
    (y_ = 0);
    for ((i_ = 0); (i_ < length_); (t5 = (u32)i_, (i_ = (s16)((s32)((u32)i_ + (u32)1))), (s16)t5))
    {
        (t7 = (u32)((u16)(t6 = (u32)character_, (character_ = (s16)((s32)((u32)character_ + (u32)1))), (s16)t6)), t8 = (u32)((s32)library(0x0601D796u, (2), (u32)((u32)((u16)((s32)((u32)x_ + (u32)4)))), (u32)((u32)((u16)((s32)((u32)y_ + (u32)4)))))), ranking_put_kanji((u32)((u16)t7), (u32)((s32)t8)));
        (x_ = (s16)((s32)((u32)x_ + (u32)2)));
        if ((x_ > 31))
        {
            (x_ = 0);
            (y_ = (s16)((s32)((u32)y_ + (u32)2)));
        }
    }
    library(0x0601D0F0u, (2), (u32)((u32)635961342), (u32)((u32)32768));
    (s32)main_start_color_fade((u32)1, (u32)0, (u32)4096, (u32)2048, (u32)0, (u32)0);
    (s32)main_color_fade_task();
    (s32)main_send_palettes();
    w32s(0x060FFD30u, (u32)w32s(0x060FFD34u, (u32)w32s(0x060FFD40u, (u32)w32s(0x060FFD44u, (u32)0))));
    w16s(0x06039E04u, (u32)0);
    (s32)library(0x0601CB68u, (1), (u32)((u32)1835011));
    slSynch();
    library(0x0601D104u, (0));
    return 0;
}

/* 0602895C */
u32 ranking_save_failed_step(void)
{
    (s32)ranking_read_menu_pad();
    if (((~r16u(0x06039E02u)) & 256))
    {
        w16s(0x06039E04u, (u32)1);
    }
    return 0;
}

/* 06028994 */
u32 ranking_end_save_failed(void)
{
    s32 i_ = 0;
    u32 t1;
    for ((i_ = 0); (i_ < 32); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        (s32)ranking_menu_frame();
    }
    return 0;
}

/* 060289C0 */
u32 ranking_save_failed(void)
{
    ranking_init_save_failed();
    while ((!r16s(0x06039E04u)))
    {
        ranking_save_failed_step();
        (s32)ranking_menu_frame();
        if ((s32)main_soft_reset_asked())
        {
            w16s(0x06039E04u, (u32)(-1));
        }
    }
    ranking_end_save_failed();
    return 0;
}

/* 06028A24 */
u32 ranking_clear_screens(void)
{
    (s32)main_clear_color_fades();
    (s32)main_color_fade_task();
    (s32)main_send_palettes();
    ranking_clear_menu_pad();
    (s32)ranking_init_parts();
    w16s(0x060FFCE2u, (u32)0);
    w16s(0x060FFD90u, (u32)w16s(0x060FFD92u, (u32)0));
    w16s(0x060FFDACu, (u32)0);
    w16s(0x060FFDD0u, (u32)0);
    ranking_set_window_1((u32)0, (u32)0, (u32)319, (u32)223, (u32)160, (u32)112);
    ranking_set_window_2((u32)0, (u32)0, (u32)319, (u32)223, (u32)160, (u32)112);
    w16s(0x06039E00u, (u32)0);
    return 0;
}

/* 06028ADC */
u32 ranking_fill_text(u32 a0, u32 a1, u32 a2, u32 a3)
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

/* 06028B04 */
u32 ranking_put_picture_row(u32 a0, u32 a1, u32 a2, u32 a3)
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

/* 06028B30 */
u32 ranking_put_picture_256(u32 a0, u32 a1, u32 a2, u32 a3)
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

/* 06028B5C */
u32 ranking_clear_menu_pad(void)
{
    s32 i_ = 0;
    u32 t1;
    w16s(0x06039E22u, (u32)0);
    for ((i_ = 0); (i_ <= 6); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        w16u((u32)((u32)0x06039E10u + (u32)i_ * 2u), (u32)65535);
    }
    if ((r8u(0x0601C642u) && (r8u((u32)r32u(0x0601C63Cu)) == 2)))
    {
        w16u((u32)((u32)0x06039E10u + (u32)i_ * 2u), (u32)r16u(((u32)r32u(0x0601C63Cu) + 2u)));
    }
    else
    {
        w16u((u32)((u32)0x06039E10u + (u32)i_ * 2u), (u32)65535);
    }
    w16u(0x06039E02u, (u32)65535);
    return 0;
}

/* 06028BC8 */
u32 ranking_read_menu_pad(void)
{
    s32 menu_pad_history2_ = 0, i_ = 0, value_ = 0, value3_ = 0;
    u16 result_ = 0, value2_ = 0;
    s16 menu_pad_history3_ = 0;
    u32 t1;
    (menu_pad_history2_ = (s32)((u32)r16u((u32)((u32)0x06039E22u)) - (u32)1));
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
    w16u(0x06039E26u, (u32)result_);
    w16u(0x06039E02u, (u32)((~r16s((u32)((u32)((u32)0x06039E10u) + (u32)menu_pad_history2_ * 2u))) | result_));
    (menu_pad_history3_ = (s16)r16u((u32)((u32)0x06039E22u)));
    w16u((u32)((u32)0x06039E22u), (u32)((s32)((u32)menu_pad_history3_ + (u32)1)));
    w16s((u32)((u32)((u32)0x06039E10u) + (u32)((u16)menu_pad_history3_) * 2u), (u32)result_);
    w16u((u32)((u32)0x06039E22u), (u32)(((s32)((u32)menu_pad_history3_ + (u32)1)) & 7));
    (value2_ = 0u);
    for ((i_ = 0); (i_ <= 7); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        (value2_ = (u16)(value2_ | r16s((u32)((u32)((u32)0x06039E10u) + (u32)i_ * 2u))));
    }
    (value3_ = menu_pad_history2_);
    (value_ = (s32)((u32)value3_ * (u32)2));
    (result_ = (u16)((~r16s((u32)((u32)((u32)((u32)((u32)0x06039E10u)) + (u32)value_)))) | result_));
    (result_ = (u16)(value2_ & result_));
    return (u32)((s32)result_);
    return 0;
}

/* 06028C74 */
u32 ranking_print_hex_4(u32 a0, u32 a1)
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

/* 06028D18 */
u32 ranking_print_hex_8(u32 a0, u32 a1)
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

/* 06028E68 */
u32 ranking_print_decimal(u32 a0, u32 a1)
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

/* 06028F18 */
u32 ranking_print_decimal_fixed(u32 a0, u32 a1)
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

/* 06028FCC */
u32 ranking_menu_frame(void)
{
    u32 t1, t2;
    (s32)ranking_part_task();
    (s32)ranking_draw_parts();
    (s32)main_color_fade_task();
    (s32)main_send_palettes();
    (s32)main_sound_task();
    (s32)main_voice_task();
    slSynch();
    (t1 = 0x06039E00u, t2 = (u32)r16s(t1), w16s(t1, (u32)((s32)((u32)((s16)t2) + (u32)1))), (s16)t2);
    return 0;
}

/* 0602902C */
u32 ranking_rotate_matrix(u32 a0, u32 a1)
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

/* 060291E0 */
u32 ranking_kanji_place(u32 a0, u32 a1)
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

/* 06029250 */
u32 ranking_draw_kanji(u32 a0, u32 a1)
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
    ranking_kanji_place((u32)(fp + 0u), (u32)(fp + 4u));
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

/* 06029380 */
u32 ranking_draw_kanji_256(u32 a0, u32 a1)
{
    const u32 fp = guest_sp -= 8u;
    u32 character_ = 0, to_ = 0, line_ = 0, p_ = 0;
    s32 x_ = 0, y_ = 0, mask_ = 0;
    u32 t1, t2, t3;
    (character_ = (u32)a0);
    (to_ = (u32)a1);
    w32s((fp + 0u), (u32)r8u((u32)character_));
    w32s((fp + 4u), (u32)((s32)((u32)r16u((u32)((u32)character_)) - (u32)((s32)((u32)r32s((fp + 0u)) << 8)))));
    ranking_kanji_place((u32)(fp + 0u), (u32)(fp + 4u));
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

/* 06029460 */
u32 ranking_put_kanji_16(u32 a0, u32 a1)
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

/* 06029494 */
u32 ranking_put_kanji_256(u32 a0, u32 a1)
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

/* 060294BC */
u32 ranking_draw_kanji_text(u32 a0, u32 a1)
{
    u32 to_ = 0;
    s32 value_ = 0, result_ = 0;
    u32 t1;
    (to_ = (u32)a0);
    (value_ = (s32)a1);
    (result_ = 0);
    while (r8u((u32)to_))
    {
        ranking_draw_kanji((u32)to_, (u32)value_);
        (value_ = (s32)((u32)value_ + (u32)128));
        (to_ = ((u32)to_ + 2u));
        (t1 = (u32)result_, (result_ = (s32)((u32)result_ + (u32)1)), (s32)t1);
    }
    return (u32)result_;
    return 0;
}

/* 0602950C */
u32 ranking_set_window_1(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)
{
    s16 left_ = 0, top_ = 0, right_ = 0, bottom_ = 0, middle_x_ = 0, y_ = 0;
    (left_ = (s16)a0);
    (top_ = (s16)a1);
    (right_ = (s16)a2);
    (bottom_ = (s16)a3);
    (middle_x_ = (s16)a4);
    (y_ = (s16)a5);
    w16s((u32)((u32)0x06039E30u), (u32)left_);
    w16s((u32)((u32)0x06039E30u + 2u), (u32)top_);
    w16s((u32)((u32)0x06039E30u + 4u), (u32)right_);
    w16s((u32)((u32)0x06039E30u + 6u), (u32)bottom_);
    w16s((u32)((u32)0x06039E30u + 8u), (u32)middle_x_);
    w16s((u32)((u32)0x06039E30u + 10u), (u32)y_);
    return 0;
}

/* 0602953C */
u32 ranking_set_window_2(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)
{
    s16 which_ = 0, value_ = 0, amount_ = 0, mode_ = 0, extra_ = 0, extra2_ = 0;
    (which_ = (s16)a0);
    (value_ = (s16)a1);
    (amount_ = (s16)a2);
    (mode_ = (s16)a3);
    (extra_ = (s16)a4);
    (extra2_ = (s16)a5);
    w16s((u32)((u32)0x06039E30u + 12u), (u32)which_);
    w16s((u32)((u32)0x06039E30u + 14u), (u32)value_);
    w16s((u32)((u32)0x06039E30u + 16u), (u32)amount_);
    w16s((u32)((u32)0x06039E30u + 18u), (u32)mode_);
    w16s((u32)((u32)0x06039E30u + 20u), (u32)extra_);
    w16s((u32)((u32)0x06039E30u + 22u), (u32)extra2_);
    return 0;
}

/* 06029570 */
u32 ranking_init_parts(void)
{
    s32 i_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7, t8;
    for ((i_ = 0); (i_ <= 63); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        w16s((u32)((u32)0x06037600u + (u32)i_ * 160u), (u32)0);
        w16s(((u32)((u32)0x06037600u + (u32)i_ * 160u) + 2u), (u32)0);
        w16s(((u32)((u32)0x06037600u + (u32)i_ * 160u) + 6u), (u32)0);
        w32s(((u32)((u32)0x06037600u + (u32)i_ * 160u) + 8u), (u32)0);
        w32s((((u32)((u32)0x06037600u + (u32)i_ * 160u) + 8u) + 4u), (u32)0);
        w32s((((u32)((u32)0x06037600u + (u32)i_ * 160u) + 8u) + 8u), (u32)0);
        w32s(((u32)((u32)0x06037600u + (u32)i_ * 160u) + 20u), (u32)0);
        w32s((((u32)((u32)0x06037600u + (u32)i_ * 160u) + 20u) + 4u), (u32)0);
        w32s((((u32)((u32)0x06037600u + (u32)i_ * 160u) + 20u) + 8u), (u32)0);
        w16s(((u32)((u32)0x06037600u + (u32)i_ * 160u) + 56u), (u32)0);
        w16s((((u32)((u32)0x06037600u + (u32)i_ * 160u) + 56u) + 2u), (u32)0);
        w16s((((u32)((u32)0x06037600u + (u32)i_ * 160u) + 56u) + 4u), (u32)0);
        w32s(((u32)((u32)0x06037600u + (u32)i_ * 160u) + 32u), (u32)0);
        w32s((((u32)((u32)0x06037600u + (u32)i_ * 160u) + 32u) + 4u), (u32)0);
        w32s((((u32)((u32)0x06037600u + (u32)i_ * 160u) + 32u) + 8u), (u32)0);
        w16s(((u32)((u32)0x06037600u + (u32)i_ * 160u) + 64u), (u32)0);
        w16s((((u32)((u32)0x06037600u + (u32)i_ * 160u) + 64u) + 2u), (u32)0);
        w16s((((u32)((u32)0x06037600u + (u32)i_ * 160u) + 64u) + 4u), (u32)0);
        w32s(((u32)((u32)0x06037600u + (u32)i_ * 160u) + 44u), (u32)0);
        w32s((((u32)((u32)0x06037600u + (u32)i_ * 160u) + 44u) + 4u), (u32)0);
        w32s((((u32)((u32)0x06037600u + (u32)i_ * 160u) + 44u) + 8u), (u32)0);
        w16u(((u32)((u32)0x06037600u + (u32)i_ * 160u) + 62u), (u32)0);
        w8u(((u32)((u32)0x06037600u + (u32)i_ * 160u) + 70u), (u32)0);
        w8s(((u32)((u32)0x06037600u + (u32)i_ * 160u) + 71u), (u32)0);
        w8s(((u32)((u32)0x06037600u + (u32)i_ * 160u) + 72u), (u32)0);
        w8s(((u32)((u32)0x06037600u + (u32)i_ * 160u) + 73u), (u32)0);
        w8u(((u32)((u32)0x06037600u + (u32)i_ * 160u) + 74u), (u32)0);
        w8u(((u32)((u32)0x06037600u + (u32)i_ * 160u) + 75u), (u32)0);
        w16s(((u32)((u32)0x06037600u + (u32)i_ * 160u) + 76u), (u32)0);
        w16u(((u32)((u32)0x06037600u + (u32)i_ * 160u) + 78u), (u32)0);
        w16u(((u32)((u32)0x06037600u + (u32)i_ * 160u) + 80u), (u32)0);
        w16s(((u32)((u32)0x06037600u + (u32)i_ * 160u) + 82u), (u32)0);
        w16s(((u32)((u32)0x06037600u + (u32)i_ * 160u) + 84u), (u32)0);
        w32s(((u32)((u32)0x06037600u + (u32)i_ * 160u) + 88u), (u32)0);
        w16s(((u32)((u32)0x06037600u + (u32)i_ * 160u) + 86u), (u32)0);
        w16s(((u32)((u32)0x06037600u + (u32)i_ * 160u) + 92u), (u32)0);
        (t4 = (u32)(t3 = (u32)(t2 = (u32)w16s((u32)((u32)((u32)((u32)0x06037600u + (u32)i_ * 160u) + 144u) + 6u), (u32)0), w16s((u32)((u32)((u32)((u32)0x06037600u + (u32)i_ * 160u) + 144u) + 4u), t2)), w16s((u32)((u32)((u32)((u32)0x06037600u + (u32)i_ * 160u) + 144u) + 2u), t3)), w16s((u32)((u32)((u32)((u32)0x06037600u + (u32)i_ * 160u) + 144u)), t4));
        (t7 = (u32)(t6 = (u32)(t5 = (u32)w16s((u32)((u32)((u32)((u32)0x06037600u + (u32)i_ * 160u) + 144u) + 14u), (u32)0), w16s((u32)((u32)((u32)((u32)0x06037600u + (u32)i_ * 160u) + 144u) + 12u), t5)), w16s((u32)((u32)((u32)((u32)0x06037600u + (u32)i_ * 160u) + 144u) + 10u), t6)), w16s((u32)((u32)((u32)((u32)0x06037600u + (u32)i_ * 160u) + 144u) + 8u), t7));
    }
    w8u(0x06039E48u, (u32)64);
    for ((i_ = 0); (i_ <= 63); (t8 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t8))
    {
        w8s((u32)((u32)0x060375C0u + (u32)i_), (u32)i_);
    }
    return 0;
}

/* 06029698 */
u32 ranking_run_part(u32 a0, u32 a1)
{
    s32 routine_ = 0, number_ = 0;
    (routine_ = (s32)a0);
    (number_ = (s32)a1);
    call_at((u32)((u32)routine_), (u32)number_, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    return 0;
}

/* 060296AC */
u32 ranking_make_part_matrices(void)
{
    const u32 fp = guest_sp -= 3088u;
    s8 i_ = 0, number_ = 0;
    u32 t1;
    (s32)slPushMatrix();
    for ((i_ = 0); (i_ <= 63); (t1 = (u32)i_, (i_ = (s8)((s32)((u32)i_ + (u32)1))), (s8)t1))
    {
        if ((((r16s((u32)((u32)0x06037600u + (u32)i_ * 160u)) & 1) && (r16s((u32)((u32)0x06037600u + (u32)i_ * 160u)) & 2)) && (r16s((u32)((u32)0x06037600u + (u32)i_ * 160u)) < 0)))
        {
            library(0x0601EF32u, (1), (u32)((u32)0));
            (number_ = (s8)i_);
            do
            {
                if (r8u(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 74u)))
                {
                    slLoadMatrix((u32)((u32)((u32)(fp + 0u) + (u32)r8u(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 75u)) * 48u)));
                }
                else
                {
                    if ((r16s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 2u)) & 1))
                    {
                        slLoadMatrix((u32)((u32)((u32)0x06037600u + (u32)r8u(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 75u)) * 160u) + 96u));
                    }
                }
                if ((r16s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 2u)) < 0))
                {
                    library(0x0602E5A4u, (3), (u32)((u32)((s32)((u32)((s32)((u32)r16s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 56u)) << 16)) + (u32)r32s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 8u))))), (u32)((u32)((s32)((u32)((s32)((u32)r16s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 56u) + 2u)) << 16)) + (u32)r32s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 8u) + 4u))))), (u32)((u32)((s32)((u32)((s32)((u32)r16s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 56u) + 4u)) << 16)) + (u32)r32s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 8u) + 8u))))));
                }
                else
                {
                    slTranslate((u32)((s32)((u32)((s32)((u32)r16s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 56u)) << 16)) + (u32)r32s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 8u)))), (u32)((s32)((u32)((s32)((u32)r16s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 56u) + 2u)) << 16)) + (u32)r32s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 8u) + 4u)))), (u32)((s32)((u32)((s32)((u32)r16s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 56u) + 4u)) << 16)) + (u32)r32s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 8u) + 8u)))));
                }
                if ((((s8)r16s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 2u))) < 0))
                {
                    library(0x0602E600u, (1), (u32)((u32)0));
                }
                (s32)ranking_rotate_matrix((u32)r16u(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 62u)), (u32)((u32)((u32)0x06037600u + (u32)number_ * 160u) + 64u));
                slTranslate((u32)((s32)(0u - (u32)((s32)((u32)r16s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 56u)) << 16)))), (u32)((s32)(0u - (u32)((s32)((u32)r16s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 56u) + 2u)) << 16)))), (u32)((s32)(0u - (u32)((s32)((u32)r16s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 56u) + 4u)) << 16)))));
                if ((r8u(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 75u)) == 255))
                {
                    library(0x0602E638u, (1), (u32)((u32)(fp + 3072u)));
                    slMultiMatrix((u32)((u32)((u32)0x06037600u + (u32)number_ * 160u) + 96u));
                    library(0x0602E5A4u, (3), (u32)((u32)r32s((fp + 3072u))), (u32)((u32)r32s((fp + 3076u))), (u32)((u32)r32s((fp + 3080u))));
                }
                slGetMatrix((u32)((u32)((u32)0x06037600u + (u32)number_ * 160u) + 96u));
                slGetMatrix((u32)((u32)((u32)(fp + 0u) + (u32)r8u(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 74u)) * 48u)));
                (number_ = r8s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 73u)));
            }
            while ((number_ >= 0));
        }
    }
    (s32)slPopMatrix();
    guest_sp = fp + 3088u;
    return 0;
}

/* 060298FC */
u32 ranking_part_task(void)
{
    s32 i_ = 0, j_ = 0;
    u32 t1, t2, t3;
    (i_ = 0);
    for ((j_ = 0); (j_ <= 63); (t1 = (u32)j_, (j_ = (s32)((u32)j_ + (u32)1)), (s32)t1))
    {
        if ((!(r16s((u32)((u32)0x06037600u + (u32)j_ * 160u)) & 1)))
        {
            w8s((u32)((u32)0x060375C0u + (u32)i_), (u32)j_);
            (t2 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t2);
        }
    }
    w8u(0x06039E48u, (u32)i_);
    for ((i_ = 0); (i_ <= 63); (t3 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t3))
    {
        if (((r16s((u32)((u32)0x06037600u + (u32)i_ * 160u)) & 1) && (r16s((u32)((u32)0x06037600u + (u32)i_ * 160u)) & 2)))
        {
            ranking_run_part((u32)r32s((u32)((u32)0x06030D50u + (u32)r16u(((u32)((u32)0x06037600u + (u32)i_ * 160u) + 4u)) * 4u)), (u32)i_);
        }
    }
    ranking_make_part_matrices();
    return 0;
}

/* 0602999C */
u32 ranking_free_part(u32 a0)
{
    s8 part_ = 0;
    (part_ = (s8)a0);
    while ((part_ >= 0))
    {
        w16s((u32)((u32)0x06037600u + (u32)part_ * 160u), (u32)0);
        (part_ = r8s(((u32)((u32)0x06037600u + (u32)part_ * 160u) + 73u)));
    }
    return 0;
}

/* 060299CC */
u32 ranking_fill_parts(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)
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
        w16s((u32)((u32)0x06037600u + (u32)number_ * 160u), (u32)flags_);
        w16s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 2u), (u32)0);
        w16u(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 4u), (u32)kind_);
        w16s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 6u), (u32)0);
        w32s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 8u), (u32)r32s((u32)place_));
        w32s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 8u) + 4u), (u32)r32s(((u32)place_ + 4u)));
        w32s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 8u) + 8u), (u32)r32s(((u32)place_ + 8u)));
        (t3 = (u32)(t2 = (u32)w32s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 20u) + 8u), (u32)0), w32s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 20u) + 4u), t2)), w32s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 20u), t3));
        (t5 = (u32)(t4 = (u32)w16s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 56u) + 4u), (u32)0), w16s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 56u) + 2u), t4)), w16s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 56u), t5));
        (t7 = (u32)(t6 = (u32)w32s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 32u) + 8u), (u32)0), w32s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 32u) + 4u), t6)), w32s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 32u), t7));
        (t9 = (u32)(t8 = (u32)w32s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 44u) + 8u), (u32)65536), w32s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 44u) + 4u), t8)), w32s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 44u), t9));
        (t11 = (u32)(t10 = (u32)w16s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 64u) + 4u), (u32)0), w16s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 64u) + 2u), t10)), w16s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 64u), t11));
        w16u(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 62u), (u32)0);
        w8u(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 70u), (u32)r8s((u32)((u32)0x06030D90u + (u32)kind_)));
        w8s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 71u), (u32)first_);
        w8s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 72u), (u32)before_);
        w8s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 73u), (u32)r8s((u32)((u32)numbers_ + (u32)at_)));
        (t13 = (u32)(t12 = (u32)i_, (i_ = (s8)((s32)((u32)i_ + (u32)1))), (s8)t12), w8u(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 74u), t13));
        w8u(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 75u), (u32)0);
        w16s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 76u), (u32)0);
        w16u(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 80u), (u32)0);
        w16s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 82u), (u32)0);
        w16s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 84u), (u32)0);
        w32s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 88u), (u32)65535);
        w16s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 86u), (u32)0);
        w16s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 92u), (u32)argument_);
        (t16 = (u32)(t15 = (u32)(t14 = (u32)w16s((u32)((u32)((u32)((u32)0x06037600u + (u32)number_ * 160u) + 144u) + 6u), (u32)0), w16s((u32)((u32)((u32)((u32)0x06037600u + (u32)number_ * 160u) + 144u) + 4u), t14)), w16s((u32)((u32)((u32)((u32)0x06037600u + (u32)number_ * 160u) + 144u) + 2u), t15)), w16s((u32)((u32)((u32)((u32)0x06037600u + (u32)number_ * 160u) + 144u)), t16));
        (t19 = (u32)(t18 = (u32)(t17 = (u32)w16s((u32)((u32)((u32)((u32)0x06037600u + (u32)number_ * 160u) + 144u) + 14u), (u32)0), w16s((u32)((u32)((u32)((u32)0x06037600u + (u32)number_ * 160u) + 144u) + 12u), t17)), w16s((u32)((u32)((u32)((u32)0x06037600u + (u32)number_ * 160u) + 144u) + 10u), t18)), w16s((u32)((u32)((u32)((u32)0x06037600u + (u32)number_ * 160u) + 144u) + 8u), t19));
        (flags_ = (flags_ & 65533));
        (before_ = (s8)number_);
    }
    w8s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 73u), (u32)(-1));
    return last;
}

/* 06029B84 */
u32 ranking_new_part_from(u32 a0, u32 a1, u32 a2, u32 a3)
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
    if ((r8u((u32)((u32)((u32)0x06030D90u) + (u32)part_count_)) > r8u(0x06039E48u)))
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
        (free_part3_ = (s8)((s32)((u32)r8u(0x06039E48u) - (u32)r8u((u32)((u32)((u32)0x06030D90u) + (u32)part_count_)))));
    }
    (free_part2_ = r8s((u32)((u32)0x060375C0u + (u32)free_part3_)));
    (s32)ranking_fill_parts((u32)part_count_, (u32)value2_, (u32)((s16)amount_), (u32)0x060375C0u, (u32)((u8)free_part3_), (u32)((s8)r8u((u32)((u32)((u32)0x06030D90u) + (u32)part_count_))));
    (t1 = 0x06039E48u, w8u(t1, (u32)((s32)((u32)r8u(t1) - (u32)r8u((u32)((u32)((u32)0x06030D90u) + (u32)part_count_))))));
    if ((!mode_))
    {
        if (r8u(0x06039E48u))
        {
            (free_part3_ = (s8)((s32)r8u((u32)((u32)((u32)0x06030D90u) + (u32)part_count_))));
            for ((i_ = 0); (i_ < r8u(0x06039E48u)); (t2 = (u32)i_, (i_ = (s8)((s32)((u32)i_ + (u32)1))), (s8)t2))
            {
                (free_part4_ = (s32)free_part3_);
                (t3 = (u32)free_part3_, (free_part3_ = (s8)((s32)((u32)free_part3_ + (u32)1))), (s8)t3);
                w8s((u32)((u32)0x060375C0u + (u32)i_), (u32)r8s((u32)((u32)0x060375C0u + (u32)free_part4_)));
            }
        }
    }
    (value_ = (s8)free_part2_);
    (result_ = (s32)value_);
    return (u32)result_;
    return 0;
}

/* 06029C44 */
u32 ranking_new_part(u32 a0, u32 a1, u32 a2, u32 a3)
{
    u8 kind_ = 0, the_end_ = 0;
    s32 position_ = 0;
    u16 argument_ = 0;
    (kind_ = (u8)a0);
    (position_ = (s32)a1);
    (argument_ = (u16)a2);
    (the_end_ = (u8)a3);
    (s32)ranking_new_part_from((u32)kind_, (u32)position_, (u32)argument_, (u32)the_end_);
    return 0;
}

/* 06029C60 */
u32 ranking_new_part_of(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4)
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
    if ((count_ > r8u(0x06039E48u)))
    {
        return (u32)(-1);
    }
    (at_ = 0);
    if (from_end_)
    {
        (at_ = (s8)((s32)((u32)r8u(0x06039E48u) - (u32)count_)));
    }
    (first_ = r8s((u32)((u32)0x060375C0u + (u32)at_)));
    (s32)ranking_fill_parts((u32)kind_, (u32)place_, (u32)((s16)argument_), (u32)0x060375C0u, (u32)((u8)at_), (u32)((s8)count_));
    (t1 = 0x06039E48u, w8u(t1, (u32)((s32)((u32)r8u(t1) - (u32)count_))));
    if (((!from_end_) && r8u(0x06039E48u)))
    {
        (at_ = (s8)count_);
        for ((i_ = 0); (i_ < r8u(0x06039E48u)); (t2 = (u32)i_, (i_ = (s8)((s32)((u32)i_ + (u32)1))), (s8)t2))
        {
            (t4 = (u32)r8s((u32)((u32)0x060375C0u + (u32)(t3 = (u32)at_, (at_ = (s8)((s32)((u32)at_ + (u32)1))), (s8)t3))), w8s((u32)((u32)0x060375C0u + (u32)i_), t4));
        }
    }
    return (u32)((s32)first_);
    return 0;
}

/* 06029D08 */
u32 ranking_draw_part(u32 a0)
{
    const u32 fp = guest_sp -= 72u;
    s8 number_ = 0;
    u32 models_ = 0, p_ = 0;
    s32 model_ = 0, shape_ = 0;
    (number_ = (s8)a0);
    while ((number_ >= 0))
    {
        if ((r16s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 76u)) >= 0))
        {
            library(0x0601EF32u, (1), (u32)((u32)0));
            if ((((s8)r16s((u32)((u32)0x06037600u + (u32)number_ * 160u))) < 0))
            {
                w32s((u32)((u32)(fp + 0u)), (u32)((s32)((u32)r32s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 96u) + 36u)) + (u32)r32s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 32u)))));
                w32s((u32)((u32)(fp + 0u) + 4u), (u32)((s32)((u32)r32s(((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 96u) + 36u) + 4u)) + (u32)r32s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 32u) + 4u)))));
                w32s((u32)((u32)(fp + 0u) + 8u), (u32)((s32)((u32)r32s(((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 96u) + 36u) + 8u)) + (u32)r32s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 32u) + 8u)))));
                w32s((u32)((u32)(fp + 0u) + 12u), (u32)r32s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 88u)));
                w16u((fp + 56u), (u32)((s32)((u32)r16u(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 78u)) + (u32)r16u(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 80u)))));
                w16u((fp + 58u), (u32)(((s32)((u32)(r16s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 82u)) & 4) << 6)) | 4224));
                w16u((fp + 60u), (u32)r16s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 84u)));
                w16u((fp + 62u), (u32)0);
                w16u((fp + 64u), (u32)((r16s((u32)((u32)0x06037594u + (u32)((((u16)r16s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 82u))) >> 8) & 15) * 2u)) | ((s32)((u32)(r16s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 82u)) & 3) << 4))) | 2));
                switch ((r16s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 2u)) & 768))
                {
                    case 0:
                        (s32)draw_sprite_by(1, 1, (int)(-1), 0, 0x0602E876u, (u32)(fp + 0u), (u32)(fp + 56u), (u32)r16s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 86u)));
                        break;
                        ;
                    case 256:
                        w32s((u32)((u32)(fp + 0u) + 8u), (u32)((s32)library(0x0601E59Cu, (2), (u32)((u32)(fp + 0u)), (u32)((u32)(fp + 48u)))));
                        w32s((u32)((u32)(fp + 0u)), (u32)((s32)((u32)r32s((u32)((u32)(fp + 48u))) << 16)));
                        w32s((u32)((u32)(fp + 0u) + 4u), (u32)((s32)((u32)r32s((u32)((u32)(fp + 48u) + 4u)) << 16)));
                        draw_sprite_by(2, 8, (int)(-1), 0, 0x0602E774u, (u32)(fp + 0u), (u32)(fp + 56u), (u32)r16s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 86u)));
                        break;
                        ;
                    case 512:
                        w32s((u32)((u32)(fp + 0u) + 12u), (u32)((s32)(0u - (u32)r32s((u32)((u32)(fp + 0u) + 12u)))));
                        draw_sprite_by(3, 8, (int)(-1), 0, 0x0602E774u, (u32)(fp + 0u), (u32)(fp + 56u), (u32)r16s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 86u)));
                        break;
                        ;
                    case 768:
                        draw_sprite_by(4, 8, (int)(-1), 0, 0x0602E774u, (u32)(fp + 0u), (u32)(fp + 56u), (u32)r16s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 86u)));
                        break;
                        ;
                }
            }
            else
            {
                slMultiMatrix((u32)((u32)((u32)0x06037600u + (u32)number_ * 160u) + 96u));
                slTranslate((u32)r32s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 32u)), (u32)r32s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 32u) + 4u)), (u32)r32s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 32u) + 8u)));
                slScale((u32)r32s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 44u)), (u32)r32s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 44u) + 4u)), (u32)r32s((((u32)((u32)0x06037600u + (u32)number_ * 160u) + 44u) + 8u)));
                (model_ = (s32)((u32)r16u(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 78u)) + (u32)r16u(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 80u))));
                (p_ = (u32)(0x6056000u + (u32)model_ * 4u));
                if ((r16s((u32)((u32)0x06037600u + (u32)number_ * 160u)) & 2048))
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
        (number_ = r8s(((u32)((u32)0x06037600u + (u32)number_ * 160u) + 73u)));
    }
    guest_sp = fp + 72u;
    return 0;
}

/* 06029F28 */
u32 ranking_draw_parts(void)
{
    s8 i_ = 0;
    u32 t1, t2;
    (s32)slPushMatrix();
    (s32)library(0x0602EAF0u, (7), (u32)((u32)r16s((u32)((u32)0x06039E30u))), (u32)((u32)r16s((u32)((u32)0x06039E30u + 2u))), (u32)((u32)r16s((u32)((u32)0x06039E30u + 4u))), (u32)((u32)r16s((u32)((u32)0x06039E30u + 6u))), (u32)((u32)r16s(0x060FFC70u)), (u32)((u32)r16s((u32)((u32)0x06039E30u + 8u))), (u32)((u32)r16s((u32)((u32)0x06039E30u + 10u))));
    for ((i_ = 0); (i_ <= 63); (t1 = (u32)i_, (i_ = (s8)((s32)((u32)i_ + (u32)1))), (s8)t1))
    {
        if (((((r16s((u32)((u32)0x06037600u + (u32)i_ * 160u)) & 1) && (r16s((u32)((u32)0x06037600u + (u32)i_ * 160u)) & 2)) && (r16s((u32)((u32)0x06037600u + (u32)i_ * 160u)) < 0)) && (!(r16s((u32)((u32)0x06037600u + (u32)i_ * 160u)) & 2048))))
        {
            ranking_draw_part((u32)i_);
        }
    }
    (s32)library(0x0602EAF0u, (7), (u32)((u32)r16s((u32)((u32)0x06039E30u + 12u))), (u32)((u32)r16s((u32)((u32)0x06039E30u + 14u))), (u32)((u32)r16s((u32)((u32)0x06039E30u + 16u))), (u32)((u32)r16s((u32)((u32)0x06039E30u + 18u))), (u32)((u32)r16s(0x060FFC70u)), (u32)((u32)r16s((u32)((u32)0x06039E30u + 20u))), (u32)((u32)r16s((u32)((u32)0x06039E30u + 22u))));
    for ((i_ = 0); (i_ <= 63); (t2 = (u32)i_, (i_ = (s8)((s32)((u32)i_ + (u32)1))), (s8)t2))
    {
        if (((((r16s((u32)((u32)0x06037600u + (u32)i_ * 160u)) & 1) && (r16s((u32)((u32)0x06037600u + (u32)i_ * 160u)) & 2)) && (r16s((u32)((u32)0x06037600u + (u32)i_ * 160u)) < 0)) && (r16s((u32)((u32)0x06037600u + (u32)i_ * 160u)) & 2048)))
        {
            ranking_draw_part((u32)i_);
        }
    }
    (s32)slPopMatrix();
    return 0;
}
