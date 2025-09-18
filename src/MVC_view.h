#ifndef MVC_VIEW_H
#define MVC_VIEW_H

#include <stdint.h>
#include "lvgl/src/drivers/sdl/lv_sdl_keyboard.h"

#define MAX_USERDEFINED_CALLBACKS 10

uint32_t createView( void );

uint32_t registerItemInKeyboardGroup( lv_group_t *g );

uint32_t registerCallbacks( void ( *inCallbacksArray[] )( lv_event_t * ) );

#endif /* MVC_VIEW_H */