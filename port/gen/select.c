/* Made by port/tools/translate.py from match/: change that, not this. */
#include "game.h"
#include "english.h"
#include "select.h"
#include "main.h"

/* 06026000 */
u32 select_select_main(void)
{
    select_select_loop();
    return 0;
}

/* 06026018 */
u32 select_select_loop(void)
{
    w32s(0x060FFC3Cu, (u32)0x060B0000u);
    w8s(0x060FFC12u, (u32)1);
    (s32)main_sound_reset_requests();
    (s32)main_music_play((u32)0);
    if ((r16u(0x06023632u) && (r16s(0x06023522u) < 0)))
    {
        (s32)select_navigator_menu();
    }
    else
    {
        (s32)select_stage_menu();
    }
    if ((r16s(0x0603C564u) < 0))
    {
        w16s(0x06022518u, (u32)(-1));
    }
    else
    {
        w16s(0x06022518u, (u32)0);
    }
    (s32)main_music_fade_out((u32)0);
    select_menu_frame();
    select_menu_frame();
    return 0;
}

/* 060260B8 */
u32 select_select_main_2(void)
{
    select_select_main();
    return 0;
}

/* 060260D0 */
u32 select_clear_screens(void)
{
    (s32)main_clear_color_fades();
    (s32)main_color_fade_task();
    (s32)main_send_palettes();
    select_clear_menu_pad();
    (s32)select_init_parts();
    w16s(0x060FFCE2u, (u32)0);
    w16s(0x060FFD90u, (u32)w16s(0x060FFD92u, (u32)0));
    w16s(0x060FFDACu, (u32)0);
    w16s(0x060FFDD0u, (u32)0);
    select_set_window_1((u32)0, (u32)0, (u32)319, (u32)223, (u32)160, (u32)112);
    select_set_window_2((u32)0, (u32)0, (u32)319, (u32)223, (u32)160, (u32)112);
    w16s(0x0603C560u, (u32)0);
    return 0;
}

/* 06026188 */
u32 select_fill_text(u32 a0, u32 a1, u32 a2, u32 a3)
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

/* 060261B0 */
u32 select_put_picture_row(u32 a0, u32 a1, u32 a2, u32 a3)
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

/* 060261DC */
u32 select_put_picture_256(u32 a0, u32 a1, u32 a2, u32 a3)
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

/* 06026208 */
u32 select_clear_menu_pad(void)
{
    s32 i_ = 0;
    u32 t1;
    w16s(0x0603C582u, (u32)0);
    for ((i_ = 0); (i_ <= 6); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        w16u((u32)((u32)0x0603C570u + (u32)i_ * 2u), (u32)65535);
    }
    if ((r8u(0x0601C642u) && (r8u((u32)r32u(0x0601C63Cu)) == 2)))
    {
        w16u((u32)((u32)0x0603C570u + (u32)i_ * 2u), (u32)r16u(((u32)r32u(0x0601C63Cu) + 2u)));
    }
    else
    {
        w16u((u32)((u32)0x0603C570u + (u32)i_ * 2u), (u32)65535);
    }
    w16u(0x0603C562u, (u32)65535);
    return 0;
}

/* 06026274 */
u32 select_read_menu_pad(void)
{
    s32 menu_pad_history2_ = 0, i_ = 0, value_ = 0, value3_ = 0;
    u16 result_ = 0, value2_ = 0;
    s16 menu_pad_history3_ = 0;
    u32 t1;
    (menu_pad_history2_ = (s32)((u32)r16u((u32)((u32)0x0603C582u)) - (u32)1));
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
    w16u(0x0603C586u, (u32)result_);
    w16u(0x0603C562u, (u32)((~r16s((u32)((u32)((u32)0x0603C570u) + (u32)menu_pad_history2_ * 2u))) | result_));
    (menu_pad_history3_ = (s16)r16u((u32)((u32)0x0603C582u)));
    w16u((u32)((u32)0x0603C582u), (u32)((s32)((u32)menu_pad_history3_ + (u32)1)));
    w16s((u32)((u32)((u32)0x0603C570u) + (u32)((u16)menu_pad_history3_) * 2u), (u32)result_);
    w16u((u32)((u32)0x0603C582u), (u32)(((s32)((u32)menu_pad_history3_ + (u32)1)) & 7));
    (value2_ = 0u);
    for ((i_ = 0); (i_ <= 7); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        (value2_ = (u16)(value2_ | r16s((u32)((u32)((u32)0x0603C570u) + (u32)i_ * 2u))));
    }
    (value3_ = menu_pad_history2_);
    (value_ = (s32)((u32)value3_ * (u32)2));
    (result_ = (u16)((~r16s((u32)((u32)((u32)((u32)((u32)0x0603C570u)) + (u32)value_)))) | result_));
    (result_ = (u16)(value2_ & result_));
    return (u32)((s32)result_);
    return 0;
}

/* 06026320 */
u32 select_print_hex_4(u32 a0, u32 a1)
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

/* 060263C4 */
u32 select_print_hex_8(u32 a0, u32 a1)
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

/* 06026514 */
u32 select_print_decimal(u32 a0, u32 a1)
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

/* 060265C4 */
u32 select_print_decimal_fixed(u32 a0, u32 a1)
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

/* 06026678 */
u32 select_menu_frame(void)
{
    u32 t1, t2;
    (s32)select_part_task();
    (s32)select_draw_parts();
    (s32)main_color_fade_task();
    (s32)main_send_palettes();
    (s32)main_sound_task();
    (s32)main_voice_task();
    slSynch();
    (t1 = 0x0603C560u, t2 = (u32)r16s(t1), w16s(t1, (u32)((s32)((u32)((s16)t2) + (u32)1))), (s16)t2);
    return 0;
}

/* 060266D8 */
u32 select_rotate_matrix(u32 a0, u32 a1)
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

/* 0602688C */
u32 select_kanji_place(u32 a0, u32 a1)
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

/* 060268FC */
u32 select_draw_kanji(u32 a0, u32 a1)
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
    select_kanji_place((u32)(fp + 0u), (u32)(fp + 4u));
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

/* 06026A2C */
u32 select_draw_kanji_256(u32 a0, u32 a1)
{
    const u32 fp = guest_sp -= 8u;
    u32 character_ = 0, to_ = 0, line_ = 0, p_ = 0;
    s32 x_ = 0, y_ = 0, mask_ = 0;
    u32 t1, t2, t3;
    (character_ = (u32)a0);
    (to_ = (u32)a1);
    w32s((fp + 0u), (u32)r8u((u32)character_));
    w32s((fp + 4u), (u32)((s32)((u32)r16u((u32)((u32)character_)) - (u32)((s32)((u32)r32s((fp + 0u)) << 8)))));
    select_kanji_place((u32)(fp + 0u), (u32)(fp + 4u));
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

/* 06026B0C */
u32 select_put_kanji_16(u32 a0, u32 a1)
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

/* 06026B40 */
u32 select_put_kanji_256(u32 a0, u32 a1)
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

/* 06026B68 */
u32 select_draw_kanji_text(u32 a0, u32 a1)
{
    u32 to_ = 0;
    s32 value_ = 0, result_ = 0;
    u32 t1;
    (to_ = (u32)a0);
    (value_ = (s32)a1);
    (result_ = 0);
    while (r8u((u32)to_))
    {
        select_draw_kanji((u32)to_, (u32)value_);
        (value_ = (s32)((u32)value_ + (u32)128));
        (to_ = ((u32)to_ + 2u));
        (t1 = (u32)result_, (result_ = (s32)((u32)result_ + (u32)1)), (s32)t1);
    }
    return (u32)result_;
    return 0;
}

/* 06026BB8 */
u32 select_set_window_1(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)
{
    s16 left_ = 0, top_ = 0, right_ = 0, bottom_ = 0, middle_x_ = 0, y_ = 0;
    (left_ = (s16)a0);
    (top_ = (s16)a1);
    (right_ = (s16)a2);
    (bottom_ = (s16)a3);
    (middle_x_ = (s16)a4);
    (y_ = (s16)a5);
    w16s((u32)((u32)0x0603C590u), (u32)left_);
    w16s((u32)((u32)0x0603C590u + 2u), (u32)top_);
    w16s((u32)((u32)0x0603C590u + 4u), (u32)right_);
    w16s((u32)((u32)0x0603C590u + 6u), (u32)bottom_);
    w16s((u32)((u32)0x0603C590u + 8u), (u32)middle_x_);
    w16s((u32)((u32)0x0603C590u + 10u), (u32)y_);
    return 0;
}

/* 06026BE8 */
u32 select_set_window_2(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)
{
    s16 which_ = 0, value_ = 0, amount_ = 0, mode_ = 0, extra_ = 0, extra2_ = 0;
    (which_ = (s16)a0);
    (value_ = (s16)a1);
    (amount_ = (s16)a2);
    (mode_ = (s16)a3);
    (extra_ = (s16)a4);
    (extra2_ = (s16)a5);
    w16s((u32)((u32)0x0603C590u + 12u), (u32)which_);
    w16s((u32)((u32)0x0603C590u + 14u), (u32)value_);
    w16s((u32)((u32)0x0603C590u + 16u), (u32)amount_);
    w16s((u32)((u32)0x0603C590u + 18u), (u32)mode_);
    w16s((u32)((u32)0x0603C590u + 20u), (u32)extra_);
    w16s((u32)((u32)0x0603C590u + 22u), (u32)extra2_);
    return 0;
}

/* 06026C1C */
u32 select_init_parts(void)
{
    s32 i_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7, t8;
    for ((i_ = 0); (i_ <= 63); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        w16s((u32)((u32)0x06039D60u + (u32)i_ * 160u), (u32)0);
        w16s(((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 2u), (u32)0);
        w16s(((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 6u), (u32)0);
        w32s(((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 8u), (u32)0);
        w32s((((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 8u) + 4u), (u32)0);
        w32s((((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 8u) + 8u), (u32)0);
        w32s(((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 20u), (u32)0);
        w32s((((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 20u) + 4u), (u32)0);
        w32s((((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 20u) + 8u), (u32)0);
        w16s(((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 56u), (u32)0);
        w16s((((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 56u) + 2u), (u32)0);
        w16s((((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 56u) + 4u), (u32)0);
        w32s(((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 32u), (u32)0);
        w32s((((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 32u) + 4u), (u32)0);
        w32s((((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 32u) + 8u), (u32)0);
        w16s(((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 64u), (u32)0);
        w16s((((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 64u) + 2u), (u32)0);
        w16s((((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 64u) + 4u), (u32)0);
        w32s(((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 44u), (u32)0);
        w32s((((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 44u) + 4u), (u32)0);
        w32s((((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 44u) + 8u), (u32)0);
        w16u(((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 62u), (u32)0);
        w8u(((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 70u), (u32)0);
        w8s(((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 71u), (u32)0);
        w8s(((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 72u), (u32)0);
        w8s(((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 73u), (u32)0);
        w8u(((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 74u), (u32)0);
        w8u(((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 75u), (u32)0);
        w16s(((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 76u), (u32)0);
        w16u(((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 78u), (u32)0);
        w16u(((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 80u), (u32)0);
        w16s(((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 82u), (u32)0);
        w16s(((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 84u), (u32)0);
        w32s(((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 88u), (u32)0);
        w16s(((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 86u), (u32)0);
        w16s(((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 92u), (u32)0);
        (t4 = (u32)(t3 = (u32)(t2 = (u32)w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 144u) + 6u), (u32)0), w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 144u) + 4u), t2)), w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 144u) + 2u), t3)), w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 144u)), t4));
        (t7 = (u32)(t6 = (u32)(t5 = (u32)w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 144u) + 14u), (u32)0), w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 144u) + 12u), t5)), w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 144u) + 10u), t6)), w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 144u) + 8u), t7));
    }
    w8u(0x0603C5A8u, (u32)64);
    for ((i_ = 0); (i_ <= 63); (t8 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t8))
    {
        w8s((u32)((u32)0x06039D20u + (u32)i_), (u32)i_);
    }
    return 0;
}

/* 06026D44 */
u32 select_run_part(u32 a0, u32 a1)
{
    s32 routine_ = 0, number_ = 0;
    (routine_ = (s32)a0);
    (number_ = (s32)a1);
    call_at((u32)((u32)routine_), (u32)number_, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    return 0;
}

/* 06026D58 */
u32 select_make_part_matrices(void)
{
    const u32 fp = guest_sp -= 3088u;
    s8 i_ = 0, number_ = 0;
    u32 t1;
    (s32)slPushMatrix();
    for ((i_ = 0); (i_ <= 63); (t1 = (u32)i_, (i_ = (s8)((s32)((u32)i_ + (u32)1))), (s8)t1))
    {
        if ((((r16s((u32)((u32)0x06039D60u + (u32)i_ * 160u)) & 1) && (r16s((u32)((u32)0x06039D60u + (u32)i_ * 160u)) & 2)) && (r16s((u32)((u32)0x06039D60u + (u32)i_ * 160u)) < 0)))
        {
            library(0x0601EF32u, (1), (u32)((u32)0));
            (number_ = (s8)i_);
            do
            {
                if (r8u(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 74u)))
                {
                    slLoadMatrix((u32)((u32)((u32)(fp + 0u) + (u32)r8u(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 75u)) * 48u)));
                }
                else
                {
                    if ((r16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 2u)) & 1))
                    {
                        slLoadMatrix((u32)((u32)((u32)0x06039D60u + (u32)r8u(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 75u)) * 160u) + 96u));
                    }
                }
                if ((r16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 2u)) < 0))
                {
                    library(0x0602BF44u, (3), (u32)((u32)((s32)((u32)((s32)((u32)r16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 56u)) << 16)) + (u32)r32s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 8u))))), (u32)((u32)((s32)((u32)((s32)((u32)r16s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 56u) + 2u)) << 16)) + (u32)r32s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 8u) + 4u))))), (u32)((u32)((s32)((u32)((s32)((u32)r16s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 56u) + 4u)) << 16)) + (u32)r32s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 8u) + 8u))))));
                }
                else
                {
                    slTranslate((u32)((s32)((u32)((s32)((u32)r16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 56u)) << 16)) + (u32)r32s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 8u)))), (u32)((s32)((u32)((s32)((u32)r16s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 56u) + 2u)) << 16)) + (u32)r32s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 8u) + 4u)))), (u32)((s32)((u32)((s32)((u32)r16s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 56u) + 4u)) << 16)) + (u32)r32s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 8u) + 8u)))));
                }
                if ((((s8)r16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 2u))) < 0))
                {
                    library(0x0602BFA0u, (1), (u32)((u32)0));
                }
                (s32)select_rotate_matrix((u32)r16u(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 62u)), (u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 64u));
                slTranslate((u32)((s32)(0u - (u32)((s32)((u32)r16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 56u)) << 16)))), (u32)((s32)(0u - (u32)((s32)((u32)r16s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 56u) + 2u)) << 16)))), (u32)((s32)(0u - (u32)((s32)((u32)r16s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 56u) + 4u)) << 16)))));
                if ((r8u(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 75u)) == 255))
                {
                    library(0x0602BFD8u, (1), (u32)((u32)(fp + 3072u)));
                    slMultiMatrix((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 96u));
                    library(0x0602BF44u, (3), (u32)((u32)r32s((fp + 3072u))), (u32)((u32)r32s((fp + 3076u))), (u32)((u32)r32s((fp + 3080u))));
                }
                slGetMatrix((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 96u));
                slGetMatrix((u32)((u32)((u32)(fp + 0u) + (u32)r8u(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 74u)) * 48u)));
                (number_ = r8s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 73u)));
            }
            while ((number_ >= 0));
        }
    }
    (s32)slPopMatrix();
    guest_sp = fp + 3088u;
    return 0;
}

/* 06026FA8 */
u32 select_part_task(void)
{
    s32 i_ = 0, j_ = 0;
    u32 t1, t2, t3;
    (i_ = 0);
    for ((j_ = 0); (j_ <= 63); (t1 = (u32)j_, (j_ = (s32)((u32)j_ + (u32)1)), (s32)t1))
    {
        if ((!(r16s((u32)((u32)0x06039D60u + (u32)j_ * 160u)) & 1)))
        {
            w8s((u32)((u32)0x06039D20u + (u32)i_), (u32)j_);
            (t2 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t2);
        }
    }
    w8u(0x0603C5A8u, (u32)i_);
    for ((i_ = 0); (i_ <= 63); (t3 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t3))
    {
        if (((r16s((u32)((u32)0x06039D60u + (u32)i_ * 160u)) & 1) && (r16s((u32)((u32)0x06039D60u + (u32)i_ * 160u)) & 2)))
        {
            select_run_part((u32)r32s((u32)((u32)0x06039C98u + (u32)r16u(((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 4u)) * 4u)), (u32)i_);
        }
    }
    select_make_part_matrices();
    return 0;
}

/* 06027048 */
u32 select_free_part(u32 a0)
{
    s8 part_ = 0;
    (part_ = (s8)a0);
    while ((part_ >= 0))
    {
        w16s((u32)((u32)0x06039D60u + (u32)part_ * 160u), (u32)0);
        (part_ = r8s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 73u)));
    }
    return 0;
}

