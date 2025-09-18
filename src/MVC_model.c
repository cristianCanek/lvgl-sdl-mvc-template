#include "MVC_model.h"
#include "lvgl/lvgl.h"

uint32_t getFileContents( char *inFileName, char *outFileContents ) {
    lv_fs_file_t file;
    lv_fs_res_t res;

    char buffer[ 256 ];
    uint32_t bytes_read;

    res = lv_fs_open( &file, "A:resources/file.txt", LV_FS_MODE_RD );

            if (res != LV_FS_RES_OK) {
                // Handle error
                lv_log( "Error[%i]: Could not open file.\n", res );
            }
            else {

                res = lv_fs_read( &file, buffer, sizeof( buffer ) - 1, &bytes_read );

                if ( res != LV_FS_RES_OK ) {
                    // Handle error
                    lv_log( "Error[%i]: Could not read file.\n", res );
                }
                buffer[ bytes_read ] = '\0'; // Null-terminate the string

                lv_fs_close( &file );
            }

    return 0;
}