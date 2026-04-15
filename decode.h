#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include<string.h>

#include "types.h"
#include "common.h"

typedef struct DecodeInfo
{
    /* data */
    char *stego_image_fname;
    FILE *fptr_stego_image;

    FILE *fptr_output;

    int extn_size;
    int secret_file_size;

} DecodeInfo;

/*func protypes*/

Status do_decoding(DecodeInfo *decInfo);

char decode_byte_from_lsb(char *buffer);
int decode_size_from_lsb(FILE *fptr_stego);

Status decode_magic_string(FILE *fptr_stego);

#endif