/* 06027078 */
u32 select_fill_parts(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)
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
        w16s((u32)((u32)0x06039D60u + (u32)number_ * 160u), (u32)flags_);
        w16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 2u), (u32)0);
        w16u(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 4u), (u32)kind_);
        w16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 6u), (u32)0);
        w32s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 8u), (u32)r32s((u32)place_));
        w32s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 8u) + 4u), (u32)r32s(((u32)place_ + 4u)));
        w32s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 8u) + 8u), (u32)r32s(((u32)place_ + 8u)));
        (t3 = (u32)(t2 = (u32)w32s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 20u) + 8u), (u32)0), w32s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 20u) + 4u), t2)), w32s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 20u), t3));
        (t5 = (u32)(t4 = (u32)w16s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 56u) + 4u), (u32)0), w16s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 56u) + 2u), t4)), w16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 56u), t5));
        (t7 = (u32)(t6 = (u32)w32s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 32u) + 8u), (u32)0), w32s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 32u) + 4u), t6)), w32s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 32u), t7));
        (t9 = (u32)(t8 = (u32)w32s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 44u) + 8u), (u32)65536), w32s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 44u) + 4u), t8)), w32s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 44u), t9));
        (t11 = (u32)(t10 = (u32)w16s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 64u) + 4u), (u32)0), w16s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 64u) + 2u), t10)), w16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 64u), t11));
        w16u(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 62u), (u32)0);
        w8u(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 70u), (u32)r8s((u32)((u32)0x06039CD8u + (u32)kind_)));
        w8s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 71u), (u32)first_);
        w8s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 72u), (u32)before_);
        w8s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 73u), (u32)r8s((u32)((u32)numbers_ + (u32)at_)));
        (t13 = (u32)(t12 = (u32)i_, (i_ = (s8)((s32)((u32)i_ + (u32)1))), (s8)t12), w8u(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 74u), t13));
        w8u(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 75u), (u32)0);
        w16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 76u), (u32)0);
        w16u(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 80u), (u32)0);
        w16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 82u), (u32)0);
        w16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 84u), (u32)0);
        w32s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 88u), (u32)65535);
        w16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 86u), (u32)0);
        w16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 92u), (u32)argument_);
        (t16 = (u32)(t15 = (u32)(t14 = (u32)w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u) + 6u), (u32)0), w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u) + 4u), t14)), w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u) + 2u), t15)), w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u)), t16));
        (t19 = (u32)(t18 = (u32)(t17 = (u32)w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u) + 14u), (u32)0), w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u) + 12u), t17)), w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u) + 10u), t18)), w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u) + 8u), t19));
        (flags_ = (flags_ & 65533));
        (before_ = (s8)number_);
    }
    w8s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 73u), (u32)(-1));
    return last;
}

/* 06027230 */
u32 select_new_part_from(u32 a0, u32 a1, u32 a2, u32 a3)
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
    if ((r8u((u32)((u32)((u32)0x06039CD8u) + (u32)part_count_)) > r8u(0x0603C5A8u)))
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
        (free_part3_ = (s8)((s32)((u32)r8u(0x0603C5A8u) - (u32)r8u((u32)((u32)((u32)0x06039CD8u) + (u32)part_count_)))));
    }
    (free_part2_ = r8s((u32)((u32)0x06039D20u + (u32)free_part3_)));
    (s32)select_fill_parts((u32)part_count_, (u32)value2_, (u32)((s16)amount_), (u32)0x06039D20u, (u32)((u8)free_part3_), (u32)((s8)r8u((u32)((u32)((u32)0x06039CD8u) + (u32)part_count_))));
    (t1 = 0x0603C5A8u, w8u(t1, (u32)((s32)((u32)r8u(t1) - (u32)r8u((u32)((u32)((u32)0x06039CD8u) + (u32)part_count_))))));
    if ((!mode_))
    {
        if (r8u(0x0603C5A8u))
        {
            (free_part3_ = (s8)((s32)r8u((u32)((u32)((u32)0x06039CD8u) + (u32)part_count_))));
            for ((i_ = 0); (i_ < r8u(0x0603C5A8u)); (t2 = (u32)i_, (i_ = (s8)((s32)((u32)i_ + (u32)1))), (s8)t2))
            {
                (free_part4_ = (s32)free_part3_);
                (t3 = (u32)free_part3_, (free_part3_ = (s8)((s32)((u32)free_part3_ + (u32)1))), (s8)t3);
                w8s((u32)((u32)0x06039D20u + (u32)i_), (u32)r8s((u32)((u32)0x06039D20u + (u32)free_part4_)));
            }
        }
    }
    (value_ = (s8)free_part2_);
    (result_ = (s32)value_);
    return (u32)result_;
    return 0;
}

/* 060272F0 */
u32 select_new_part(u32 a0, u32 a1, u32 a2, u32 a3)
{
    u8 kind_ = 0, the_end_ = 0;
    s32 position_ = 0;
    u16 argument_ = 0;
    u32 last = 0;
    (kind_ = (u8)a0);
    (position_ = (s32)a1);
    (argument_ = (u16)a2);
    (the_end_ = (u8)a3);
    (s32)(last = select_new_part_from((u32)kind_, (u32)position_, (u32)argument_, (u32)the_end_));
    return last;
}

/* 0602730C */
u32 select_new_part_of(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4)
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
    if ((count_ > r8u(0x0603C5A8u)))
    {
        return (u32)(-1);
    }
    (at_ = 0);
    if (from_end_)
    {
        (at_ = (s8)((s32)((u32)r8u(0x0603C5A8u) - (u32)count_)));
    }
    (first_ = r8s((u32)((u32)0x06039D20u + (u32)at_)));
    (s32)select_fill_parts((u32)kind_, (u32)place_, (u32)((s16)argument_), (u32)0x06039D20u, (u32)((u8)at_), (u32)((s8)count_));
    (t1 = 0x0603C5A8u, w8u(t1, (u32)((s32)((u32)r8u(t1) - (u32)count_))));
    if (((!from_end_) && r8u(0x0603C5A8u)))
    {
        (at_ = (s8)count_);
        for ((i_ = 0); (i_ < r8u(0x0603C5A8u)); (t2 = (u32)i_, (i_ = (s8)((s32)((u32)i_ + (u32)1))), (s8)t2))
        {
            (t4 = (u32)r8s((u32)((u32)0x06039D20u + (u32)(t3 = (u32)at_, (at_ = (s8)((s32)((u32)at_ + (u32)1))), (s8)t3))), w8s((u32)((u32)0x06039D20u + (u32)i_), t4));
        }
    }
    return (u32)((s32)first_);
    return 0;
}

/* 060273B4 */
u32 select_draw_part(u32 a0)
{
    const u32 fp = guest_sp -= 72u;
    s8 number_ = 0;
    u32 models_ = 0, p_ = 0;
    s32 model_ = 0, shape_ = 0;
    (number_ = (s8)a0);
    while ((number_ >= 0))
    {
        if ((r16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 76u)) >= 0))
        {
            library(0x0601EF32u, (1), (u32)((u32)0));
            if ((((s8)r16s((u32)((u32)0x06039D60u + (u32)number_ * 160u))) < 0))
            {
                w32s((u32)((u32)(fp + 0u)), (u32)((s32)((u32)r32s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 96u) + 36u)) + (u32)r32s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 32u)))));
                w32s((u32)((u32)(fp + 0u) + 4u), (u32)((s32)((u32)r32s(((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 96u) + 36u) + 4u)) + (u32)r32s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 32u) + 4u)))));
                w32s((u32)((u32)(fp + 0u) + 8u), (u32)((s32)((u32)r32s(((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 96u) + 36u) + 8u)) + (u32)r32s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 32u) + 8u)))));
                w32s((u32)((u32)(fp + 0u) + 12u), (u32)r32s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 88u)));
                w16u((fp + 56u), (u32)((s32)((u32)r16u(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 78u)) + (u32)r16u(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 80u)))));
                w16u((fp + 58u), (u32)(((s32)((u32)(r16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 82u)) & 4) << 6)) | 4224));
                w16u((fp + 60u), (u32)r16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 84u)));
                w16u((fp + 62u), (u32)0);
                w16u((fp + 64u), (u32)((r16s((u32)((u32)0x06039C84u + (u32)((((u16)r16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 82u))) >> 8) & 15) * 2u)) | ((s32)((u32)(r16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 82u)) & 3) << 4))) | 2));
                switch ((r16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 2u)) & 768))
                {
                    case 0:
                        (s32)draw_sprite_by(1, 1, (int)(-1), 0, 0x0602C216u, (u32)(fp + 0u), (u32)(fp + 56u), (u32)r16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 86u)));
                        break;
                        ;
                    case 256:
                        w32s((u32)((u32)(fp + 0u) + 8u), (u32)((s32)library(0x0601E59Cu, (2), (u32)((u32)(fp + 0u)), (u32)((u32)(fp + 48u)))));
                        w32s((u32)((u32)(fp + 0u)), (u32)((s32)((u32)r32s((u32)((u32)(fp + 48u))) << 16)));
                        w32s((u32)((u32)(fp + 0u) + 4u), (u32)((s32)((u32)r32s((u32)((u32)(fp + 48u) + 4u)) << 16)));
                        draw_sprite_by(2, 8, (int)(-1), 0, 0x0602C114u, (u32)(fp + 0u), (u32)(fp + 56u), (u32)r16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 86u)));
                        break;
                        ;
                    case 512:
                        w32s((u32)((u32)(fp + 0u) + 12u), (u32)((s32)(0u - (u32)r32s((u32)((u32)(fp + 0u) + 12u)))));
                        draw_sprite_by(3, 8, (int)(-1), 0, 0x0602C114u, (u32)(fp + 0u), (u32)(fp + 56u), (u32)r16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 86u)));
                        break;
                        ;
                    case 768:
                        draw_sprite_by(4, 8, (int)(-1), 0, 0x0602C114u, (u32)(fp + 0u), (u32)(fp + 56u), (u32)r16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 86u)));
                        break;
                        ;
                }
            }
            else
            {
                slMultiMatrix((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 96u));
                slTranslate((u32)r32s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 32u)), (u32)r32s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 32u) + 4u)), (u32)r32s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 32u) + 8u)));
                slScale((u32)r32s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 44u)), (u32)r32s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 44u) + 4u)), (u32)r32s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 44u) + 8u)));
                (model_ = (s32)((u32)r16u(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 78u)) + (u32)r16u(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 80u))));
                (p_ = (u32)(0x6056000u + (u32)model_ * 4u));
                if ((r16s((u32)((u32)0x06039D60u + (u32)number_ * 160u)) & 2048))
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
        (number_ = r8s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 73u)));
    }
    guest_sp = fp + 72u;
    return 0;
}

/* 060275D4 */
u32 select_draw_parts(void)
{
    s8 i_ = 0;
    u32 t1, t2;
    (s32)slPushMatrix();
    (s32)library(0x0602C490u, (7), (u32)((u32)r16s((u32)((u32)0x0603C590u))), (u32)((u32)r16s((u32)((u32)0x0603C590u + 2u))), (u32)((u32)r16s((u32)((u32)0x0603C590u + 4u))), (u32)((u32)r16s((u32)((u32)0x0603C590u + 6u))), (u32)((u32)r16s(0x060FFC70u)), (u32)((u32)r16s((u32)((u32)0x0603C590u + 8u))), (u32)((u32)r16s((u32)((u32)0x0603C590u + 10u))));
    for ((i_ = 0); (i_ <= 63); (t1 = (u32)i_, (i_ = (s8)((s32)((u32)i_ + (u32)1))), (s8)t1))
    {
        if (((((r16s((u32)((u32)0x06039D60u + (u32)i_ * 160u)) & 1) && (r16s((u32)((u32)0x06039D60u + (u32)i_ * 160u)) & 2)) && (r16s((u32)((u32)0x06039D60u + (u32)i_ * 160u)) < 0)) && (!(r16s((u32)((u32)0x06039D60u + (u32)i_ * 160u)) & 2048))))
        {
            select_draw_part((u32)i_);
        }
    }
    (s32)library(0x0602C490u, (7), (u32)((u32)r16s((u32)((u32)0x0603C590u + 12u))), (u32)((u32)r16s((u32)((u32)0x0603C590u + 14u))), (u32)((u32)r16s((u32)((u32)0x0603C590u + 16u))), (u32)((u32)r16s((u32)((u32)0x0603C590u + 18u))), (u32)((u32)r16s(0x060FFC70u)), (u32)((u32)r16s((u32)((u32)0x0603C590u + 20u))), (u32)((u32)r16s((u32)((u32)0x0603C590u + 22u))));
    for ((i_ = 0); (i_ <= 63); (t2 = (u32)i_, (i_ = (s8)((s32)((u32)i_ + (u32)1))), (s8)t2))
    {
        if (((((r16s((u32)((u32)0x06039D60u + (u32)i_ * 160u)) & 1) && (r16s((u32)((u32)0x06039D60u + (u32)i_ * 160u)) & 2)) && (r16s((u32)((u32)0x06039D60u + (u32)i_ * 160u)) < 0)) && (r16s((u32)((u32)0x06039D60u + (u32)i_ * 160u)) & 2048)))
        {
            select_draw_part((u32)i_);
        }
    }
    (s32)slPopMatrix();
    return 0;
}

/* 06027700 */
u32 select_part_stage_head(u32 a0)
{
    s16 part2_ = 0;
    s8 part_ = 0;
    s32 z2_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7, t8, t9;
    (part2_ = (s16)a0);
    (part_ = r8s(((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 73u)));
    if ((r16s((u32)((u32)0x06039D60u + (u32)part2_ * 160u)) > 0))
    {
        (t1 = (u32)((u32)0x06039D60u + (u32)part2_ * 160u), w16s(t1, (u32)(r16s(t1) | (-32640))));
        (t2 = ((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 2u), w16s(t2, (u32)(r16s(t2) | 768)));
        w32s(((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 8u), (u32)0);
        (z2_ = ((r32s(0x060FFC68u) >> 1) | 1));
        w32s((((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 8u) + 8u), (u32)z2_);
        w16u(((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 78u), (u32)0);
        w16s(((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 84u), (u32)16512);
        w32s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u), (u32)0);
        w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 8u), (u32)z2_);
        (t3 = (u32)((u32)0x06039D60u + (u32)part_ * 160u), w16s(t3, (u32)(r16s(t3) | 128)));
        (t4 = ((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 2u), w16s(t4, (u32)(r16s(t4) | (-31872))));
        if ((r16s(0x06023522u) < 0))
        {
            w16u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 78u), (u32)8);
        }
        else
        {
            w16u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 78u), (u32)26);
        }
        w16s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 84u), (u32)16512);
        w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 144u)), (u32)32);
    }
    if ((!r16s(((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 6u))))
    {
        w32s((((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 8u) + 4u), (u32)((s32)((u32)((s32)slMulFX((u32)((s32)((u32)((s32)((u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 144u))) * (u32)512)) << 2)), (u32)(-4194304))) - (u32)5242880)));
        (t5 = (u32)((s32)((u32)((s32)slMulFX((u32)((s32)((u32)((s32)((u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 144u))) * (u32)512)) << 2)), (u32)0x00200000u)) + (u32)6291456)), w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 4u), t5));
        if ((!(t6 = (u32)((u32)((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 144u)), w16s(t6, (u32)((s32)((u32)r16s(t6) - (u32)1))))))
        {
            (t8 = ((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 6u), t9 = (u32)r16s(t8), w16s(t8, (u32)((s32)((u32)((s16)t9) + (u32)1))), (s16)t9);
        }
    }
    return 0;
}

/* 06027870 */
u32 select_color_stage_name(u32 a0)
{
    s16 number_ = 0;
    (number_ = (s16)a0);
    if (r8u((u32)((u32)0x06023528u + (u32)r8u(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 74u)))))
    {
        w16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 84u), (u32)2224);
    }
    else
    {
        if ((r8u(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 74u)) == r16s(0x06022512u)))
        {
            w16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 84u), (u32)144);
        }
        else
        {
            w16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 84u), (u32)2208);
        }
    }
    return 0;
}

/* 060278E8 */
u32 select_part_stage_list(u32 a0)
{
    s16 number_ = 0;
    s32 i_ = 0, y_ = 0, part_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7;
    (number_ = (s16)a0);
    if ((r16s((u32)((u32)0x06039D60u + (u32)number_ * 160u)) > 0))
    {
        (t1 = (u32)((u32)0x06039D60u + (u32)number_ * 160u), w16s(t1, (u32)(r16s(t1) | (-32768))));
        (i_ = 0);
        for (((part_ = (s32)number_), (y_ = (-3145728))); (part_ >= 0); (part_ = (s32)r8s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 73u))))
        {
            (t2 = (u32)((u32)0x06039D60u + (u32)part_ * 160u), w16s(t2, (u32)(r16s(t2) | 192)));
            (t3 = ((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 2u), w16s(t3, (u32)(r16s(t3) | (-31872))));
            w32s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u), (u32)(-16777216));
            w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 4u), (u32)y_);
            w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 8u), (u32)((r32s(0x060FFC68u) >> 1) | 1));
            w16u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 78u), (u32)((s32)((u32)i_ + (u32)1)));
            select_color_stage_name((u32)((s16)part_));
            w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u)), (u32)((s32)((u32)((s32)((u32)((s32)((u32)i_ * (u32)4)) * (u32)2)) + (u32)16)));
            (y_ = (s32)((u32)y_ + (u32)1048576));
            (t4 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t4);
        }
    }
    for ((part_ = (s32)number_); (part_ >= 0); (part_ = (s32)r8s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 73u))))
    {
        if (r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u))))
        {
            if ((r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u))) <= 15))
            {
                (t5 = (u32)((s32)((u32)((s32)slMulFX((u32)((s32)((u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u))) << 12)), (u32)(-4194304))) - (u32)7340032)), w32s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u), t5));
            }
            (t6 = (u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u)), t7 = (u32)r16s(t6), w16s(t6, (u32)((s32)((u32)((s16)t7) - (u32)1))), (s16)t7);
        }
        select_color_stage_name((u32)((s16)part_));
    }
    return 0;
}

