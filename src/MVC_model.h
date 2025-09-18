#ifndef MVC_MODEL_H
#define MVC_MODEL_H

#include <stdint.h>

#define BUFFERSIZE_FILE_READING 256

uint32_t getFileContents( char *inFileName, char *outFileContents );

#endif /* MVC_MODEL_H */