#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "decode.h"

/* Decode one byte from 8 bytes of image data */
char decode_byte_from_lsb(char *buffer)
{
    char data = 0;

    for(int i = 0; i < 8; i++)
    {
        data |= (buffer[i] & 1) << i;
    }

    return data;
}

/* Decode 32-bit integer from image */
int decode_size_from_lsb(FILE *fptr_stego)
{
    char buffer[32];
    int size = 0;

    fread(buffer, 32, 1, fptr_stego);

    for(int i = 0; i < 32; i++)
    {
        size |= (buffer[i] & 1) << i;
    }

    return size;
}

/* Verify magic string */
Status decode_magic_string(FILE *fptr_stego)
{
    char buffer[8];
    char magic[3];

    /*Skip BMP header*/
    fseek(fptr_stego,54,SEEK_SET);

    for(int i = 0; i < 2; i++)
    {
        fread(buffer, 8, 1, fptr_stego);
        magic[i] = decode_byte_from_lsb(buffer);
    }
    magic[2] = '\0';

    if(strcmp(magic, MAGIC_STRING) != 0)
    {
        return e_failure;
    }

    return e_success;
}

/* Main decoding function */
Status do_decoding(DecodeInfo *decInfo)
{
    char buffer[8];
    char extn[10];
    char ch;

    /* Skip BMP header */
    fseek(decInfo->fptr_stego_image, 54, SEEK_SET);

    /* Check magic string */
    if(decode_magic_string(decInfo->fptr_stego_image) == e_failure)
    {
        printf("ERROR: No hidden data found\n");
        return e_failure;
    }

    printf("Magic string verified\n");

    /* Decode extension size */
    decInfo->extn_size = decode_size_from_lsb(decInfo->fptr_stego_image);

    /* Decode extension */
    for(int i = 0; i < decInfo->extn_size; i++)
    {
        fread(buffer, 8, 1, decInfo->fptr_stego_image);
        extn[i] = decode_byte_from_lsb(buffer);
    }
    extn[decInfo->extn_size] = '\0';

    printf("Secret file extension: %s\n", extn);

    /* Decode secret file size */
    decInfo->secret_file_size = decode_size_from_lsb(decInfo->fptr_stego_image);

    printf("Secret file size: %d bytes\n", decInfo->secret_file_size);

    /* Open output file */
    decInfo->fptr_output = fopen("decoded.txt", "w");

    if(decInfo->fptr_output == NULL)
    {
        printf("ERROR: Unable to open output file\n");
        return e_failure;
    }

    /* Decode secret data */
    for(int i = 0; i < decInfo->secret_file_size; i++)
    {
        fread(buffer, 8, 1, decInfo->fptr_stego_image);
        ch = decode_byte_from_lsb(buffer);
        fwrite(&ch, 1, 1, decInfo->fptr_output);
    }

    printf("Decoding completed successfully\n");

    return e_success;
}