/* 06027A24 */
u32 select_part_stage_globe(u32 a0)
{
    const u32 fp = guest_sp -= 40u;
    s16 number_ = 0;
    s32 part_ = 0, i_ = 0, globe_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
    u32 t11, t12, t13, t14, t15, t16, t17, t18, t19, t20;
    u32 t21, t22, t23, t24, t25, t26, t27, t28, t29, t30;
    u32 t31, t32, t33, t34, t35, t36, t37, t38, t39, t40;
    u32 t41, t42, t43, t44, t45, t46, t47, t48, t49, t50;
    (number_ = (s16)a0);
    zero(fp + 0u, 12u);
    w16s((fp + 0u), (u32)4096);
    w16s((fp + 2u), (u32)8192);
    w16s((fp + 4u), (u32)(-512));
    w16s((fp + 6u), (u32)1024);
    w16s((fp + 8u), (u32)0);
    w16s((fp + 10u), (u32)(-384));
    zero(fp + 12u, 4u);
    w16s((fp + 12u), (u32)256);
    w16s((fp + 14u), (u32)(-384));
    zero(fp + 16u, 12u);
    w16s((fp + 16u), (u32)0);
    w16s((fp + 18u), (u32)21845);
    w16s((fp + 20u), (u32)(-21846));
    w16s((fp + 22u), (u32)14563);
    w16s((fp + 24u), (u32)30947);
    w16s((fp + 26u), (u32)(-12744));
    zero(fp + 28u, 12u);
    w16s((fp + 28u), (u32)224);
    w16s((fp + 30u), (u32)192);
    w16s((fp + 32u), (u32)(-160));
    w16s((fp + 34u), (u32)(-192));
    w16s((fp + 36u), (u32)224);
    w16s((fp + 38u), (u32)(-160));
    if ((r16s((u32)((u32)0x06039D60u + (u32)number_ * 160u)) > 0))
    {
        (t1 = (u32)((u32)0x06039D60u + (u32)number_ * 160u), w16s(t1, (u32)(r16s(t1) | (-32768))));
        (part_ = (s32)number_);
        (globe_ = 0);
        for ((i_ = 0); (i_ <= 1); (t2 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t2))
        {
            (t3 = ((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 2u), w16s(t3, (u32)(r16s(t3) | (-32640))));
            w16u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 78u), (u32)7);
            if ((r16s(0x06014F7Cu) == i_))
            {
                w16u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 80u), (u32)0);
            }
            else
            {
                w16u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 80u), (u32)1);
            }
            w16u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 62u), (u32)15);
            w16s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 64u), (u32)r16s((u32)((u32)((u32)((u32)(fp + 0u) + (u32)globe_ * 6u)))));
            w16s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 64u) + 2u), (u32)r16s((u32)((u32)((u32)((u32)(fp + 0u) + (u32)globe_ * 6u)) + 2u)));
            w16s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 64u) + 4u), (u32)r16s((u32)((u32)((u32)((u32)(fp + 0u) + (u32)globe_ * 6u)) + 4u)));
            (t4 = (u32)w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 44u) + 8u), (u32)0), w32s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 44u), t4));
            w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 2u), (u32)globe_);
            (t5 = (u32)globe_, (globe_ = (s32)((u32)globe_ + (u32)1)), (s32)t5);
            (part_ = (s32)r8s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 73u)));
        }
        if ((r16s(0x06014F7Cu) <= 1))
        {
            for ((i_ = 0); (i_ <= 5); (t6 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t6))
            {
                w16u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 62u), (u32)2);
                w16u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 78u), (u32)i_);
                w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u)), (u32)i_);
                if ((i_ <= 2))
                {
                    w8u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 75u), (u32)0);
                    w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 14u), (u32)number_);
                }
                else
                {
                    w8u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 75u), (u32)1);
                    w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 14u), (u32)r8s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 73u)));
                }
                if (r8u((u32)((u32)0x06023528u + (u32)i_)))
                {
                    w16s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 76u), (u32)(-1));
                }
                (part_ = (s32)r8s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 73u)));
            }
        }
        else
        {
            (t7 = ((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 2u), w16s(t7, (u32)(r16s(t7) | (-32640))));
            (t8 = (u32)w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 4u), (u32)0), w32s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u), t8));
            w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 8u), (u32)16777216);
            (t10 = (u32)(t9 = (u32)w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 44u) + 8u), (u32)0), w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 44u) + 4u), t9)), w32s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 44u), t10));
            w16u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 62u), (u32)2);
            w16u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 78u), (u32)6);
            w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u)), (u32)0);
            (part_ = (s32)r8s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 73u)));
            for ((i_ = 0); (i_ <= 4); (t11 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t11))
            {
                w16s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 76u), (u32)(-1));
                (part_ = (s32)r8s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 73u)));
            }
        }
        (t12 = (u32)((u32)0x06039D60u + (u32)part_ * 160u), w16s(t12, (u32)(r16s(t12) | 192)));
        (t13 = ((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 2u), w16s(t13, (u32)(r16s(t13) | 384)));
        (t15 = (u32)(t14 = (u32)w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 8u), (u32)0), w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 4u), t14)), w32s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u), t15));
        w32s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 32u), (u32)4194304);
        w16s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 76u), (u32)(-1));
        if ((r16s(0x06014F7Cu) <= 1))
        {
            w8u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 75u), (u32)((s32)((u32)r8s(0x06022513u) + (u32)2)));
        }
        else
        {
            w8u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 75u), (u32)2);
        }
        w16s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 84u), (u32)192);
        w16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 6u), (u32)0);
        w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u)), (u32)0);
        w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u) + 6u), (u32)8);
    }
    switch (r16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 6u)))
    {
        case 0:
            if ((r16s(0x06014F7Cu) <= 1))
            {
                (part_ = (s32)number_);
                for ((i_ = 0); (i_ <= 1); (t16 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t16))
                {
                    (t17 = (((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 64u) + 2u), w16s(t17, (u32)((s32)((u32)r16s(t17) + (u32)r16s((u32)((u32)(fp + 12u) + (u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 2u)) * 2u))))));
                    (t19 = (u32)(t18 = (u32)((s32)slMulFX((u32)((s32)((u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u))) * (u32)1024)), (u32)((s32)((u32)((s32)((u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 2u)) * (u32)32768)) + (u32)65536)))), w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 44u) + 8u), t18)), w32s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 44u), t19));
                    (part_ = (s32)r8s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 73u)));
                }
                for ((i_ = 0); (i_ <= 5); (t20 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t20))
                {
                    (t23 = (u32)((s32)(t21 = (u32)((s32)slCos((u32)r16s((u32)((u32)(fp + 16u) + (u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u))) * 2u)))), t22 = (u32)((s32)slMulFX((u32)8388608, (u32)r32s(((u32)((u32)0x06039D60u + (u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 14u)) * 160u) + 44u)))), slMulFX((u32)((s32)t21), (u32)((s32)t22)))), w32s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u), t23));
                    w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 4u), (u32)0);
                    (t26 = (u32)((s32)(t24 = (u32)((s32)slSin((u32)r16s((u32)((u32)(fp + 16u) + (u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u))) * 2u)))), t25 = (u32)((s32)slMulFX((u32)8388608, (u32)r32s(((u32)((u32)0x06039D60u + (u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 14u)) * 160u) + 44u)))), slMulFX((u32)((s32)t24), (u32)((s32)t25)))), w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 8u), t26));
                    (part_ = (s32)r8s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 73u)));
                }
            }
            else
            {
                (part_ = (s32)number_);
                for ((i_ = 0); (i_ <= 1); (t27 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t27))
                {
                    (part_ = (s32)r8s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 73u)));
                }
                (t30 = (u32)(t29 = (u32)(t28 = (u32)((s32)slMulFX((u32)((s32)((u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u))) * (u32)1024)), (u32)131072)), w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 44u) + 8u), t28)), w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 44u) + 4u), t29)), w32s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 44u), t30));
            }
            if (((t31 = (u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u)), w16s(t31, (u32)((s32)((u32)r16s(t31) + (u32)1)))) == 64))
            {
                if ((r16s(0x06014F7Cu) <= 1))
                {
                    (t33 = ((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 6u), t34 = (u32)r16s(t33), w16s(t33, (u32)((s32)((u32)((s16)t34) + (u32)1))), (s16)t34);
                    w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u)), (u32)0);
                    if ((!r16s(0x06014F7Cu)))
                    {
                        w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u) + 2u), (u32)r16s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 64u) + 2u)));
                        w16s(0x06014F7Eu, (u32)(-1));
                    }
                    else
                    {
                        w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u) + 2u), (u32)r16s((((u32)((u32)0x06039D60u + (u32)r8s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 73u)) * 160u) + 64u) + 2u)));
                        w16s(0x06014F7Eu, (u32)1);
                    }
                }
                else
                {
                    w16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 6u), (u32)2);
                }
            }
            break;
            ;
        case 1:
            if (r16s(0x06014F7Cu))
            {
                (i_ = (s32)r8s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 73u)));
            }
            else
            {
                (i_ = (s32)number_);
            }
            if ((r16s(0x06014F7Eu) > 0))
            {
                (part_ = (s32)((u16)((s32)((u32)((s32)((u32)r16s((u32)((u32)(fp + 16u) + (u32)r16s(0x06022512u) * 2u)) + (u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u) + 2u)))) + (u32)16384))));
                (t37 = (u32)(t35 = (u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u) + 2u)), t36 = (u32)((s32)slMulFX((u32)((s32)((u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u))) << 12)), (u32)part_)), (s32)((u32)((s16)t35) - (u32)((s32)t36))), w16s((((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 64u) + 2u), t37));
            }
            else
            {
                (part_ = (s32)((u16)((s32)((u32)((s32)((u32)((s32)(0u - (u32)r16s((u32)((u32)(fp + 16u) + (u32)r16s(0x06022512u) * 2u)))) - (u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u) + 2u)))) - (u32)16384))));
                (t40 = (u32)(t38 = (u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u) + 2u)), t39 = (u32)((s32)slMulFX((u32)((s32)((u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u))) << 12)), (u32)part_)), (s32)((u32)((s16)t38) + (u32)((s32)t39))), w16s((((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 64u) + 2u), t40));
            }
            if (((t41 = (u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u)), w16s(t41, (u32)((s32)((u32)r16s(t41) + (u32)1)))) > 16))
            {
                w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u) + 2u), (u32)r16s((((u32)((u32)0x06039D60u + (u32)i_ * 160u) + 64u) + 2u)));
                (t43 = ((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 6u), t44 = (u32)r16s(t43), w16s(t43, (u32)((s32)((u32)((s16)t44) + (u32)1))), (s16)t44);
                w16s(0x06014F7Eu, (u32)0);
            }
            break;
            ;
        case 2:
            if (r16s(0x06014F7Eu))
            {
                w16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 6u), (u32)1);
                w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u)), (u32)0);
                w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u) + 4u), (u32)1);
            }
            (part_ = (s32)number_);
            for ((i_ = 0); (i_ <= 7); (t45 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t45))
            {
                (part_ = (s32)r8s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 73u)));
            }
            (t46 = (u32)((s32)((u32)((s32)slMulFX((u32)((s32)slSin((u32)((s16)((s32)((u32)r16s(0x0603C560u) * (u32)512))))), (u32)524288)) + (u32)3670016)), w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 32u) + 4u), t46));
            if ((r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u) + 6u)) && (!(t47 = (u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u) + 6u), w16s(t47, (u32)((s32)((u32)r16s(t47) - (u32)1)))))))
            {
                w16s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 76u), (u32)0);
                w16u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 78u), (u32)((s32)((u32)r16s(0x06022512u) + (u32)9)));
            }
            if ((r16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 6u)) != 2))
            {
                w16s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 76u), (u32)(-1));
                if ((r16s(0x06014F7Cu) <= 1))
                {
                    w8u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 75u), (u32)((s32)((u32)r8s(0x06022513u) + (u32)2)));
                }
                else
                {
                    w8u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 75u), (u32)2);
                }
                w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u) + 6u), (u32)8);
            }
            break;
            ;
    }
    (part_ = (s32)r8s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 73u)));
    (part_ = (s32)r8s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 73u)));
    for ((i_ = 0); (i_ <= 5); (t49 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t49))
    {
        (t50 = (((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 64u) + 2u), w16s(t50, (u32)((s32)((u32)r16s(t50) + (u32)r16s((u32)((u32)(fp + 28u) + (u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u))) * 2u))))));
        (part_ = (s32)r8s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 73u)));
    }
    guest_sp = fp + 40u;
    return 0;
}

/* 0602827C */
u32 select_part_briefing_title(u32 a0)
{
    const u32 fp = guest_sp -= 16u;
    s16 number_ = 0;
    s32 z_ = 0;
    s8 part_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
    u32 t11;
    (number_ = (s16)a0);
    zero(fp + 0u, 16u);
    w16s((fp + 0u), (u32)0);
    w16s((fp + 2u), (u32)0);
    w16s((fp + 4u), (u32)0);
    w16s((fp + 6u), (u32)0);
    w16s((fp + 8u), (u32)1);
    w16s((fp + 10u), (u32)0);
    w16s((fp + 12u), (u32)1);
    if ((r16s((u32)((u32)0x06039D60u + (u32)number_ * 160u)) > 0))
    {
        (t1 = (u32)((u32)0x06039D60u + (u32)number_ * 160u), w16s(t1, (u32)(r16s(t1) | (-32640))));
        (t2 = ((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 2u), w16s(t2, (u32)(r16s(t2) | 768)));
        w32s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 8u), (u32)(-2097152));
        (z_ = ((r32s(0x060FFC68u) >> 1) | 1));
        w32s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 8u) + 8u), (u32)z_);
        w16u(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 78u), (u32)16);
        w16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 84u), (u32)16512);
        (part_ = r8s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 73u)));
        (t3 = (u32)((u32)0x06039D60u + (u32)part_ * 160u), w16s(t3, (u32)(r16s(t3) | 128)));
        (t4 = ((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 2u), w16s(t4, (u32)(r16s(t4) | 768)));
        w32s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u), (u32)8388608);
        w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 8u), (u32)0);
        w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 4u), (u32)0);
        w16u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 78u), (u32)43);
        w16s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 84u), (u32)16512);
        (part_ = r8s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 73u)));
        if (r16s((u32)((u32)(fp + 0u) + (u32)r16s(0x06022512u) * 2u)))
        {
            (t5 = (u32)((u32)0x06039D60u + (u32)part_ * 160u), w16s(t5, (u32)(r16s(t5) | 128)));
            (t6 = ((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 2u), w16s(t6, (u32)(r16s(t6) | (-31872))));
            w32s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u), (u32)6553600);
            w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 4u), (u32)2097152);
            w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 8u), (u32)z_);
            w16u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 78u), (u32)17);
            w16s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 84u), (u32)16512);
        }
        else
        {
            w16s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 76u), (u32)(-1));
        }
        w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u)), (u32)32);
    }
    if ((!r16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 6u))))
    {
        (t7 = (u32)((s32)((u32)((s32)slMulFX((u32)((s32)((u32)((s32)((u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u))) * (u32)512)) << 2)), (u32)2097152)) + (u32)6291456)), w32s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 8u) + 4u), t7));
        if ((!(t8 = (u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u)), w16s(t8, (u32)((s32)((u32)r16s(t8) - (u32)1))))))
        {
            (t10 = ((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 6u), t11 = (u32)r16s(t10), w16s(t10, (u32)((s32)((u32)((s16)t11) + (u32)1))), (s16)t11);
        }
    }
    guest_sp = fp + 16u;
    return 0;
}

/* 06028434 */
u32 select_part_briefing_arrow(u32 a0)
{
    s16 part_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7;
    (part_ = (s16)a0);
    if ((r16s((u32)((u32)0x06039D60u + (u32)part_ * 160u)) > 0))
    {
        (t1 = (u32)((u32)0x06039D60u + (u32)part_ * 160u), w16s(t1, (u32)(r16s(t1) | (-32640))));
        (t2 = ((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 2u), w16s(t2, (u32)(r16s(t2) | 768)));
        w32s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u), (u32)(-4194304));
        w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 4u), (u32)(-524288));
        w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 8u), (u32)((r32s(0x060FFC68u) >> 1) | 1));
        w16s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 76u), (u32)(-1));
        w16u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 78u), (u32)27);
        w16s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 84u), (u32)16576);
    }
    if ((!r16s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 6u))))
    {
        if ((!(r16s(0x0603C560u) & 7)))
        {
            (t3 = ((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 80u), t4 = (u32)r16u(t3), w16u(t3, (u32)((s32)((u32)((u16)t4) + (u32)1))), (u16)t4);
            if ((r16u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 80u)) == 3))
            {
                w16u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 80u), (u32)0);
            }
        }
        if ((r16s((u32)((u32)0x0603C566u)) > 0))
        {
            w16s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 76u), (u32)0);
        }
        else
        {
            if ((r16s((u32)((u32)0x0603C566u)) < 0))
            {
                (t5 = ((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 6u), t6 = (u32)r16s(t5), w16s(t5, (u32)((s32)((u32)((s16)t6) + (u32)1))), (s16)t6);
                w16s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 76u), (u32)0);
                w16u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 78u), (u32)30);
                w16u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 80u), (u32)0);
            }
            else
            {
                w16s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 76u), (u32)(-1));
            }
        }
    }
    else
    {
        if ((!(r16s(0x0603C560u) & 7)))
        {
            (t7 = ((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 80u), w16u(t7, (u32)(r16u(t7) ^ 1)));
        }
    }
    return 0;
}

/* 06028560 */
u32 select_part_briefing_map(u32 a0)
{
    const u32 fp = guest_sp -= 24u;
    s16 part_ = 0;
    u32 t1, t2, t3, t4;
    (part_ = (s16)a0);
    w32s((u32)((u32)(fp + 0u)), (u32)33554432);
    w32s((u32)((u32)(fp + 0u) + 4u), (u32)33554432);
    w32s((u32)((u32)(fp + 0u) + 8u), (u32)75497472);
    w32s((u32)((u32)(fp + 0u) + 12u), (u32)41943040);
    w32s((u32)((u32)(fp + 0u) + 16u), (u32)25165824);
    w32s((u32)((u32)(fp + 0u) + 20u), (u32)109051904);
    if ((r16s((u32)((u32)0x06039D60u + (u32)part_ * 160u)) > 0))
    {
        (t1 = (u32)((u32)0x06039D60u + (u32)part_ * 160u), w16s(t1, (u32)(r16s(t1) | (-30720))));
        w32s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u), (u32)0);
        w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 4u), (u32)0);
        if ((r16s(0x06022512u) != 6))
        {
            w16u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 62u), (u32)2);
            w16u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 78u), (u32)((s32)((u32)r16s(0x06022512u) + (u32)16)));
            w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 8u), (u32)r32s((u32)((u32)(fp + 0u) + (u32)r16s(0x06022512u) * 4u)));
        }
        else
        {
            (t2 = (u32)((u32)0x06039D60u + (u32)part_ * 160u), w16s(t2, (u32)(r16s(t2) | 128)));
            (t3 = ((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 2u), w16s(t3, (u32)(r16s(t3) | 768)));
            w16u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 78u), (u32)47);
            w16s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 84u), (u32)16528);
            w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 8u), (u32)((r32s(0x060FFC68u) >> 1) | 1));
        }
    }
    (t4 = (((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 64u) + 2u), w16s(t4, (u32)((s32)((u32)r16s(t4) + (u32)128))));
    guest_sp = fp + 24u;
    return 0;
}

