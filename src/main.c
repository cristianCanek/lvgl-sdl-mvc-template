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

#include "src/lib/driver_backends.h"
#include "src/lib/simulator_util.h"
#include "src/lib/simulator_settings.h"

#include "lvgl/src/drivers/sdl/lv_sdl_keyboard.h"

/* Internal functions */
static void configure_simulator( int argc, char **argv );
static void print_lvgl_version( void );
static void print_usage( void );
static void event_cb( lv_event_t * e );
static void hello_world( void );

/* contains the name of the selected backend if user
 * has specified one on the command line */
static char *selected_backend;

static lv_group_t * g;
static lv_indev_t * keyboard;

/* Global simulator settings, defined in lv_linux_backend.c */
extern simulator_settings_t settings;


/**
 * @brief Print LVGL version
 */
static void print_lvgl_version( void ) {
    fprintf( stdout, "%d.%d.%d-%s\n",
             LVGL_VERSION_MAJOR,
             LVGL_VERSION_MINOR,
             LVGL_VERSION_PATCH,
             LVGL_VERSION_INFO );
}

/**
 * @brief Print usage information
 */
static void print_usage( void ) {
    fprintf( stdout, "\nlvglsim [-V] [-B] [-b backend_name] [-W window_width] [-H window_height]\n\n" );
    fprintf( stdout, "-V print LVGL version\n" );
    fprintf( stdout, "-B list supported backends\n" );
}

/**
 * @brief Configure simulator
 * @description process arguments recieved by the program to select
 * appropriate options
 * @param argc the count of arguments in argv
 * @param argv The arguments
 */
static void configure_simulator( int argc, char **argv ) {
    int opt = 0;

    selected_backend = NULL;
    driver_backends_register();

    const char *env_w = getenv( "LV_SIM_WINDOW_WIDTH" );
    const char *env_h = getenv( "LV_SIM_WINDOW_HEIGHT" );
    
    /* Default values */
    settings.window_width = atoi( env_w ? env_w : "640" );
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

/**
 * @brief entry point
 * @description start the application
 * @param argc the count of arguments in argv
 * @param argv The arguments
 */
int main( int argc, char **argv ) {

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
    hello_world();

    /* Enter the run loop of the selected backend */
    driver_backends_run_loop();

    return 0;
}

static void event_cb( lv_event_t * e ) {
    lv_obj_t * lbl;
    lv_fs_file_t file;
    lv_fs_res_t res;

    char buffer[ 256 ];
    uint32_t bytes_read;

    switch ( lv_indev_get_key( lv_indev_active() ) ) {
        case ( uint32_t ) 97: // A -> btnNorth
            res = lv_fs_open( &file, "A:resources/file.txt", LV_FS_MODE_RD );

            if (res != LV_FS_RES_OK) {
                // Handle error
                lv_log( "Error[%i]: Could not open file.\n", res );
            }
            else {
                lbl = lv_event_get_user_data( e );

                res = lv_fs_read( &file, buffer, sizeof( buffer ) - 1, &bytes_read );

                if ( res != LV_FS_RES_OK ) {
                    // Handle error
                    lv_log( "Error[%i]: Could not read file.\n", res );
                }
                buffer[ bytes_read ] = '\0'; // Null-terminate the string

                lv_fs_close( &file );
                lv_label_set_text( lbl, buffer );
            }
            
            break;
        
        default:
            break;
    }
}

static void hello_world( void ) {
    /* Change the active screen's background color */
    lv_obj_set_style_bg_color( lv_screen_active(), lv_color_hex( 0x003a57 ), LV_PART_MAIN );

    /* Create a white label as title */
    lv_obj_t * labelTitle = lv_label_create( lv_screen_active() );
    lv_label_set_text( labelTitle, "Press 'A' key to load text from file" );
    lv_obj_set_style_text_font( labelTitle, &lv_font_montserrat_32, 0 );
    lv_obj_set_style_text_color( lv_screen_active(), lv_color_hex( 0xffffff ), LV_PART_MAIN );
    lv_obj_align( labelTitle, LV_ALIGN_CENTER, 0, 40 + lv_obj_get_height( lv_screen_active() ) / -2 );

    /* Create a white label, set its text and align it to the center */
    lv_obj_t * labelText = lv_label_create( lv_screen_active() );
    lv_label_set_text( labelText, "<< Text will be shown here >>" );
    lv_obj_set_style_text_color( lv_screen_active(), lv_color_hex( 0xffffff ), LV_PART_MAIN );
    lv_obj_align( labelText, LV_ALIGN_CENTER, 0, 0 );

    lv_obj_add_event_cb( lv_screen_active(), event_cb, LV_EVENT_KEY, labelText );
    lv_group_add_obj( g, lv_screen_active() );
}
