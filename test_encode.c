#include <stdio.h>
#include "encode.h"
#include "types.h"
#include<string.h>
#include"decode.h"

int main(int argc,char* argv[])
{
    //datatype name variable name
    EncodeInfo encInfo;
    DecodeInfo decInfo;
    uint img_size;
   
   if(argc < 3)
   {
    printf("argc should be more than 4\n");
    printf("like:./a.out -e beautiful.bmp secret.txt stego.bmp\n");
    return 1;
   }
   else
   {
    // if(!strcmp(argv[1],"-e"))
    // {
        int res=check_operation_type(argv);
        if(res == e_encode)
        {
            int ret=read_and_validate_encode_args(argv,&encInfo);
            if(res == e_success)
            {
                printf("do encoding\n");
                do_encoding(&encInfo);
            }
            else
            {
                printf("encoding is failed\n");
                return 0;
            }
        }
        else if(res == (e_decode))
        {
            //printf("hello\n");
            if(read_and_validate_decode_args(argv,&decInfo) == e_success)
            {
                printf("do decoding\n");
                do_decoding(&decInfo);
            }
        }
        else 
        {
            printf("both encoding and decoding is failed\n");
            return 0;
        } 
    // }
   // Test get_image_size_for_bmp
    // img_size = get_image_size_for_bmp(encInfo.fptr_src_image);
    // printf("INFO: Image size = %u\n", img_size);

    return 0;
}
}