/* 06028654 */
u32 select_part_briefing_target(u32 a0)
{
    const u32 fp = guest_sp -= 48u;
    s16 part_ = 0, step2_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
    u32 t11, t12, t13, t14, t15, t16, t17, t18, t19, t20;
    u32 t21, t22, t23, t24, t25, t26, t27, t28, t29, t30;
    u32 t31, t32;
    (part_ = (s16)a0);
    w16s((u32)((u32)(fp + 0u)), (u32)24);
    w16s((u32)((u32)(fp + 0u) + 2u), (u32)25);
    w16s((u32)((u32)(fp + 0u) + 4u), (u32)26);
    w16s((u32)((u32)(fp + 0u) + 6u), (u32)27);
    w16s((u32)((u32)(fp + 0u) + 8u), (u32)28);
    w16s((u32)((u32)(fp + 0u) + 10u), (u32)34);
    w16s((u32)((u32)(fp + 0u) + 12u), (u32)35);
    w16s((u32)((u32)(fp + 0u) + 16u), (u32)0);
    w16s((u32)((u32)(fp + 0u) + 18u), (u32)0);
    w16s((u32)((u32)(fp + 0u) + 20u), (u32)0);
    w16s((u32)((u32)(fp + 0u) + 22u), (u32)0);
    w16s((u32)((u32)(fp + 0u) + 24u), (u32)5);
    w16s((u32)((u32)(fp + 0u) + 26u), (u32)0);
    w16s((u32)((u32)(fp + 0u) + 28u), (u32)5);
    w16s((u32)((u32)(fp + 0u) + 32u), (u32)(-8192));
    w16s((u32)((u32)(fp + 0u) + 34u), (u32)(-8192));
    w16s((u32)((u32)(fp + 0u) + 36u), (u32)(-28672));
    w16s((u32)((u32)(fp + 0u) + 38u), (u32)0);
    w16s((u32)((u32)(fp + 0u) + 40u), (u32)16384);
    w16s((u32)((u32)(fp + 0u) + 42u), (u32)22528);
    w16s((u32)((u32)(fp + 0u) + 44u), (u32)(-32768));
    if ((r16s((u32)((u32)0x06039D60u + (u32)part_ * 160u)) > 0))
    {
        (t1 = (u32)((u32)0x06039D60u + (u32)part_ * 160u), w16s(t1, (u32)(r16s(t1) | (-32768))));
        w32s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u), (u32)0);
        w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 4u), (u32)8388608);
        w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 8u), (u32)33554432);
        w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 44u) + 4u), (u32)0);
        w16u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 62u), (u32)4);
        w16s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 64u), (u32)(-2048));
        w16s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 64u) + 2u), (u32)r16s((u32)((u32)(fp + 0u) + (u32)((s32)((u32)r16s(0x06022512u) + (u32)16)) * 2u)));
        w16u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 78u), (u32)r16s((u32)((u32)(fp + 0u) + (u32)r16s(0x06022512u) * 2u)));
        w16s(0x06014F82u, (u32)part_);
        w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u)), (u32)0);
        w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 2u), (u32)0);
        w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 4u), (u32)0);
        w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 6u), (u32)0);
        w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 14u), (u32)0);
    }
    (step2_ = r16s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 6u)));
    switch (step2_)
    {
        case 0:
            w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 44u) + 4u), (u32)((s32)((u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u))) * (u32)1024)));
            (t2 = (u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u)), t3 = (u32)r16s(t2), w16s(t2, (u32)((s32)((u32)((s16)t3) + (u32)1))), (s16)t3);
            if ((r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u))) > 64))
            {
                (t4 = ((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 6u), t5 = (u32)r16s(t4), w16s(t4, (u32)((s32)((u32)((s16)t5) + (u32)1))), (s16)t5);
                w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u)), (u32)0);
            }
            break;
            ;
        case 1:
            if (r16s(0x06014F84u))
            {
                if ((r16s(0x06014F84u) > 0))
                {
                    if ((r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 2u)) <= 511))
                    {
                        (t6 = (u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 2u), w16s(t6, (u32)((s32)((u32)r16s(t6) + (u32)128))));
                    }
                }
                else
                {
                    if ((r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 2u)) > (-512)))
                    {
                        (t7 = (u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 2u), w16s(t7, (u32)((s32)((u32)r16s(t7) - (u32)128))));
                    }
                }
                w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 14u), (u32)256);
            }
            else
            {
                if ((r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 2u)) > 0))
                {
                    (t8 = (u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 2u), w16s(t8, (u32)((s32)((u32)r16s(t8) - (u32)128))));
                    if ((r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 2u)) < 0))
                    {
                        w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 2u), (u32)0);
                    }
                }
                else
                {
                    (t9 = (u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 2u), w16s(t9, (u32)((s32)((u32)r16s(t9) + (u32)128))));
                    if ((r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 2u)) > 0))
                    {
                        w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 2u), (u32)0);
                    }
                }
            }
            if (r16s(0x06014F86u))
            {
                if ((r16s(0x06014F86u) > 0))
                {
                    if ((r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 4u)) < r16s((u32)((u32)(fp + 0u) + (u32)((s32)((u32)r16s(0x06022512u) + (u32)8)) * 2u))))
                    {
                        w16s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 6u), (u32)2);
                        w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u)), (u32)0);
                        (t10 = (u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 4u), t11 = (u32)r16s(t10), w16s(t10, (u32)((s32)((u32)((s16)t11) + (u32)1))), (s16)t11);
                        w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 8u), (u32)1);
                    }
                }
                else
                {
                    if ((r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 4u)) > 0))
                    {
                        w16s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 6u), (u32)2);
                        w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u)), (u32)0);
                        (t12 = (u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 4u), t13 = (u32)r16s(t12), w16s(t12, (u32)((s32)((u32)((s16)t13) - (u32)1))), (s16)t13);
                        w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 8u), (u32)(-1));
                    }
                }
                w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 14u), (u32)256);
            }
            if (r16s(0x06014F88u))
            {
                if ((r16s(0x06014F88u) > 0))
                {
                    if ((r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 6u)) <= 63))
                    {
                        (t14 = (u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 6u), t15 = (u32)r16s(t14), w16s(t14, (u32)((s32)((u32)((s16)t15) + (u32)1))), (s16)t15);
                    }
                }
                else
                {
                    if ((r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 6u)) > 0))
                    {
                        (t16 = (u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 6u), t17 = (u32)r16s(t16), w16s(t16, (u32)((s32)((u32)((s16)t17) - (u32)1))), (s16)t17);
                    }
                }
                w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 14u), (u32)256);
            }
            if ((!r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 14u))))
            {
                (t18 = (((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 64u) + 2u), w16s(t18, (u32)((s32)((u32)r16s(t18) + (u32)64))));
            }
            else
            {
                (t19 = (((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 64u) + 2u), w16s(t19, (u32)((s32)((u32)r16s(t19) + (u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 2u))))));
                (t20 = (u32)((s32)((u32)33554432 - (u32)((s32)slMulFX((u32)((s32)((u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 6u)) * (u32)1024)), (u32)33554432)))), w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 8u), t20));
                (t21 = (u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 14u), t22 = (u32)r16s(t21), w16s(t21, (u32)((s32)((u32)((s16)t22) - (u32)1))), (s16)t22);
            }
            break;
            ;
        case 2:
            if ((r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 8u)) > 0))
            {
                (t23 = (u32)((s32)((u32)((s32)slMulFX((u32)((s32)slSin((u32)((s16)((s32)((u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u))) * (u32)1024))))), (u32)(-41943040))) + (u32)8388608)), w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 4u), t23));
            }
            else
            {
                (t24 = (u32)((s32)((u32)((s32)slMulFX((u32)((s32)slSin((u32)((s16)((s32)((u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u))) * (u32)1024))))), (u32)41943040)) + (u32)8388608)), w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 4u), t24));
            }
            (t25 = (u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u)), t26 = (u32)r16s(t25), w16s(t25, (u32)((s32)((u32)((s16)t26) + (u32)1))), (s16)t26);
            if ((r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u))) > 16))
            {
                w16u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 80u), (u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 4u)));
                w16s(0x06014F8Cu, (u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 4u)));
                (t27 = ((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 6u), t28 = (u32)r16s(t27), w16s(t27, (u32)((s32)((u32)((s16)t28) + (u32)1))), (s16)t28);
                w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u)), (u32)0);
                w16s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 64u) + 2u), (u32)r16s((u32)((u32)(fp + 0u) + (u32)((s32)((u32)r16s(0x06022512u) + (u32)16)) * 2u)));
                w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 8u), (u32)33554432);
            }
            break;
            ;
        case 3:
            if ((r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 8u)) > 0))
            {
                (t29 = (u32)((s32)((u32)((s32)slMulFX((u32)((s32)slCos((u32)((s16)((s32)((u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u))) * (u32)1024))))), (u32)25165824)) + (u32)8388608)), w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 4u), t29));
            }
            else
            {
                (t30 = (u32)((s32)((u32)((s32)slMulFX((u32)((s32)slCos((u32)((s16)((s32)((u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u))) * (u32)1024))))), (u32)(-25165824))) + (u32)8388608)), w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 4u), t30));
            }
            (t31 = (u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u)), t32 = (u32)r16s(t31), w16s(t31, (u32)((s32)((u32)((s16)t32) + (u32)1))), (s16)t32);
            if ((r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u))) > 16))
            {
                w16s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 6u), (u32)1);
                w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 2u), (u32)0);
                w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 144u) + 6u), (u32)0);
            }
            break;
            ;
    }
    guest_sp = fp + 48u;
    return 0;
}

/* 06028BF0 */
u32 select_part_briefing_mark(u32 a0)
{
    const u32 fp = guest_sp -= 48u;
    s16 part2_ = 0;
    s8 part_ = 0;
    s32 index_ = 0;
    u32 t1, t2, t3, t4;
    (part2_ = (s16)a0);
    library(0x06014DA4u, (3), (u32)((u32)(fp + 0u)), (u32)((u32)0x06028BC0u), (u32)((u32)48));
    (part_ = r8s(((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 73u)));
    if ((r16s((u32)((u32)0x06039D60u + (u32)part2_ * 160u)) > 0))
    {
        (t1 = (u32)((u32)0x06039D60u + (u32)part2_ * 160u), w16s(t1, (u32)(r16s(t1) | (-32640))));
        (t2 = ((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 2u), w16s(t2, (u32)(r16s(t2) | 257)));
        if (((r16s(0x06022512u) == 4) || (r16s(0x06022512u) == 6)))
        {
            w32s(((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 8u), (u32)(((s32)((u32)r32s(((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 8u)) - (u32)268435456)) >> 3));
            w32s((((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 8u) + 4u), (u32)((s32)(0u - (u32)(r32s((((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 8u) + 4u)) >> 3))));
            w32s((((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 8u) + 8u), (u32)(((s32)((u32)r32s((((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 8u) + 8u)) - (u32)268435456)) >> 3));
        }
        else
        {
            w32s(((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 8u), (u32)(((s32)((u32)r32s(((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 8u)) - (u32)268435456)) >> 4));
            w32s((((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 8u) + 4u), (u32)((s32)(0u - (u32)(r32s((((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 8u) + 4u)) >> 4))));
            w32s((((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 8u) + 8u), (u32)(((s32)((u32)r32s((((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 8u) + 8u)) - (u32)268435456)) >> 4));
        }
        (index_ = (r16s(((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 92u)) & 4095));
        if ((index_ == 5))
        {
            (t3 = (u32)((u32)0x06039D60u + (u32)part2_ * 160u), w16s(t3, (u32)(r16s(t3) & (-129))));
        }
        w16u(((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 62u), (u32)2);
        w16u(((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 78u), (u32)r16s((u32)((u32)((u32)((u32)(fp + 0u) + (u32)index_ * 8u)))));
        w16s(((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 84u), (u32)r16s((u32)((u32)((u32)((u32)(fp + 0u) + (u32)index_ * 8u)) + 2u)));
        w8u(((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 75u), (u32)r8s(0x06014F83u));
        (t4 = (u32)((u32)0x06039D60u + (u32)part_ * 160u), w16s(t4, (u32)(r16s(t4) | 128)));
        w16s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 2u), (u32)r16s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 2u)));
        w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 8u), (u32)0);
        w32s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u), (u32)0);
        if (((r16s(((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 92u)) & 4095) != 5))
        {
            w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 4u), (u32)(-4194304));
        }
        else
        {
            w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 4u), (u32)(-3145728));
        }
        w32s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 88u), (u32)131072);
        w16u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 62u), (u32)2);
        w16u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 78u), (u32)r16s((u32)((u32)((u32)((u32)(fp + 0u) + (u32)index_ * 8u)) + 4u)));
        w16s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 84u), (u32)r16s((u32)((u32)((u32)((u32)(fp + 0u) + (u32)index_ * 8u)) + 6u)));
    }
    if ((r16s(0x06014F8Cu) == ((s16)(r16s(((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 92u)) >> 12))))
    {
        w16s(((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 76u), (u32)0);
        w16s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 76u), (u32)0);
    }
    else
    {
        w16s(((u32)((u32)0x06039D60u + (u32)part2_ * 160u) + 76u), (u32)(-1));
        w16s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 76u), (u32)(-1));
    }
    guest_sp = fp + 48u;
    return 0;
}

/* 06028E24 */
u32 select_part_navigator_head(u32 a0)
{
    s16 number_ = 0;
    s32 z_ = 0;
    s8 part_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
    u32 t11, t12, t13;
    (number_ = (s16)a0);
    if ((r16s((u32)((u32)0x06039D60u + (u32)number_ * 160u)) > 0))
    {
        (t1 = (u32)((u32)0x06039D60u + (u32)number_ * 160u), w16s(t1, (u32)(r16s(t1) | (-32640))));
        (t2 = ((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 2u), w16s(t2, (u32)(r16s(t2) | 768)));
        w32s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 8u) + 4u), (u32)(-6029312));
        (z_ = ((r32s(0x060FFC68u) >> 1) | 1));
        w32s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 8u) + 8u), (u32)z_);
        w16u(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 78u), (u32)32);
        w16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 84u), (u32)208);
        (part_ = r8s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 73u)));
        (t3 = (u32)((u32)0x06039D60u + (u32)part_ * 160u), w16s(t3, (u32)(r16s(t3) | 128)));
        (t4 = ((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 2u), w16s(t4, (u32)(r16s(t4) | (-31872))));
        w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 4u), (u32)(-6029312));
        w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 8u), (u32)z_);
        w16u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 78u), (u32)33);
        w16s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 84u), (u32)208);
        (part_ = r8s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 73u)));
        w32s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u), (u32)0);
        w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 8u), (u32)z_);
        (t5 = (u32)((u32)0x06039D60u + (u32)part_ * 160u), w16s(t5, (u32)(r16s(t5) | 192)));
        (t6 = ((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 2u), w16s(t6, (u32)(r16s(t6) | (-32640))));
        w16u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 78u), (u32)42);
        w16s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 84u), (u32)128);
        w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u)), (u32)32);
    }
    if ((!r16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 6u))))
    {
        (t7 = (u32)((s32)((u32)((s32)slMulFX((u32)((s32)((u32)((s32)((u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u))) * (u32)512)) << 2)), (u32)20971520)) - (u32)5242880)), w32s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 8u), t7));
        (part_ = r8s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 73u)));
        (t8 = (u32)((s32)((u32)((s32)slMulFX((u32)((s32)((u32)((s32)((u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u))) * (u32)512)) << 2)), (u32)(-20971520))) + (u32)5767168)), w32s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u), t8));
        (part_ = r8s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 73u)));
        (t9 = (u32)((s32)((u32)((s32)slMulFX((u32)((s32)((u32)((s32)((u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u))) * (u32)512)) << 2)), (u32)2097152)) + (u32)6291456)), w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 4u), t9));
        if ((!(t10 = (u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u)), w16s(t10, (u32)((s32)((u32)r16s(t10) - (u32)1))))))
        {
            (t12 = ((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 6u), t13 = (u32)r16s(t12), w16s(t12, (u32)((s32)((u32)((s16)t13) + (u32)1))), (s16)t13);
        }
    }
    return 0;
}

