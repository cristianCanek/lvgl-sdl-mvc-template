/*******************************************************************
 *
 * main.c - LVGL simulator for GNU/Linux
 *
 * Based on the original file from the repository
 *
 * @note eventually this file won't contain a main function and will
 * become a library supporting all major operating systems
 *
 * To see how each driver is initialized check the
 * 'src/lib/display_backends' directory
 *
 * - Clean up
 * - Support for multiple backends at once
 *   2025 EDGEMTech Ltd.
 *
 * Author: EDGEMTech Ltd, Erik Tagirov (erik.tagirov@edgemtech.ch)
 *
 ******************************************************************/

#include <unistd.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lvgl/lvgl.h"
#include "lvgl/src/drivers/sdl/lv_sdl_keyboard.h"

#include "src/lib/driver_backends.h"
#include "src/lib/simulator_util.h"
#include "src/lib/simulator_settings.h"

#include "MVC_view.h"
#include "MVC_model.h"


/* Internal functions */
static void configure_simulator( int argc, char **argv );
static void print_lvgl_version( void );
static void print_usage( void );

void userDefinedCallback_00( lv_event_t *e );


/* contains the name of the selected backend if user
 * has specified one on the command line */
static char *selected_backend;

static lv_group_t *g;
static lv_indev_t *keyboard;
static void ( *userDefinedCallbacks[ MAX_USERDEFINED_CALLBACKS ] )( lv_event_t *);

/* Global simulator settings, defined in driver_backends.c */
extern simulator_settings_t settings;


/* Entry point, starts the application */
int main( int argc, char **argv ) {
    uint32_t error = 0;

    configure_simulator( argc, argv );

    /* Initialize LVGL. */
    lv_init();

    /* Initialize the configured backend */
    if ( driver_backends_init_backend( selected_backend ) == -1 ) {
        die( "Failed to initialize display backend" );
    }

    /* Enable for EVDEV support */
#if LV_USE_EVDEV
    if (driver_backends_init_backend("EVDEV") == -1) {
        die("Failed to initialize evdev");
    }
#endif

    /* Add a keyboard to catch key-pressed/key-released events */
    g = lv_group_create();
    keyboard = lv_sdl_keyboard_create();
    lv_indev_set_group( keyboard, g );
    
    /* Run the application */
    error = createView();

    if ( !error ) {
        /* Populate the callbacks array */
        userDefinedCallbacks[ 0 ] = &userDefinedCallback_00;

        error = registerCallbacks( userDefinedCallbacks );

        if ( !error ) {
            error = registerItemInKeyboardGroup( g );

            if ( !error ) {
                /* Enter the run loop of the selected backend */
                driver_backends_run_loop();
            }
            else {
                lv_log( "Error while registering items in groups!" );
            }
        }
        else {
            lv_log( "Error while registering the callbacks!" );
        }
    }
    else {
        lv_log( "Error while creating the view!" );
    }

    return 0;
}


/* Configures the simulator */
static void configure_simulator( int argc, char **argv ) {
    int opt = 0;

    selected_backend = NULL;
    driver_backends_register();

    const char *env_w = getenv( "LV_SIM_WINDOW_WIDTH" );
    const char *env_h = getenv( "LV_SIM_WINDOW_HEIGHT" );
    
    /* Default values */
    settings.window_width  = atoi( env_w ? env_w : "640" );
    settings.window_height = atoi( env_h ? env_h : "480" );

    /* Parse the command-line options. */
    while ( ( opt = getopt( argc, argv, "b:fmW:H:BVh" ) ) != -1 ) {
        switch ( opt ) {
        case 'h':
            print_usage();
            exit( EXIT_SUCCESS );
            break;
        case 'V':
            print_lvgl_version();
            exit( EXIT_SUCCESS );
            break;
        case 'B':
            driver_backends_print_supported();
            exit( EXIT_SUCCESS );
            break;
        case 'b':
            if ( driver_backends_is_supported( optarg ) == 0 ) {
                die( "error no such backend: %s\n", optarg );
            }
            selected_backend = strdup( optarg );
            break;
        case 'W':
            settings.window_width = atoi( optarg );
            break;
        case 'H':
            settings.window_height = atoi( optarg );
            break;
        case ':':
            print_usage();
            die( "Option -%c requires an argument.\n", optopt );
            break;
        case '?':
            print_usage();
            die( "Unknown option -%c.\n", optopt );
        }
    }
}


/* Prints LVGL's version */
static void print_lvgl_version( void ) {
    fprintf( stdout, "%d.%d.%d-%s\n", LVGL_VERSION_MAJOR, LVGL_VERSION_MINOR, LVGL_VERSION_PATCH, LVGL_VERSION_INFO );
}


/* Prints usage information */
static void print_usage( void ) {
    fprintf( stdout, "\nmvc_template [-V] [-B] [-b backend_name] [-W window_width] [-H window_height]\n\n" );
    fprintf( stdout, "-V print LVGL version\n" );
    fprintf( stdout, "-B list supported backends\n" );
}


/* User-defined callback */
void userDefinedCallback_00( lv_event_t *e ) {
    lv_obj_t * lbl;
    char buffer[ BUFFERSIZE_FILE_READING ];

    switch ( lv_indev_get_key( lv_indev_active() ) ) {

        case ( uint32_t ) 97: // If 'A' key was pressed ...
            if ( 0 == getFileContents( "A:resources/file.txt", buffer ) ) {

                /* Get the label to update and set new text */
                lbl = lv_event_get_user_data( e );
                lv_label_set_text( lbl, buffer );
            }
            
            break;
        
        default:
            printf( "No action defined for the key: [ %i ], event: [ %i ]!\n", lv_indev_get_key( lv_indev_active() ), ( uint32_t ) lv_event_get_code( e ) );
            break;
    }
}
