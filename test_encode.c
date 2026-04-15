#include <stdio.h>
#include "encode.h"
#include "types.h"
#include<string.h>
#include "decode.h"


int main(int argc,char *argv[])
{
    EncodeInfo E1;
    /*validate cla 
    if (argc)//argc=2
    print error and terminate program return 0*/

    int res=check_operation_type(argv);
    if(res == e_encode)
    {
        printf("Selected encoding......\n");
        //do encoding
        if (read_and_validate_encode_args(argv,&E1)==e_success)
        {
            printf("INFO : Read and Validate encode_args is success...\n");
            if(do_encoding(&E1)==e_success)
            {
                printf("Encoding is success...\n");
            } else {
                printf("Failed to encode...\n");
                return 0;
            }
        } else {
            printf("Erorr : Failed to read and validate encode_args...\n");
            return 0;
        }
    }
    else if(res == e_decode)
{
    printf("Selected decoding....\n");

    DecodeInfo D1;

    D1.stego_image_fname = argv[2];
    D1.fptr_stego_image = fopen(argv[2], "r");

    if(D1.fptr_stego_image == NULL)
    {
        printf("ERROR: Unable to open stego image\n");
        return 0;
    }

    if(do_decoding(&D1) == e_success)
    {
        printf("Decoding is success...\n");
    }
    else  {
        printf("Decoding failed...\n");
    }
}
    return 0;
}
OperationType check_operation_type(char *argv[])
{
    if(strcmp(argv[1], "-e") == 0)
     {
       return e_encode;
    }
    else if (strcmp(argv[1],"-d")==0)
    {
       return e_decode;
    }
    else 
    {
       return e_unsupported;
    }
}