/* 06028FD8 */
u32 select_part_navigator_names(u32 a0)
{
    s16 number_ = 0;
    s32 i_ = 0, y_ = 0, part_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7, t8, t9;
    (number_ = (s16)a0);
    if ((r16s((u32)((u32)0x06039D60u + (u32)number_ * 160u)) > 0))
    {
        (t1 = (u32)((u32)0x06039D60u + (u32)number_ * 160u), w16s(t1, (u32)(r16s(t1) | (-32640))));
        (t2 = ((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 2u), w16s(t2, (u32)(r16s(t2) | 768)));
        (i_ = 0);
        (y_ = (-4194304));
        for ((part_ = (s32)number_); (part_ >= 0); )
        {
            (t3 = (u32)((u32)0x06039D60u + (u32)part_ * 160u), w16s(t3, (u32)(r16s(t3) | 128)));
            (t4 = ((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 2u), w16s(t4, (u32)(r16s(t4) | (-31872))));
            w32s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u), (u32)(-7340032));
            w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 4u), (u32)y_);
            w32s((((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 8u) + 8u), (u32)((r32s(0x060FFC68u) >> 1) | 1));
            if ((i_ <= 6))
            {
                if (r8u((u32)((u32)0x06023608u + (u32)i_)))
                {
                    w16u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 78u), (u32)((s32)((u32)i_ + (u32)34)));
                }
                else
                {
                    w16u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 78u), (u32)41);
                }
                if ((r16s(0x06014F80u) != i_))
                {
                    w16s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 84u), (u32)16608);
                }
                else
                {
                    w16s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 84u), (u32)224);
                }
            }
            else
            {
                w16u(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 78u), (u32)48);
                w16s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 84u), (u32)16624);
            }
            (t5 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t5);
            if ((i_ <= 6))
            {
                (y_ = (s32)((u32)y_ + (u32)1310720));
            }
            else
            {
                (y_ = (s32)((u32)y_ + (u32)1835008));
            }
            (part_ = (s32)r8s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 73u)));
            w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u)), (u32)(-1));
        }
    }
    (part_ = (s32)number_);
    for ((i_ = 0); (i_ <= 7); (t6 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t6))
    {
        if ((r16s(0x06014F80u) != i_))
        {
            (t7 = ((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 84u), w16s(t7, (u32)(r16s(t7) | 16384)));
        }
        else
        {
            (t8 = ((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 84u), w16s(t8, (u32)(((u32)r16s(t8)) & 0xBFFFu)));
        }
        (part_ = (s32)r8s(((u32)((u32)0x06039D60u + (u32)part_ * 160u) + 73u)));
    }
    if (((r16s(0x06014F80u) != r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u)))) && (r16s(0x06014F80u) <= 6)))
    {
        w16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 6u), (u32)1);
        w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u)), (u32)r16s(0x06014F80u));
        w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u) + 2u), (u32)16384);
    }
    if (r16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 6u)))
    {
        w32s(0x060FFD34u, (u32)((s32)(0u - (u32)((s32)slMulFX((u32)(-12582912), (u32)((s32)slSin((u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u) + 2u)))))))));
        (t9 = (u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u) + 2u), w16s(t9, (u32)((s32)((u32)r16s(t9) - (u32)1024))));
        if ((r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u) + 2u)) < 0))
        {
            w16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 6u), (u32)0);
        }
    }
    return 0;
}

/* 060291FC */
u32 select_put_letter(u32 a0, u32 a1)
{
    s32 letter_ = 0;
    u32 where_ = 0;
    s8 value_ = 0;
    (letter_ = (s32)a0);
    (where_ = (u32)a1);
    (value_ = (s8)((s32)((u32)letter_ - (u32)32)));
    w16s((u32)where_, (u32)((((s8)value_) | ((s32)((u32)r16s(0x06014F96u) * (u32)4096))) | 2048));
    return 0;
}

/* 06029220 */
u32 select_type_text(u32 a0, u32 a1, u32 a2)
{
    u32 text_ = 0, to_ = 0;
    u16 x_ = 0, y_ = 0;
    s32 again_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
    u32 t11, t12, t13, t14;
    (text_ = (u32)a0);
    (x_ = (u16)a1);
    (y_ = (u16)a2);
    (to_ = (u32)((s32)((u32)((s32)((u32)x_ + (u32)r16s(0x06014F92u))) * (u32)2)));
    (to_ = ((u32)to_ + (u32)((s32)((u32)((s32)((u32)((s32)((u32)y_ + (u32)r16s(0x06014F94u))) * (u32)64)) + (u32)(635822080 / 2))) * 2u));
    if ((r16s(0x06014F8Eu) <= 11))
    {
        if ((r16s(0x06014F8Eu) & 1))
        {
            select_put_letter((u32)32, (u32)to_);
        }
        else
        {
            select_put_letter((u32)35, (u32)to_);
        }
    }
    else
    {
        select_put_letter((u32)r8s((u32)((u32)text_ + (u32)r16s(0x06014F90u))), (u32)to_);
        (t1 = 0x06014F92u, t2 = (u32)r16s(t1), w16s(t1, (u32)((s32)((u32)((s16)t2) + (u32)1))), (s16)t2);
        (t3 = 0x06014F90u, t4 = (u32)r16s(t3), w16s(t3, (u32)((s32)((u32)((s16)t4) + (u32)1))), (s16)t4);
        do
        {
            (again_ = 0);
            if ((r8s((u32)((u32)text_ + (u32)r16s(0x06014F90u))) == 36))
            {
                (t5 = 0x06014F90u, t6 = (u32)r16s(t5), w16s(t5, (u32)((s32)((u32)((s16)t6) + (u32)1))), (s16)t6);
                w16s(0x06014F96u, (u32)((s32)((u32)r8s((u32)((u32)text_ + (u32)r16s(0x06014F90u))) - (u32)48)));
                (t7 = 0x06014F90u, t8 = (u32)r16s(t7), w16s(t7, (u32)((s32)((u32)((s16)t8) + (u32)1))), (s16)t8);
                (again_ = 1);
            }
            if ((r8s((u32)((u32)text_ + (u32)r16s(0x06014F90u))) == 47))
            {
                w16s(0x06014F92u, (u32)0);
                (t9 = 0x06014F94u, t10 = (u32)r16s(t9), w16s(t9, (u32)((s32)((u32)((s16)t10) + (u32)1))), (s16)t10);
                (t11 = 0x06014F90u, t12 = (u32)r16s(t11), w16s(t11, (u32)((s32)((u32)((s16)t12) + (u32)1))), (s16)t12);
                (again_ = 1);
            }
        }
        while (again_);
        if ((!r8s((u32)((u32)text_ + (u32)r16s(0x06014F90u)))))
        {
            w16s(0x06014F8Cu, (u32)0);
        }
        else
        {
            (to_ = (u32)((s32)((u32)((s32)((u32)x_ + (u32)r16s(0x06014F92u))) * (u32)2)));
            (to_ = ((u32)to_ + (u32)((s32)((u32)((s32)((u32)((s32)((u32)y_ + (u32)r16s(0x06014F94u))) * (u32)64)) + (u32)(635822080 / 2))) * 2u));
            select_put_letter((u32)35, (u32)to_);
        }
    }
    (t13 = 0x06014F8Eu, t14 = (u32)r16s(t13), w16s(t13, (u32)((s32)((u32)((s16)t14) + (u32)1))), (s16)t14);
    return 0;
}

/* 060296CC */
u32 select_part_navigator_data(u32 a0)
{
    const u32 fp = guest_sp -= 112u;
    s16 number_ = 0;
    u32 t1, t2, t3, t4, t5, t6;
    (number_ = (s16)a0);
    zero(fp + 0u, 8u);
    w32u((fp + 0u), (u32)0x06029354u);
    w32u((fp + 4u), (u32)0x060293A0u);
    zero(fp + 8u, 8u);
    w32u((fp + 8u), (u32)0x060293D0u);
    w32u((fp + 12u), (u32)0x06029414u);
    zero(fp + 16u, 8u);
    w32u((fp + 16u), (u32)0x06029448u);
    w32u((fp + 20u), (u32)0x0602949Cu);
    zero(fp + 24u, 8u);
    w32u((fp + 24u), (u32)0x060294D0u);
    w32u((fp + 28u), (u32)0x06029520u);
    zero(fp + 32u, 8u);
    w32u((fp + 32u), (u32)0x06029554u);
    w32u((fp + 36u), (u32)0x0602959Cu);
    zero(fp + 40u, 8u);
    w32u((fp + 40u), (u32)0x060295D0u);
    w32u((fp + 44u), (u32)0x06029624u);
    zero(fp + 48u, 8u);
    w32u((fp + 48u), (u32)0x06029654u);
    w32u((fp + 52u), (u32)0x06029694u);
    zero(fp + 56u, 56u);
    w32u((fp + 56u), (u32)r32u((u32)((u32)(fp + 0u))));
    w32u((fp + 60u), (u32)r32u((u32)((u32)(fp + 0u) + 4u)));
    w32u((fp + 64u), (u32)r32u((u32)((u32)(fp + 8u))));
    w32u((fp + 68u), (u32)r32u((u32)((u32)(fp + 8u) + 4u)));
    w32u((fp + 72u), (u32)r32u((u32)((u32)(fp + 16u))));
    w32u((fp + 76u), (u32)r32u((u32)((u32)(fp + 16u) + 4u)));
    w32u((fp + 80u), (u32)r32u((u32)((u32)(fp + 24u))));
    w32u((fp + 84u), (u32)r32u((u32)((u32)(fp + 24u) + 4u)));
    w32u((fp + 88u), (u32)r32u((u32)((u32)(fp + 32u))));
    w32u((fp + 92u), (u32)r32u((u32)((u32)(fp + 32u) + 4u)));
    w32u((fp + 96u), (u32)r32u((u32)((u32)(fp + 40u))));
    w32u((fp + 100u), (u32)r32u((u32)((u32)(fp + 40u) + 4u)));
    w32u((fp + 104u), (u32)r32u((u32)((u32)(fp + 48u))));
    w32u((fp + 108u), (u32)r32u((u32)((u32)(fp + 48u) + 4u)));
    if ((r16s((u32)((u32)0x06039D60u + (u32)number_ * 160u)) > 0))
    {
        (t1 = (u32)((u32)0x06039D60u + (u32)number_ * 160u), w16s(t1, (u32)(r16s(t1) | (-32640))));
        (t2 = ((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 2u), w16s(t2, (u32)(r16s(t2) | 768)));
        w32s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 8u), (u32)(-1048576));
        w32s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 8u) + 4u), (u32)5242880);
        w32s((((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 8u) + 8u), (u32)((r32s(0x060FFC68u) >> 1) | 1));
        w16u(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 78u), (u32)44);
        w16s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 84u), (u32)144);
        w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u) + 8u), (u32)8);
        w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u) + 14u), (u32)(-1));
    }
    if (r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u) + 8u)))
    {
        (t3 = (u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u) + 8u), t4 = (u32)r16s(t3), w16s(t3, (u32)((s32)((u32)((s16)t4) - (u32)1))), (s16)t4);
        w32s(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 88u), (u32)((s32)((u32)((s32)((u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u) + 8u)) * (u32)16384)) + (u32)65536)));
    }
    if (((r16s(0x06014F80u) != r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u) + 14u))) && (r16s(0x06014F80u) <= 6)))
    {
        w16s(0x06014F8Cu, (u32)1);
        w16s(0x06014F92u, (u32)0);
        w16s(0x06014F94u, (u32)0);
        w16s(0x06014F8Eu, (u32)0);
        w16s(0x06014F90u, (u32)0);
        w16s(0x06014F96u, (u32)0);
        w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u)), (u32)2);
        w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u) + 8u), (u32)8);
        (s32)select_fill_text((u32)635822080, (u32)64, (u32)64, (u32)2048);
        w16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u) + 14u), (u32)r16s(0x06014F80u));
        w16u(((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 80u), (u32)(r16u((u32)((u32)0x06023420u + (u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u) + 14u)) * 2u)) >> 13));
    }
    if ((r16s(0x0603C560u) & 1))
    {
        if ((r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u))) != 0))
        {
            if ((r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u))) == 2))
            {
                select_type_text((u32)r32u((u32)((u32)((u32)((u32)(fp + 56u) + (u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u) + 14u)) * 8u)))), (u32)11, (u32)4);
            }
            else
            {
                select_type_text((u32)r32u((u32)((u32)((u32)((u32)(fp + 56u) + (u32)r16s((u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u) + 14u)) * 8u)) + 4u)), (u32)27, (u32)22);
            }
            if (((!r16s(0x06014F8Cu)) && (t5 = (u32)((u32)((u32)((u32)0x06039D60u + (u32)number_ * 160u) + 144u)), w16s(t5, (u32)((s32)((u32)r16s(t5) - (u32)1))))))
            {
                w16s(0x06014F8Cu, (u32)1);
                w16s(0x06014F92u, (u32)0);
                w16s(0x06014F94u, (u32)0);
                w16s(0x06014F8Eu, (u32)0);
                w16s(0x06014F90u, (u32)0);
                w16s(0x06014F96u, (u32)0);
            }
        }
    }
    guest_sp = fp + 112u;
    return 0;
}

/* 06029B00 */
u32 select_init_stage_menu(void)
{
    const u32 fp = guest_sp -= 24u;
    s16 last_ = 0;
    u32 t1, t2;
    library(0x0601D10Eu, (0));
    slSynch();
    (s32)select_clear_screens();
    library(0x0601D038u, (1), (u32)((u32)0));
    (s32)slDynamicFrame((u32)1);
    library(0x0601D86Cu, (1), (u32)((u32)3));
    library(0x0601D4D4u, (2), (u32)((u32)0), (u32)((u32)0));
    library(0x0601D54Cu, (3), (u32)((u32)0x25E00000u), (u32)((u32)0), (u32)((u32)49152));
    library(0x0601D5E8u, (4), (u32)((u32)635494400), (u32)((u32)635494400), (u32)((u32)635494400), (u32)((u32)635494400));
    library(0x0601D5DCu, (1), (u32)((u32)0));
    library(0x0601D4E0u, (2), (u32)((u32)16), (u32)((u32)0));
    library(0x0601D530u, (3), (u32)((u32)635568128), (u32)((u32)0), (u32)((u32)49152));
    library(0x06030674u, (4), (u32)((u32)635691008), (u32)((u32)635691008), (u32)((u32)635691008), (u32)((u32)635691008));
    library(0x06030728u, (1), (u32)((u32)0));
    library(0x06030734u, (1), (u32)((u32)0));
    library(0x0603073Cu, (1), (u32)((u32)0));
    library(0x06030750u, (1), (u32)((u32)3));
    library(0x06030760u, (1), (u32)((u32)64));
    library(0x06030770u, (1), (u32)((u32)64));
    library(0x0603077Cu, (2), (u32)((u32)1), (u32)((u32)2));
    library(0x0603077Cu, (2), (u32)((u32)0), (u32)((u32)1));
    library(0x0603077Cu, (2), (u32)((u32)(-7)), (u32)((u32)3));
    library(0x0603077Cu, (2), (u32)((u32)(-8)), (u32)((u32)4));
    library(0x06030788u, (2), (u32)((u32)(-7)), (u32)((u32)4));
    library(0x06030788u, (2), (u32)((u32)(-8)), (u32)((u32)8));
    library(0x06030794u, (1), (u32)((u32)2));
    library(0x060307A0u, (1), (u32)((u32)1));
    library(0x0601D0F0u, (2), (u32)((u32)635961342), (u32)((u32)32768));
    library(0x060307B4u, (1), (u32)((u32)16384));
    library(0x06030820u, (1), (u32)((u32)1));
    (s32)library(0x0601EF1Eu, (0));
    slRotY((u32)(-12288));
    slRotZ((u32)(-4096));
    (s32)slCalcPoint((u32)65536, (u32)0, (u32)0, (u32)(fp + 12u));
    (s32)slPopMatrix();
    library(0x06030878u, (1), (u32)((u32)(fp + 12u)));
    (s32)main_start_color_fade((u32)1, (u32)0, (u32)4096, (u32)2048, (u32)0, (u32)0);
    (s32)main_color_fade_task();
    (s32)main_send_palettes();
    w32s(0x060FFD30u, (u32)w32s(0x060FFD34u, (u32)w32s(0x060FFD40u, (u32)w32s(0x060FFD44u, (u32)0))));
    w16s(0x0603C564u, (u32)0);
    w32s((fp + 0u), (u32)0);
    w32s((fp + 4u), (u32)0);
    w32s((fp + 8u), (u32)33554432);
    (s32)select_new_part((u32)0, (u32)(fp + 0u), (u32)0, (u32)0);
    (s32)select_new_part((u32)1, (u32)(fp + 0u), (u32)0, (u32)0);
    w32s((fp + 8u), (u32)25165824);
    w16s(0x06014F80u, (u32)((s32)select_new_part((u32)2, (u32)(fp + 0u), (u32)0, (u32)0)));
    w16s(0x06014F8Au, (u32)64);
    w16s(0x06014F7Cu, (u32)(stage_group()));
    if ((r16s(0x06022512u) < 0))
    {
        w16s(0x06022512u, (u32)0);
    }
    while (r8u((u32)((u32)0x06023528u + (u32)r16s(0x06022512u))))
    {
        (t1 = 0x06022512u, t2 = (u32)r16s(t1), w16s(t1, (u32)((s32)((u32)((s16)t2) + (u32)1))), (s16)t2);
        if ((r16s(0x06022512u) > r16s(((u32)((u32)0x06039CE8u + (u32)r16s(0x06014F7Cu) * 4u) + 2u))))
        {
            w16s(0x06022512u, (u32)r16s((u32)((u32)0x06039CE8u + (u32)r16s(0x06014F7Cu) * 4u)));
        }
    }
    w16s(0x06014F7Eu, (u32)1);
    w32s(0x06039D08u, (u32)2662400);
    w32s(0x06039D0Cu, (u32)0x25E00000u);
    w16s(0x06039D10u, (u32)3600);
    if ((r16s(0x0602343Eu) >= 0))
    {
        (s32)main_voice_open((u32)0x06029AF0u);
        (s32)select_put_picture_row((u32)635494400, (u32)28, (u32)40, (u32)0);
        (s32)select_start_animation((u32)r16s(0x0602343Eu));
        (s32)select_load_animation((u32)r16s(0x0602343Eu), (u32)0);
        (s32)library(0x0601CB68u, (1), (u32)((u32)3));
        (s32)main_start_color_fade((u32)1, (u32)((s32)((u32)r16s(0x0602343Eu) * (u32)16)), (u32)4096, (u32)16, (u32)0, (u32)0);
    }
    else
    {
        (s32)library(0x0601CB68u, (1), (u32)((u32)65538));
    }
    guest_sp = fp + 24u;
    return 0;
}

