#ifndef MVC_VIEW_H
#define MVC_VIEW_H

#include <stdint.h>

uint32_t createView( void );

uint32_t registerCallbacks( void *inCallbacksArray[] );

uint32_t registerItemsInGroups( void *inGroupsArray[] );

#endif /* MVC_VIEW_H */