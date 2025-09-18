#include "MVC_view.h"
#include "lvgl/lvgl.h"

static lv_obj_t * labelTitle;
static lv_obj_t * labelText;

uint32_t createView( void ) {

    /* Change the active screen's background color */
    lv_obj_set_style_bg_color( lv_screen_active(), lv_color_hex( 0x003a57 ), LV_PART_MAIN );

    /* Create a white label as title */
    labelTitle = lv_label_create( lv_screen_active() );
    lv_label_set_text( labelTitle, "Press 'A' key to load text from file" );
    lv_obj_set_style_text_font( labelTitle, &lv_font_montserrat_32, 0 );
    lv_obj_set_style_text_color( lv_screen_active(), lv_color_hex( 0xffffff ), LV_PART_MAIN );
    lv_obj_align( labelTitle, LV_ALIGN_CENTER, 0, 40 + lv_obj_get_height( lv_screen_active() ) / -2 );

    /* Create a white label, set its text and align it to the center */
    labelText = lv_label_create( lv_screen_active() );
    lv_label_set_text( labelText, "<< Text will be shown here >>" );
    lv_obj_set_style_text_color( lv_screen_active(), lv_color_hex( 0xffffff ), LV_PART_MAIN );
    lv_obj_align( labelText, LV_ALIGN_CENTER, 0, 0 );

    return 0;
}

uint32_t registerItemInKeyboardGroup( lv_group_t *g ) {

    lv_group_add_obj( g, lv_screen_active() );

    return 0;
}

uint32_t registerCallbacks( void ( *inCallbacksArray[] )( lv_event_t * ) ) {
    lv_obj_add_event_cb( lv_screen_active(), inCallbacksArray[ 0 ], LV_EVENT_KEY, labelText );

    return 0;
}