/* 06029E78 */
u32 select_stage_menu_step(void)
{
    const u32 fp = guest_sp -= 64u;
    s16 before_ = 0, last_ = 0;
    u16 pad_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
    u32 t11, t12, t13, t14, t15, t16;
    zero(fp + 12u, 12u);
    w32s((fp + 12u), (u32)(-256));
    w32s((fp + 16u), (u32)(-256));
    w32s((fp + 20u), (u32)(-256));
    zero(fp + 24u, 12u);
    w32s((fp + 24u), (u32)0);
    w32s((fp + 28u), (u32)0);
    w32s((fp + 32u), (u32)0);
    zero(fp + 36u, 12u);
    w32s((fp + 36u), (u32)(-80));
    w32s((fp + 40u), (u32)(-80));
    w32s((fp + 44u), (u32)(-80));
    zero(fp + 48u, 16u);
    w16s((fp + 48u), (u32)23);
    w16s((fp + 50u), (u32)23);
    w16s((fp + 52u), (u32)26);
    w16s((fp + 54u), (u32)23);
    w16s((fp + 56u), (u32)20);
    w16s((fp + 58u), (u32)23);
    w16s((fp + 60u), (u32)23);
    if (r16s(0x06014F8Au))
    {
        if ((!(t1 = 0x06014F8Au, w16s(t1, (u32)((s32)((u32)r16s(t1) - (u32)1))))))
        {
            (s32)main_start_color_offset_fade((u32)0, (u32)3, (u32)256, (u32)(fp + 24u), (u32)(fp + 36u));
            w16s(0x06014F86u, (u32)r16s((u32)((u32)(fp + 48u) + (u32)r16s(0x0602343Eu) * 2u)));
            w16s(0x06014F88u, (u32)0);
            (s32)main_voice_play((u32)((s32)((u32)((s32)((u32)r16s(0x0602343Eu) * (u32)8)) + (u32)1)), (u32)0);
        }
    }
    else
    {
        if ((!(r16s(0x0603C560u) & 3)))
        {
            if ((r16s(0x0602343Eu) >= 0))
            {
                if (r16s(0x06014F86u))
                {
                    (s32)(t5 = (u32)r16s(0x0602343Eu), t6 = (u32)(t3 = 0x06014F88u, t4 = (u32)r16s(t3), w16s(t3, (u32)((s32)((u32)((s16)t4) + (u32)1))), (s16)t4), select_load_animation((u32)((s16)t5), (u32)((s16)t6)));
                    if ((r16s(0x06014F88u) == 12))
                    {
                        w16s(0x06014F88u, (u32)1);
                    }
                    (t7 = 0x06014F86u, t8 = (u32)r16s(t7), w16s(t7, (u32)((s32)((u32)((s16)t8) - (u32)1))), (s16)t8);
                }
                else
                {
                    if (((r16s(0x06014F88u) != 1) && (r16s(0x06014F88u) != 9)))
                    {
                        (s32)(t11 = (u32)r16s(0x0602343Eu), t12 = (u32)(t9 = 0x06014F88u, t10 = (u32)r16s(t9), w16s(t9, (u32)((s32)((u32)((s16)t10) + (u32)1))), (s16)t10), select_load_animation((u32)((s16)t11), (u32)((s16)t12)));
                        if ((r16s(0x06014F88u) == 12))
                        {
                            w16s(0x06014F88u, (u32)1);
                        }
                    }
                }
            }
            if ((!r16s(0x06014F7Eu)))
            {
                (pad_ = (u16)((s32)select_read_menu_pad()));
                if (((40960 != (pad_ & 40960)) && !other_group(1)))
                {
                    (before_ = r16s(0x06022512u));
                    do
                    {
                        (t13 = 0x06022512u, t14 = (u32)r16s(t13), w16s(t13, (u32)((s32)((u32)((s16)t14) + (u32)1))), (s16)t14);
                        if ((r16s(0x06022512u) > r16s(((u32)((u32)0x06039CE8u + (u32)r16s(0x06014F7Cu) * 4u) + 2u))))
                        {
                            w16s(0x06022512u, (u32)r16s((u32)((u32)0x06039CE8u + (u32)r16s(0x06014F7Cu) * 4u)));
                        }
                    }
                    while (r8u((u32)((u32)0x06023528u + (u32)r16s(0x06022512u))));
                    if ((r16s(0x06022512u) != before_))
                    {
                        (s32)(effect_asked((u32)0, 0u), main_sound_play((u32)0));
                        w16s(0x06014F7Eu, (u32)1);
                    }
                }
                if (((20480 != (pad_ & 20480)) && !other_group(-1)))
                {
                    (before_ = r16s(0x06022512u));
                    do
                    {
                        (t15 = 0x06022512u, t16 = (u32)r16s(t15), w16s(t15, (u32)((s32)((u32)((s16)t16) - (u32)1))), (s16)t16);
                        if ((r16s(0x06022512u) < r16s((u32)((u32)0x06039CE8u + (u32)r16s(0x06014F7Cu) * 4u))))
                        {
                            w16s(0x06022512u, (u32)r16s(((u32)((u32)0x06039CE8u + (u32)r16s(0x06014F7Cu) * 4u) + 2u)));
                        }
                    }
                    while (r8u((u32)((u32)0x06023528u + (u32)r16s(0x06022512u))));
                    if ((r16s(0x06022512u) != before_))
                    {
                        (s32)(effect_asked((u32)0, 0u), main_sound_play((u32)0));
                        w16s(0x06014F7Eu, (u32)(-1));
                    }
                }
                if (((!((pad_ >> 8) & 1)) && (r16s(0x06023522u) < 0)))
                {
                    w16s(0x0603C564u, (u32)(-1));
                }
                if ((3584 != (pad_ & 3584)))
                {
                    (s32)(effect_asked((u32)1, 0u), main_sound_play((u32)1));
                    w16s(0x0603C564u, (u32)1);
                }
            }
        }
    }
    guest_sp = fp + 64u;
    return 0;
}

/* 0602A0E8 */
u32 select_end_stage_menu(void)
{
    s32 i_ = 0;
    u32 t1;
    (i_ = 0);
    do
    {
        (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1);
        select_menu_frame();
    }
    while ((i_ <= 31));
    if ((((s16)r16u((u32)((u32)0x0602343Eu))) >= 0))
    {
        (s32)main_voice_close();
    }
    return 0;
}

/* 0602A12C */
u32 select_stage_menu(void)
{
    const u32 fp = guest_sp -= 40u;
    u32 last = 0;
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
        if ((s32)main_soft_reset_asked())
        {
            break;
        }
        last = select_init_stage_menu();
        (s32)(last = main_start_color_offset_fade((u32)0, (u32)67, (u32)16, (u32)(fp + 0u), (u32)(fp + 12u)));
        last = slSynch();
        last = library(0x0601D104u, (0));
        last = slSynch();
        for (; ; )
        {
            if (r16s(0x0603C564u))
            {
                break;
            }
            last = select_menu_frame();
            last = select_stage_menu_step();
            if ((s32)main_soft_reset_asked())
            {
                w16s(0x0603C564u, (u32)(-1));
            }
        }
        (s32)(last = main_start_color_offset_fade((u32)0, (u32)67, (u32)16, (u32)(fp + 12u), (u32)(fp + 0u)));
        last = select_end_stage_menu();
        if (menu_again())
            continue;
        if ((r16s(0x0603C564u) < 0))
        {
            break;
        }
        (s32)(last = select_briefing());
    }
    while ((r16s(0x0603C564u) < 0));
    guest_sp = fp + 40u;
    return last;
}

/* 0602A300 */
u32 select_init_briefing(void)
{
    const u32 fp = guest_sp -= 360u;
    u32 place_ = 0;
    s32 i_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
    u32 t11, t12, t13;
    zero(fp + 24u, 48u);
    w16s((fp + 24u), (u32)768);
    w16s((fp + 26u), (u32)0);
    w16s((fp + 28u), (u32)2560);
    w16s((fp + 30u), (u32)0);
    w16s((fp + 32u), (u32)6656);
    w16s((fp + 34u), (u32)0);
    w16s((fp + 36u), (u32)1536);
    w16s((fp + 38u), (u32)0);
    w16s((fp + 40u), (u32)1088);
    w16s((fp + 42u), (u32)0);
    w16s((fp + 44u), (u32)6976);
    w16s((fp + 46u), (u32)0);
    w16s((fp + 48u), (u32)6400);
    w16s((fp + 50u), (u32)0);
    w16s((fp + 52u), (u32)5888);
    w16s((fp + 54u), (u32)0);
    w16s((fp + 56u), (u32)6144);
    w16s((fp + 58u), (u32)0);
    w16s((fp + 60u), (u32)3584);
    w16s((fp + 62u), (u32)0);
    w16s((fp + 64u), (u32)3264);
    w16s((fp + 66u), (u32)0);
    w16s((fp + 68u), (u32)880);
    w16s((fp + 70u), (u32)5);
    zero(fp + 72u, 48u);
    w16s((fp + 72u), (u32)1280);
    w16s((fp + 74u), (u32)0);
    w16s((fp + 76u), (u32)1280);
    w16s((fp + 78u), (u32)0);
    w16s((fp + 80u), (u32)6656);
    w16s((fp + 82u), (u32)0);
    w16s((fp + 84u), (u32)2048);
    w16s((fp + 86u), (u32)0);
    w16s((fp + 88u), (u32)4096);
    w16s((fp + 90u), (u32)0);
    w16s((fp + 92u), (u32)4096);
    w16s((fp + 94u), (u32)0);
    w16s((fp + 96u), (u32)6400);
    w16s((fp + 98u), (u32)0);
    w16s((fp + 100u), (u32)6400);
    w16s((fp + 102u), (u32)0);
    w16s((fp + 104u), (u32)1024);
    w16s((fp + 106u), (u32)0);
    w16s((fp + 108u), (u32)7168);
    w16s((fp + 110u), (u32)0);
    w16s((fp + 112u), (u32)7024);
    w16s((fp + 114u), (u32)0);
    w16s((fp + 116u), (u32)320);
    w16s((fp + 118u), (u32)5);
    zero(fp + 120u, 16u);
    w16s((fp + 120u), (u32)1536);
    w16s((fp + 122u), (u32)0);
    w16s((fp + 124u), (u32)6560);
    w16s((fp + 126u), (u32)1);
    w16s((fp + 128u), (u32)1824);
    w16s((fp + 130u), (u32)0);
    w16s((fp + 132u), (u32)6816);
    w16s((fp + 134u), (u32)5);
    zero(fp + 136u, 48u);
    w16s((fp + 136u), (u32)4480);
    w16s((fp + 138u), (u32)448);
    w16s((fp + 140u), (u32)4672);
    w16s((fp + 142u), (u32)3);
    w16s((fp + 144u), (u32)2816);
    w16s((fp + 146u), (u32)528);
    w16s((fp + 148u), (u32)5632);
    w16s((fp + 150u), (u32)3);
    w16s((fp + 152u), (u32)6144);
    w16s((fp + 154u), (u32)448);
    w16s((fp + 156u), (u32)5632);
    w16s((fp + 158u), (u32)3);
    w16s((fp + 160u), (u32)4480);
    w16s((fp + 162u), (u32)448);
    w16s((fp + 164u), (u32)6464);
    w16s((fp + 166u), (u32)3);
    w16s((fp + 168u), (u32)4224);
    w16s((fp + 170u), (u32)320);
    w16s((fp + 172u), (u32)1152);
    w16s((fp + 174u), (u32)2);
    w16s((fp + 176u), (u32)4096);
    w16s((fp + 178u), (u32)320);
    w16s((fp + 180u), (u32)512);
    w16s((fp + 182u), (u32)5);
    zero(fp + 184u, 48u);
    w16s((fp + 184u), (u32)3392);
    w16s((fp + 186u), (u32)32);
    w16s((fp + 188u), (u32)3712);
    w16s((fp + 190u), (u32)4);
    w16s((fp + 192u), (u32)3360);
    w16s((fp + 194u), (u32)0);
    w16s((fp + 196u), (u32)3456);
    w16s((fp + 198u), (u32)5);
    w16s((fp + 200u), (u32)3680);
    w16s((fp + 202u), (u32)32);
    w16s((fp + 204u), (u32)3680);
    w16s((fp + 206u), (u32)4100);
    w16s((fp + 208u), (u32)4944);
    w16s((fp + 210u), (u32)24);
    w16s((fp + 212u), (u32)4096);
    w16s((fp + 214u), (u32)8196);
    w16s((fp + 216u), (u32)4736);
    w16s((fp + 218u), (u32)320);
    w16s((fp + 220u), (u32)3456);
    w16s((fp + 222u), (u32)12292);
    w16s((fp + 224u), (u32)3200);
    w16s((fp + 226u), (u32)32);
    w16s((fp + 228u), (u32)4224);
    w16s((fp + 230u), (u32)16388);
    zero(fp + 232u, 40u);
    w16s((fp + 232u), (u32)768);
    w16s((fp + 234u), (u32)0);
    w16s((fp + 236u), (u32)384);
    w16s((fp + 238u), (u32)0);
    w16s((fp + 240u), (u32)2176);
    w16s((fp + 242u), (u32)0);
    w16s((fp + 244u), (u32)7040);
    w16s((fp + 246u), (u32)0);
    w16s((fp + 248u), (u32)7936);
    w16s((fp + 250u), (u32)0);
    w16s((fp + 252u), (u32)1024);
    w16s((fp + 254u), (u32)0);
    w16s((fp + 256u), (u32)7072);
    w16s((fp + 258u), (u32)0);
    w16s((fp + 260u), (u32)7680);
    w16s((fp + 262u), (u32)0);
    w16s((fp + 264u), (u32)512);
    w16s((fp + 266u), (u32)0);
    w16s((fp + 268u), (u32)7904);
    w16s((fp + 270u), (u32)5);
    zero(fp + 272u, 16u);
    w16s((fp + 272u), (u32)4096);
    w16s((fp + 274u), (u32)320);
    w16s((fp + 276u), (u32)4096);
    w16s((fp + 278u), (u32)20480);
    w16s((fp + 280u), (u32)2560);
    w16s((fp + 282u), (u32)0);
    w16s((fp + 284u), (u32)5312);
    w16s((fp + 286u), (u32)5);
    zero(fp + 288u, 14u);
    w16u((fp + 288u), (u32)6);
    w16u((fp + 290u), (u32)6);
    w16u((fp + 292u), (u32)2);
    w16u((fp + 294u), (u32)6);
    w16u((fp + 296u), (u32)6);
    w16u((fp + 298u), (u32)5);
    w16u((fp + 300u), (u32)2);
    zero(fp + 304u, 28u);
    w32u((fp + 304u), (u32)(fp + 24u));
    w32u((fp + 308u), (u32)(fp + 72u));
    w32u((fp + 312u), (u32)(fp + 120u));
    w32u((fp + 316u), (u32)(fp + 136u));
    w32u((fp + 320u), (u32)(fp + 184u));
    w32u((fp + 324u), (u32)(fp + 232u));
    w32u((fp + 328u), (u32)(fp + 272u));
    zero(fp + 332u, 28u);
    w32u((fp + 332u), (u32)0x0602B790u);
    w32u((fp + 336u), (u32)0x0602B86Cu);
    w32u((fp + 340u), (u32)0x0602B94Cu);
    w32u((fp + 344u), (u32)0x0602B9F8u);
    w32u((fp + 348u), (u32)0x0602BAF8u);
    w32u((fp + 352u), (u32)0x0602BBF0u);
    w32u((fp + 356u), (u32)0x0602BCECu);
    library(0x0601D10Eu, (0));
    slSynch();
    (s32)select_clear_screens();
    library(0x0601D038u, (1), (u32)((u32)0));
    (s32)slDynamicFrame((u32)1);
    library(0x0601D86Cu, (1), (u32)((u32)3));
    library(0x0601D4D4u, (2), (u32)((u32)0), (u32)((u32)0));
    library(0x0601D54Cu, (3), (u32)((u32)635895808), (u32)((u32)256), (u32)((u32)49152));
    library(0x0601D5DCu, (1), (u32)((u32)0));
    library(0x0601D5E8u, (4), (u32)((u32)635953152), (u32)((u32)635953152), (u32)((u32)635953152), (u32)((u32)635953152));
    library(0x0601D4E0u, (2), (u32)((u32)16), (u32)((u32)0));
    library(0x0601D530u, (3), (u32)((u32)635502592), (u32)((u32)256), (u32)((u32)49152));
    library(0x06030674u, (4), (u32)((u32)635559936), (u32)((u32)635559936), (u32)((u32)635559936), (u32)((u32)635559936));
    library(0x06030728u, (1), (u32)((u32)0));
    library(0x06030734u, (1), (u32)((u32)0));
    (s32)library(0x0601CB68u, (1), (u32)((u32)1835075));
    library(0x0603077Cu, (2), (u32)((u32)1), (u32)((u32)5));
    library(0x0603077Cu, (2), (u32)((u32)0), (u32)((u32)4));
    library(0x0603077Cu, (2), (u32)((u32)(-7)), (u32)((u32)6));
    library(0x0603077Cu, (2), (u32)((u32)(-8)), (u32)((u32)7));
    library(0x06030794u, (1), (u32)((u32)2));
    library(0x060307A0u, (1), (u32)((u32)1));
    library(0x06030820u, (1), (u32)((u32)1));
    library(0x060307B4u, (1), (u32)((u32)16384));
    (s32)library(0x0601EF1Eu, (0));
    slRotY((u32)(-8192));
    slRotZ((u32)2048);
    (s32)slCalcPoint((u32)65536, (u32)0, (u32)0, (u32)(fp + 12u));
    (s32)slPopMatrix();
    library(0x06030878u, (1), (u32)((u32)(fp + 12u)));
    library(0x06030AB8u, (1), (u32)((u32)32768));
    library(0x06030ADCu, (1), (u32)((u32)65535));
    (s32)main_start_color_fade((u32)1, (u32)0, (u32)4096, (u32)2048, (u32)0, (u32)0);
    (s32)main_color_fade_task();
    (s32)main_send_palettes();
    w16s(0x0603C564u, (u32)0);
    w16s(0x06039D10u, (u32)3600);
    library(0x06030D60u, (4), (u32)((u32)16), (u32)((u32)48), (u32)((u32)176), (u32)((u32)96));
    library(0x06030D7Cu, (2), (u32)((u32)1), (u32)((u32)3));
    (s32)select_set_window_2((u32)240, (u32)48, (u32)295, (u32)95, (u32)268, (u32)72);
    (s32)select_new_part((u32)9, (u32)(fp + 0u), (u32)0, (u32)0);
    (s32)select_new_part((u32)11, (u32)(fp + 0u), (u32)0, (u32)0);
    (s32)select_new_part((u32)10, (u32)(fp + 0u), (u32)0, (u32)0);
    (place_ = r32u((u32)((u32)(fp + 304u) + (u32)r16s(0x06022512u) * 4u)));
    for ((i_ = 0); (i_ < r16u((u32)((u32)(fp + 288u) + (u32)r16s(0x06022512u) * 2u))); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        w32s((fp + 0u), (u32)((s32)((u32)r16s((u32)(t3 = (u32)place_, (place_ = ((u32)place_ + 2u)), (u32)t3)) << 16)));
        w32s((fp + 4u), (u32)((s32)((u32)r16s((u32)(t5 = (u32)place_, (place_ = ((u32)place_ + 2u)), (u32)t5)) << 16)));
        w32s((fp + 8u), (u32)((s32)((u32)r16s((u32)(t7 = (u32)place_, (place_ = ((u32)place_ + 2u)), (u32)t7)) << 16)));
        (s32)(t10 = (u32)(fp + 0u), t11 = (u32)((u16)r16s((u32)(t9 = (u32)place_, (place_ = ((u32)place_ + 2u)), (u32)t9))), select_new_part((u32)12, (u32)((u32)t10), (u32)((u16)t11), (u32)0));
    }
    (s32)select_new_part((u32)8, (u32)(fp + 0u), (u32)0, (u32)0);
    w16s(0x06014F82u, (u32)0);
    w16s(0x06014F84u, (u32)0);
    w16s(0x06014F86u, (u32)0);
    w16s(0x06014F88u, (u32)0);
    w16s(0x06014F8Cu, (u32)0);
    w16s(0x06014F98u, (u32)0);
    w16s(0x06014F9Au, (u32)32);
    (place_ = 0x25E7DFE0u);
    for ((i_ = 0); (i_ <= 31); (t12 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t12))
    {
        w16s((u32)place_, (u32)0);
        (t13 = (u32)place_, (place_ = ((u32)place_ + 2u)), (u32)t13);
    }
    (s32)select_fill_text((u32)635953152, (u32)64, (u32)64, (u32)3839);
    w32s(0x060FFD30u, (u32)w32s(0x060FFD34u, (u32)w32s(0x060FFD40u, (u32)w32s(0x060FFD44u, (u32)0))));
    library(0x0601D0F0u, (2), (u32)((u32)635961342), (u32)((u32)32768));
    w16s(0x0603C566u, (u32)0);
    w16s(0x0603C568u, (u32)w16s(0x0603C588u, (u32)w16s(0x06039D14u, (u32)w16s(0x0603C580u, (u32)0))));
    w16s(0x0603C584u, (u32)3);
    w16s(0x06039D12u, (u32)((s32)select_draw_kanji_text((u32)r32u((u32)((u32)(fp + 332u) + (u32)r16s(0x06022512u) * 4u)), (u32)635895808)));
    w16s(0x06014F7Cu, (u32)4);
    w32s(0x06039D08u, (u32)2793472);
    w32s(0x06039D0Cu, (u32)635555840);
    (s32)select_put_picture_256((u32)635560750, (u32)6, (u32)5, (u32)32384);
    (s32)select_start_animation((u32)0);
    (s32)select_load_animation((u32)0, (u32)0);
    w16s(0x06014F96u, (u32)0);
    if ((((r16s(0x0602343Eu) != r16s(0x06022512u)) && (!r8u((u32)((u32)0x06023608u + (u32)r16s(0x06022512u))))) && ((r16s(0x06022512u) != 6) || (r16u(0x06023632u) == 6))))
    {
        w16s(0x06014F96u, (u32)((s32)select_draw_kanji_text((u32)((u32)((u32)r32u((u32)((u32)(fp + 332u) + (u32)r16s(0x06022512u) * 4u)) + (u32)((s32)((u32)r16s(0x06039D12u) * (u32)2))) + 1u), (u32)((s32)((u32)((s32)((u32)r16s(0x06039D12u) * (u32)128)) + (u32)635895808)))));
    }
    guest_sp = fp + 360u;
    return 0;
}

