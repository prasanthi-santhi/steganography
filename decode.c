#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "decode.h"
#include "types.h"
#include "common.h"
static unsigned char ch;
Status do_decoding(DecodeInfo *decInfo)
{
    fseek(decInfo -> fptr_stego_image,54,SEEK_SET);
    if(decode_magic_string(decInfo) == e_success)
    {
        printf("magic is decoding successfully\n");
        if(decode_secret_file_extn_size(decInfo) == e_success)
        {
            printf("decode extn size is done\n");
            if(decode_secret_file_extn(decInfo) == e_success)
            {
                printf("decode secret file extn is done\n");
                if(decode_secret_file_size(decInfo) == e_success)
                {
                    printf("decode secret file size is done\n");
                    if(decode_secret_file_data(decInfo) == e_success)
                    {
                        printf("decoded successfully\n");
                        fclose(decInfo -> fptr_stego_image);
                        fclose(decInfo -> fptr_output);
                        return e_success;
                    }
                }
            }
        }
    }
}
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if(strstr(argv[2],".bmp"))
    {
      decInfo -> stego_image_fname = argv[2];
      decInfo -> fptr_stego_image = fopen(decInfo -> stego_image_fname,"r");
      if(decInfo -> fptr_stego_image == NULL)
        {
            printf("fptr stego image file is not open\n");
            return e_failure;
        }
        if(argv[3] == NULL)
        {
            strcpy(decInfo -> output_file,"output");
            return e_success; 
        }
        else
        {
            strcpy(decInfo -> output_file,strtok(argv[3],"."));
            return e_success; 
        }
    }
  return e_failure;        
}
Status decode_magic_string(DecodeInfo *decInfo)
{
    
    decode_data_from_image(strlen(MAGIC_STRING),decInfo -> fptr_stego_image,decInfo -> magic_string);
   
    if(strcmp(decInfo -> magic_string,MAGIC_STRING) == 0)
    {
        printf("Magic string is matched\n");
        return e_success;
    }
    printf("magic string is not mathed\n");
    return e_failure;
}
Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    char buffer[32];
    int size =0;
    fread(buffer,1,32,decInfo -> fptr_stego_image);
    decode_size_from_lsb(&size,buffer);
    decInfo -> secret_file_extn_size = size;
    return e_success;
    
}
Status decode_size_from_lsb(int *size,char *buffer)
{
     int s = 0;
    for (int i = 0; i < 32; i++)
    {
        s = s |((buffer[i]&1)<<(31-i));
    }
   //printf("%d",s);
   *size = s;
}

Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    decode_data_from_image(decInfo -> secret_file_extn_size,decInfo -> fptr_stego_image,decInfo -> extn_secret_file);
    strcat(decInfo -> output_file,decInfo -> extn_secret_file);
   // printf("%s\n",decInfo -> output_file);
    return e_success;
}
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char buffer[32];
    int size =0;
    fread(buffer,1,32,decInfo -> fptr_stego_image);
    decode_size_from_lsb(&size,buffer);
    decInfo -> size_secret_file = size;
    return e_success;       
}
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    decode_data_from_image(decInfo -> size_secret_file,decInfo -> fptr_stego_image,decInfo -> secret_data);
    decInfo -> fptr_output = fopen(decInfo -> output_file,"w");
    if(decInfo -> fptr_output == NULL)
    {
        printf("fail\n");
        return e_failure;
    }
    for(int i=0;i<decInfo -> size_secret_file;i++)
    {
        fprintf(decInfo -> fptr_output,"%c",decInfo -> secret_data[i]);
    }
    //printf("%s\n",decInfo -> secret_data);
    return e_success;
}
Status decode_data_from_image(int size, FILE *fptr_image,char arr[size])
{
    char buffer[8];
    for (int i = 0; i < size; i++)
    {
        fread(buffer,1,8,fptr_image);
        decode_byte_from_lsb(buffer);
        arr[i] = ch;
    }
        
}
Status decode_byte_from_lsb(char *buffer)
{
    ch = 0;
    for (int i = 0; i < 8; i++)
    {
        ch = ch |((buffer[i]&1)<<(7-i));
    }
   //printf("%c",ch);
}