/* 0602A988 */
u32 select_briefing_type(void)
{
    u32 briefing_lines_left2_ = 0, briefing_lines_left3_ = 0;
    s32 text_ = 0, briefing_row_now_ = 0, briefing_letter_now_ = 0, value_ = 0, value2_ = 0, briefing_column_now_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
    u32 t11, t12, t13, t14;
    (text_ = (s32)library(0x0601D796u, (2), (u32)((u32)2), (u32)((u32)6)));
    if (((!r16s((u32)((u32)0x0603C566u))) && (!(t1 = 0x06014F7Cu, w16s(t1, (u32)((s32)((u32)r16s(t1) - (u32)1)))))))
    {
        (briefing_column_now_ = (s32)((u32)text_ + (u32)((s32)((u32)r16s(0x0603C568u) * (u32)4))));
        (briefing_row_now_ = (s32)((u32)briefing_column_now_ + (u32)((s32)((u32)r16s(0x0603C588u) * (u32)256))));
        (briefing_letter_now_ = (s32)r16s(0x06039D14u));
        w16s(0x06039D14u, (u32)((s32)((u32)briefing_letter_now_ + (u32)1)));
        (s32)select_put_kanji_16((u32)((s16)briefing_letter_now_), (u32)briefing_row_now_);
        if (((t3 = 0x0603C568u, w16s(t3, (u32)((s32)((u32)r16s(t3) + (u32)1)))) == 10))
        {
            w16s(0x0603C568u, (u32)0);
            (t5 = 0x0603C588u, t6 = (u32)r16s(t5), w16s(t5, (u32)((s32)((u32)((s16)t6) + (u32)1))), (s16)t6);
            (briefing_lines_left2_ = 0x0603C584u);
            if ((!(t7 = (u32)((u32)0x0603C584u), w16s(t7, (u32)((s32)((u32)r16s(t7) - (u32)1))))))
            {
                w16s((u32)((u32)0x0603C566u), (u32)1);
                (value_ = 3);
                w16s((u32)briefing_lines_left2_, (u32)value_);
            }
            else
            {
                if ((r16s(0x0603C588u) > 2))
                {
                    (value_ = 4);
                    (briefing_lines_left2_ = 0x0603C580u);
                    w16s((u32)briefing_lines_left2_, (u32)value_);
                }
            }
        }
        w16s(0x06014F7Cu, (u32)4);
    }
    if ((r16s(0x06039D14u) >= r16s(0x06039D12u)))
    {
        if (r16s(0x06014F96u))
        {
            (t9 = 0x06039D12u, w16s(t9, (u32)((s32)((u32)r16s(t9) + (u32)r16s(0x06014F96u)))));
            w16s(0x06014F96u, (u32)0);
            w16s(0x0603C568u, (u32)0);
            (t10 = 0x0603C588u, t11 = (u32)r16s(t10), w16s(t10, (u32)((s32)((u32)((s16)t11) + (u32)1))), (s16)t11);
            w16s((u32)((u32)0x0603C566u), (u32)1);
            (briefing_lines_left3_ = 0x0603C584u);
            (value2_ = 3);
        }
        else
        {
            (briefing_lines_left3_ = 0x0603C566u);
            (value2_ = (-1));
        }
        w16s((u32)briefing_lines_left3_, (u32)value2_);
    }
    if (r16s((u32)((u32)0x0603C580u)))
    {
        (t12 = 0x060FFD34u, w32s(t12, (u32)((s32)((u32)r32s(t12) + (u32)262144))));
        (t13 = (u32)((u32)0x0603C580u), t14 = (u32)r16s(t13), w16s(t13, (u32)((s32)((u32)((s16)t14) - (u32)1))), (s16)t14);
    }
    return 0;
}

/* 0602AAB0 */
u32 select_briefing_step(void)
{
    const u32 fp = guest_sp -= 16u;
    u32 t1, t2, t3, t4, t5, t6;
    select_briefing_type();
    (s32)select_read_menu_pad();
    if ((((~r16u(0x0603C586u)) & 3584) && (!r16s((u32)((u32)0x0603C566u)))))
    {
        w16s(0x06014F7Cu, (u32)1);
    }
    if ((((~r16u(0x0603C562u)) & 3584) && (r16s((u32)((u32)0x0603C566u)) > 0)))
    {
        w16s((u32)((u32)0x0603C566u), (u32)0);
        if ((r16s(0x0603C588u) > 2))
        {
            w16s((u32)((u32)0x0603C580u), (u32)4);
        }
    }
    w16s(0x06014F84u, (u32)0);
    if ((!(r16u(0x0603C586u) & 16384)))
    {
        w16s(0x06014F84u, (u32)(-1));
    }
    if ((!(r16u(0x0603C586u) & 32768)))
    {
        w16s(0x06014F84u, (u32)1);
    }
    w16s(0x06014F86u, (u32)0);
    if ((!(r16u(0x0603C586u) & 4096)))
    {
        w16s(0x06014F86u, (u32)(-1));
    }
    if ((!(r16u(0x0603C586u) & 8192)))
    {
        w16s(0x06014F86u, (u32)1);
    }
    w16s(0x06014F88u, (u32)0);
    if ((!(r16u(0x0603C586u) & 8)))
    {
        w16s(0x06014F88u, (u32)(-1));
    }
    if ((!(r16u(0x0603C586u) & 128)))
    {
        w16s(0x06014F88u, (u32)1);
    }
    if ((((~r16u(0x0603C562u)) & 3584) && (r16s((u32)((u32)0x0603C566u)) < 0)))
    {
        (s32)(effect_asked((u32)1, 0u), main_sound_play((u32)1));
        w16s(0x0603C564u, (u32)1);
    }
    if ((!r16s(0x06014F9Au)))
    {
        if ((!(r16u(0x0603C562u) & 256)))
        {
            w16s(0x0603C564u, (u32)(-1));
        }
    }
    else
    {
        (t1 = 0x06014F9Au, t2 = (u32)r16s(t1), w16s(t1, (u32)((s32)((u32)((s16)t2) - (u32)1))), (s16)t2);
    }
    if ((!r16s((u32)((u32)0x0603C566u))))
    {
        if ((!(r16s(0x0603C560u) & 3)))
        {
            (s32)select_load_animation((u32)0, (u32)(t3 = 0x06014F98u, t4 = (u32)r16s(t3), w16s(t3, (u32)((s32)((u32)((s16)t4) + (u32)1))), (s16)t4));
            if ((r16s(0x06014F98u) == 12))
            {
                w16s(0x06014F98u, (u32)1);
            }
        }
    }
    else
    {
        if ((((r16s(0x06014F98u) != 9) && (r16s(0x06014F98u) != 1)) && (!(r16s(0x0603C560u) & 3))))
        {
            (s32)select_load_animation((u32)0, (u32)(t5 = 0x06014F98u, t6 = (u32)r16s(t5), w16s(t5, (u32)((s32)((u32)((s16)t6) + (u32)1))), (s16)t6));
            if ((r16s(0x06014F98u) == 12))
            {
                w16s(0x06014F98u, (u32)1);
            }
        }
    }
    guest_sp = fp + 16u;
    return 0;
}

/* 0602AC78 */
u32 select_end_briefing(void)
{
    s32 i_ = 0;
    u32 t1;
    (i_ = 0);
    do
    {
        (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1);
        select_menu_frame();
    }
    while ((i_ <= 31));
    return 0;
}

/* 0602ACA4 */
u32 select_briefing(void)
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
    select_init_briefing();
    (s32)main_start_color_offset_fade((u32)0, (u32)67, (u32)16, (u32)(fp + 0u), (u32)(fp + 12u));
    slSynch();
    library(0x0601D104u, (0));
    slSynch();
    while ((!r16s(0x0603C564u)))
    {
        select_menu_frame();
        select_briefing_step();
        if ((s32)main_soft_reset_asked())
        {
            w16s(0x0603C564u, (u32)(-1));
        }
    }
    (s32)main_start_color_offset_fade((u32)0, (u32)67, (u32)16, (u32)(fp + 12u), (u32)(fp + 0u));
    select_end_briefing();
    guest_sp = fp + 40u;
    return 0;
}

/* 0602AD68 */
u32 select_start_animation(u32 a0)
{
    const u32 fp = guest_sp -= 8u;
    s16 which_ = 0;
    s32 value_ = 0, animation_data_now_ = 0;
    (which_ = (s16)a0);
    (animation_data_now_ = (s32)((u32)r32s(0x06039D08u) + (u32)6));
    w32s(0x06039D00u, (u32)((s32)((u32)((s32)((u32)r16s((u32)((u32)animation_data_now_)) * (u32)65536)) + (u32)r16u((u32)((u32)((s32)((u32)r32s(0x06039D08u) + (u32)8)))))));
    (animation_data_now_ = (s32)((u32)((s32)((u32)which_ * (u32)2)) + (u32)10));
    (value_ = (s32)r16u((u32)((u32)((s32)((u32)animation_data_now_ + (u32)r32s(0x06039D08u))))));
    w16s(0x06039D04u, (u32)r16s((u32)((u32)((s32)((u32)value_ + (u32)r32s(0x06039D08u))))));
    guest_sp = fp + 8u;
    return 0;
}

/* 0602ADAC */
u32 select_load_animation(u32 a0, u32 a1)
{
    s16 which_ = 0, frame_ = 0, count_ = 0, n_ = 0, i_ = 0, run_ = 0;
    u32 base_ = 0, list_ = 0, p_ = 0, from_ = 0, to_ = 0;
    s8 value_ = 0;
    s32 at_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
    u32 t11, t12, t13, t14, t15, t16, t17, t18, t19, t20;
    u32 t21, t22, t23, t24, t25, t26, t27, t28, t29, t30;
    u32 t31, t32;
    (which_ = (s16)a0);
    (frame_ = (s16)a1);
    (list_ = (t5 = (u32)((u32)r32s(0x06039D08u)), t6 = (u32)r16u((u32)((u32)(t3 = (u32)(at_ = (s32)((u32)((s32)((u32)which_ * (u32)2)) + (u32)10)), t4 = (u32)r32s(0x06039D08u), (s32)((u32)((s32)t3) + (u32)((s32)t4))))), ((u32)((u32)t5) + (u32)((u16)t6))));
    (p_ = (u32)((u32)((u32)list_ + (u32)((s32)((u32)frame_ * (u32)6))) + 4u));
    (from_ = (u32)((s32)((u32)r16u((u32)(t8 = (u32)p_, (p_ = ((u32)p_ + 2u)), (u32)t8)) << 16)));
    (from_ = ((u32)from_ + (u32)r32s(0x06039D08u)));
    (from_ = ((u32)from_ + (u32)r16u((u32)p_)));
    (n_ = r16s((u32)((u32)((u32)((u32)list_ + (u32)((s32)((u32)frame_ * (u32)6))) + 2u))));
    if ((n_ >= 0))
    {
        if ((!n_))
        {
            library(0x0601D76Cu, (0));
            library(0x0601D7E8u, (3), (u32)((u32)from_), (u32)((u32)0x06090000u), (u32)((u32)r32s(0x06039D00u)));
        }
        else
        {
            (to_ = (u32)0x06090000u);
            do
            {
                (count_ = (s16)((s32)((u32)r8u((u32)((u32)from_)) + (u32)1)));
                (value_ = r8s((u32)((u32)from_ + 1u)));
                for ((n_ = 0); (n_ < count_); (t9 = (u32)n_, (n_ = (s16)((s32)((u32)n_ + (u32)1))), (s16)t9))
                {
                    w8s((u32)(t10 = (u32)to_, (to_ = ((u32)to_ + 1u)), (u32)t10), (u32)value_);
                }
                (from_ = ((u32)from_ + 2u));
            }
            while ((((u32)((u32)to_)) < ((u32)((u32)((s32)((u32)r32s(0x06039D00u) + (u32)((s32)0x06090000u)))))));
        }
    }
    else
    {
        (to_ = (u32)0x06090000u);
        do
        {
            if ((r8s((u32)from_) < 0))
            {
                (count_ = (s16)((s32)((u32)((s8)(r8s((u32)(t12 = (u32)from_, (from_ = ((u32)from_ + 1u)), (u32)t12)) & 127)) + (u32)1)));
                for ((n_ = 0); (n_ < count_); )
                {
                    if ((r8s((u32)from_) < 0))
                    {
                        (run_ = (s16)((s32)((u32)((s8)(r8s((u32)(t14 = (u32)from_, (from_ = ((u32)from_ + 1u)), (u32)t14)) & 127)) + (u32)1)));
                        (t15 = (u32)n_, (n_ = (s16)((s32)((u32)n_ + (u32)1))), (s16)t15);
                        for ((i_ = 0); (i_ < run_); (t16 = (u32)i_, (i_ = (s16)((s32)((u32)i_ + (u32)1))), (s16)t16))
                        {
                            w8s((u32)(t17 = (u32)to_, (to_ = ((u32)to_ + 1u)), (u32)t17), (u32)r8s((u32)from_));
                        }
                        (t18 = (u32)from_, (from_ = ((u32)from_ + 1u)), (u32)t18);
                        (t19 = (u32)n_, (n_ = (s16)((s32)((u32)n_ + (u32)1))), (s16)t19);
                    }
                    else
                    {
                        (run_ = (s16)((s32)((u32)r8s((u32)(t21 = (u32)from_, (from_ = ((u32)from_ + 1u)), (u32)t21)) + (u32)1)));
                        (t22 = (u32)n_, (n_ = (s16)((s32)((u32)n_ + (u32)1))), (s16)t22);
                        for ((i_ = 0); (i_ < run_); (t23 = (u32)i_, (i_ = (s16)((s32)((u32)i_ + (u32)1))), (s16)t23))
                        {
                            (t27 = (u32)r8s((u32)(t26 = (u32)from_, (from_ = ((u32)from_ + 1u)), (u32)t26)), w8s((u32)(t24 = (u32)to_, (to_ = ((u32)to_ + 1u)), (u32)t24), t27));
                            (t28 = (u32)n_, (n_ = (s16)((s32)((u32)n_ + (u32)1))), (s16)t28);
                        }
                    }
                }
            }
            else
            {
                (to_ = ((u32)to_ + (u32)((s32)((u32)r8s((u32)(t30 = (u32)from_, (from_ = ((u32)from_ + 1u)), (u32)t30)) + (u32)1))));
            }
        }
        while ((((u32)((u32)to_)) < ((u32)((u32)((s32)((u32)r32s(0x06039D00u) + (u32)((s32)0x06090000u)))))));
    }
    (s32)slTransferEntry((u32)0x06090000u, (u32)r32s(0x06039D0Cu), (u32)((u16)r32s(0x06039D00u)));
    if ((!(t31 = (u32)((u32)0x06039D04u), w16u(t31, (u32)((s32)((u32)r16u(t31) - (u32)1))))))
    {
        w16u((u32)((u32)0x06039D04u), (u32)(-1));
    }
    return 0;
}

/* 0602AF24 */
u32 select_next_cleared_navigator(u32 a0, u32 a1)
{
    s16 number_ = 0, value_ = 0;
    (number_ = (s16)a0);
    (value_ = (s16)a1);
    do
    {
        (number_ = (s16)((s32)((u32)number_ + (u32)value_)));
        if ((number_ > 7))
        {
            (number_ = 0);
        }
        if ((number_ < 0))
        {
            (number_ = 7);
        }
    }
    while (((!((number_ <= 6) && r8u((u32)((u32)0x06023608u + (u32)number_)))) && (number_ != 7)));
    return (u32)((s32)number_);
    return 0;
}

/* 0602AF70 */
u32 select_init_navigator_menu(void)
{
    const u32 fp = guest_sp -= 24u;
    u32 p_ = 0;
    s32 i_ = 0, navigators_cleared2_ = 0;
    u32 t1, t2, t3, t4, t5, t6;
    library(0x0601D10Eu, (0));
    slSynch();
    (s32)select_clear_screens();
    library(0x0601D038u, (1), (u32)((u32)0));
    (s32)slDynamicFrame((u32)1);
    library(0x0601D86Cu, (1), (u32)((u32)3));
    library(0x0601D4D4u, (2), (u32)((u32)16), (u32)((u32)0));
    library(0x0601D54Cu, (3), (u32)((u32)635830272), (u32)((u32)2048), (u32)((u32)49152));
    library(0x0601D5E8u, (4), (u32)((u32)635887616), (u32)((u32)635887616), (u32)((u32)635887616), (u32)((u32)635887616));
    library(0x0601D5DCu, (1), (u32)((u32)0));
    (p_ = 0x25E6DFC0u);
    for ((i_ = 0); (i_ <= 31); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        w16s((u32)p_, (u32)0);
        (t2 = (u32)p_, (p_ = ((u32)p_ + 2u)), (u32)t2);
    }
    (p_ = 0x25E6E000u);
    for ((i_ = 0); (i_ <= 4095); (t3 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t3))
    {
        w16s((u32)p_, (u32)1790);
        (t4 = (u32)p_, (p_ = ((u32)p_ + 2u)), (u32)t4);
    }
    library(0x0601D4E0u, (2), (u32)((u32)16), (u32)((u32)0));
    library(0x0601D530u, (3), (u32)((u32)635699200), (u32)((u32)1536), (u32)((u32)49152));
    library(0x06030674u, (4), (u32)((u32)635756544), (u32)((u32)635756544), (u32)((u32)635756544), (u32)((u32)635756544));
    library(0x06030728u, (1), (u32)((u32)0));
    library(0x0601D4ECu, (2), (u32)((u32)0), (u32)((u32)0));
    library(0x0601D538u, (3), (u32)((u32)635764736), (u32)((u32)3072), (u32)((u32)49152));
    library(0x06030D88u, (4), (u32)((u32)635822080), (u32)((u32)635822080), (u32)((u32)635822080), (u32)((u32)635822080));
    library(0x06030E38u, (1), (u32)((u32)0));
    (s32)select_fill_text((u32)635822080, (u32)64, (u32)64, (u32)0);
    library(0x06030734u, (1), (u32)((u32)2));
    library(0x06030760u, (1), (u32)((u32)0));
    library(0x0603073Cu, (1), (u32)((u32)2));
    library(0x06030750u, (1), (u32)((u32)4));
    library(0x06030760u, (1), (u32)((u32)64));
    library(0x06030770u, (1), (u32)((u32)64));
    library(0x0603077Cu, (2), (u32)((u32)3), (u32)((u32)2));
    library(0x0603077Cu, (2), (u32)((u32)1), (u32)((u32)1));
    library(0x0603077Cu, (2), (u32)((u32)0), (u32)((u32)1));
    library(0x0603077Cu, (2), (u32)((u32)(-7)), (u32)((u32)3));
    library(0x0603077Cu, (2), (u32)((u32)(-8)), (u32)((u32)4));
    library(0x06030788u, (2), (u32)((u32)(-7)), (u32)((u32)16));
    library(0x06030794u, (1), (u32)((u32)2));
    library(0x060307A0u, (1), (u32)((u32)1));
    library(0x0601D0F0u, (2), (u32)((u32)635961342), (u32)((u32)32768));
    (s32)main_start_color_fade((u32)1, (u32)0, (u32)4096, (u32)2048, (u32)0, (u32)0);
    (s32)main_color_fade_task();
    (s32)main_send_palettes();
    w32s(0x060FFD30u, (u32)w32s(0x060FFD34u, (u32)w32s(0x060FFD40u, (u32)w32s(0x060FFD44u, (u32)0))));
    w16s(0x060FFD50u, (u32)w16s(0x060FFD52u, (u32)0));
    w16s(0x0603C564u, (u32)0);
    w32s((u32)((u32)(fp + 0u)), (u32)0);
    w32s((u32)((u32)(fp + 0u) + 4u), (u32)0);
    w32s((u32)((u32)(fp + 0u) + 8u), (u32)33554432);
    (s32)select_new_part((u32)13, (u32)(fp + 0u), (u32)0, (u32)0);
    (s32)select_new_part((u32)14, (u32)(fp + 0u), (u32)0, (u32)0);
    (s32)select_new_part((u32)15, (u32)(fp + 0u), (u32)0, (u32)0);
    if ((0 > r16s(0x0602343Eu)))
    {
        w16s(0x0602343Eu, (u32)0);
    }
    w16s(0x06014F7Cu, (u32)0);
    w16s(0x06014F80u, (u32)7);
    (navigators_cleared2_ = (s32)r16s(0x0602343Eu));
    for ((i_ = 0); (6 >= i_); (t5 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t5))
    {
        if (r8u((u32)((u32)0x06023608u + (u32)navigators_cleared2_)))
        {
            w16s(0x06014F80u, (u32)navigators_cleared2_);
        }
        else
        {
            (t6 = (u32)navigators_cleared2_, (navigators_cleared2_ = (s32)((u32)navigators_cleared2_ + (u32)1)), (s32)t6);
            if ((navigators_cleared2_ > 6))
            {
                (navigators_cleared2_ = 0);
            }
            continue;
        }
        break;
    }
    w16s(0x06014F88u, (u32)0);
    w32s(0x06039D08u, (u32)2555904);
    w32s(0x06039D0Cu, (u32)635830272);
    w16s(0x06039D10u, (u32)3600);
    (s32)select_put_picture_256((u32)635888290, (u32)20, (u32)20, (u32)16384);
    select_start_animation((u32)r16s(0x06014F80u));
    select_load_animation((u32)r16s(0x06014F80u), (u32)r16s(0x06014F88u));
    (s32)main_start_color_fade((u32)1, (u32)((s32)((u32)((s32)((u32)r16s(0x06014F80u) * (u32)64)) + (u32)1024)), (u32)5120, (u32)64, (u32)0, (u32)0);
    (s32)main_voice_open((u32)0x0602AF64u);
    (s32)library(0x0601CB68u, (1), (u32)((u32)1572871));
    guest_sp = fp + 24u;
    return 0;
}

/* 0602B2E4 */
u32 select_navigator_menu_step(void)
{
    const u32 fp = guest_sp -= 72u;
    u16 pad_ = 0;
    s32 up_ = 0, down_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
    u32 t11, t12, t13, t14, t15, t16, t17, t18, t19;
    zero(fp + 0u, 8u);
    w16s((fp + 0u), (u32)10);
    w16s((fp + 2u), (u32)16);
    w16s((fp + 4u), (u32)22);
    w16s((fp + 6u), (u32)0);
    zero(fp + 8u, 8u);
    w16s((fp + 8u), (u32)6);
    w16s((fp + 10u), (u32)4);
    w16s((fp + 12u), (u32)14);
    w16s((fp + 14u), (u32)0);
    zero(fp + 16u, 4u);
    w16s((fp + 16u), (u32)35);
    w16s((fp + 18u), (u32)0);
    zero(fp + 20u, 4u);
    w16s((fp + 20u), (u32)24);
    w16s((fp + 22u), (u32)0);
    zero(fp + 24u, 4u);
    w16s((fp + 24u), (u32)24);
    w16s((fp + 26u), (u32)0);
    zero(fp + 28u, 4u);
    w16s((fp + 28u), (u32)19);
    w16s((fp + 30u), (u32)0);
    zero(fp + 32u, 12u);
    w16s((fp + 32u), (u32)6);
    w16s((fp + 34u), (u32)4);
    w16s((fp + 36u), (u32)12);
    w16s((fp + 38u), (u32)8);
    w16s((fp + 40u), (u32)0);
    zero(fp + 44u, 28u);
    w32u((fp + 44u), (u32)(fp + 0u));
    w32u((fp + 48u), (u32)(fp + 8u));
    w32u((fp + 52u), (u32)(fp + 16u));
    w32u((fp + 56u), (u32)(fp + 20u));
    w32u((fp + 60u), (u32)(fp + 24u));
    w32u((fp + 64u), (u32)(fp + 28u));
    w32u((fp + 68u), (u32)(fp + 32u));
    if ((!(r16s(0x0603C560u) & 3)))
    {
        if ((!r16s(0x06014F7Cu)))
        {
            (pad_ = (u16)((s32)select_read_menu_pad()));
            (up_ = (pad_ & 4096));
            if ((!up_))
            {
                w16s(0x06014F80u, (u32)((s32)select_next_cleared_navigator((u32)r16s(0x06014F80u), (u32)(-1))));
                if ((r16s(0x06014F80u) <= 6))
                {
                    select_load_animation((u32)r16s(0x06014F80u), (u32)0);
                    (s32)main_start_color_fade((u32)1, (u32)((s32)((u32)((s32)((u32)r16s(0x06014F80u) * (u32)64)) + (u32)1024)), (u32)5120, (u32)64, (u32)up_, (u32)up_);
                }
                (s32)(effect_asked((u32)0, 0u), main_sound_play((u32)0));
            }
            (down_ = (pad_ & 8192));
            if ((!down_))
            {
                w16s(0x06014F80u, (u32)((s32)select_next_cleared_navigator((u32)r16s(0x06014F80u), (u32)1)));
                if ((r16s(0x06014F80u) <= 6))
                {
                    select_load_animation((u32)r16s(0x06014F80u), (u32)0);
                    (s32)main_start_color_fade((u32)1, (u32)((s32)((u32)((s32)((u32)r16s(0x06014F80u) * (u32)64)) + (u32)1024)), (u32)5120, (u32)64, (u32)down_, (u32)down_);
                }
                (s32)(effect_asked((u32)0, 0u), main_sound_play((u32)0));
            }
            if ((3584 != (r16s(0x0603C562u) & 3584)))
            {
                if ((r16s(0x06014F80u) <= 6))
                {
                    w16s(0x06014F7Cu, (u32)1);
                    w16s(0x06014F82u, (u32)0);
                    w16s(0x06014F84u, (u32)0);
                    w16s(0x06014F86u, (u32)r16s((u32)((u32)r32u((u32)((u32)(fp + 44u) + (u32)r16s(0x06014F80u) * 4u)))));
                    w16s(0x06014F88u, (u32)0);
                    w16s(0x0602343Eu, (u32)r16s(0x06014F80u));
                    (s32)main_voice_play((u32)((s32)((u32)r16s(0x0602343Eu) * (u32)8)), (u32)0);
                }
                else
                {
                    w16s(0x0602343Eu, (u32)(-1));
                    w16s(0x0603C564u, (u32)1);
                }
                (s32)(effect_asked((u32)1, 0u), main_sound_play((u32)1));
            }
            if (((!(r16s(0x0603C562u) & 256)) && (!r16u(0x060234F0u))))
            {
                w16s(0x0603C564u, (u32)(-1));
            }
        }
        else
        {
            switch (r16s(0x06014F7Cu))
            {
                case 1:
                    if ((!r16s(0x06014F84u)))
                    {
                        (t3 = (u32)r16s(0x06014F80u), t4 = (u32)(t1 = 0x06014F88u, t2 = (u32)r16s(t1), w16s(t1, (u32)((s32)((u32)((s16)t2) + (u32)1))), (s16)t2), select_load_animation((u32)((s16)t3), (u32)((s16)t4)));
                        if ((r16s(0x06014F88u) == 12))
                        {
                            if ((r16s(0x06014F86u) > 3))
                            {
                                w16s(0x06014F88u, (u32)1);
                            }
                            else
                            {
                                w16s(0x06014F88u, (u32)9);
                            }
                        }
                    }
                    else
                    {
                        if (((r16s(0x06014F88u) != 1) && (r16s(0x06014F88u) != 9)))
                        {
                            (t7 = (u32)r16s(0x06014F80u), t8 = (u32)(t5 = 0x06014F88u, t6 = (u32)r16s(t5), w16s(t5, (u32)((s32)((u32)((s16)t6) + (u32)1))), (s16)t6), select_load_animation((u32)((s16)t7), (u32)((s16)t8)));
                            if ((r16s(0x06014F88u) == 12))
                            {
                                w16s(0x06014F88u, (u32)1);
                            }
                        }
                    }
                    if (((r16s(0x06014F7Cu) > 0) && (!(t9 = 0x06014F86u, w16s(t9, (u32)((s32)((u32)r16s(t9) - (u32)1)))))))
                    {
                        (t11 = 0x06014F82u, t12 = (u32)r16s(t11), w16s(t11, (u32)((s32)((u32)((s16)t12) + (u32)1))), (s16)t12);
                        (t13 = 0x06014F84u, w16s(t13, (u32)(r16s(t13) ^ 1)));
                        w16s(0x06014F86u, (u32)r16s((u32)((u32)r32u((u32)((u32)(fp + 44u) + (u32)r16s(0x06014F80u) * 4u)) + (u32)r16s(0x06014F82u) * 2u)));
                        if ((!r16s(0x06014F86u)))
                        {
                            (t14 = 0x06014F7Cu, t15 = (u32)r16s(t14), w16s(t14, (u32)((s32)((u32)((s16)t15) + (u32)1))), (s16)t15);
                        }
                    }
                    break;
                    ;
                case 2:
                    if (r16s(0x06014F84u))
                    {
                        if ((r16s(0x06014F88u) == 12))
                        {
                            w16s(0x0603C564u, (u32)1);
                        }
                        else
                        {
                            (t18 = (u32)r16s(0x06014F80u), t19 = (u32)(t16 = 0x06014F88u, t17 = (u32)r16s(t16), w16s(t16, (u32)((s32)((u32)((s16)t17) + (u32)1))), (s16)t17), select_load_animation((u32)((s16)t18), (u32)((s16)t19)));
                        }
                    }
                    else
                    {
                        w16s(0x0603C564u, (u32)1);
                    }
                    break;
                    ;
            }
        }
    }
    guest_sp = fp + 72u;
    return 0;
}

/* 0602B66C */
u32 select_end_navigator_menu(void)
{
    s32 i_ = 0;
    u32 t1;
    (i_ = 0);
    do
    {
        (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1);
        select_menu_frame();
    }
    while ((i_ <= 31));
    (s32)main_voice_close();
    return 0;
}

/* 0602B6A4 */
u32 select_navigator_menu(void)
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
    do
    {
        if ((s32)main_soft_reset_asked())
        {
            break;
        }
        select_init_navigator_menu();
        (s32)main_start_color_offset_fade((u32)0, (u32)71, (u32)16, (u32)(fp + 0u), (u32)(fp + 12u));
        slSynch();
        library(0x0601D104u, (0));
        slSynch();
        for (; ; )
        {
            if (r16s(0x0603C564u))
            {
                break;
            }
            select_menu_frame();
            select_navigator_menu_step();
            if ((s32)main_soft_reset_asked())
            {
                w16s(0x0603C564u, (u32)(-1));
            }
        }
        (s32)main_start_color_offset_fade((u32)0, (u32)71, (u32)16, (u32)(fp + 12u), (u32)(fp + 0u));
        select_end_navigator_menu();
        if ((r16s(0x0603C564u) < 0))
        {
            break;
        }
        (s32)select_stage_menu();
    }
    while ((r16s(0x0603C564u) < 0));
    guest_sp = fp + 40u;
    return 0;
}
