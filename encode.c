#include <stdio.h>
#include "encode.h"
#include "types.h"
#include <string.h>
#include "common.h"

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);
    rewind(fptr_image);
    // Return image capacity
    return width * height * 3;//3 for rgb
    //rewind the file offset
}

/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo -> fptr_src_image == NULL)
    {
    	perror("fopen");//to print reasonable errors
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");//for encoding
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }

    // No failure return e_success
    return e_success;
}
OperationType check_operation_type(char *argv[])
{
    //we are going to compare string so
    //compare argv[1] and checek the option is "-e"nor not
    if(!strcmp(argv[1],"-e"))
    {
        return e_encode;
    }
     //compare argv[1] and checek the option is "-d" or not
    else if(!strcmp(argv[1],"-d"))
    {
    return e_decode;
    }
    else
    return e_unsupported;
}
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    if(strstr(argv[2], ".bmp" ))
    {
        encInfo -> src_image_fname = argv[2];
        // printf("Error: Source image file must be a .bmp file\n");
        // return e_success;
    }
    else
    return e_failure;
    char *ptr = strstr(argv[3], ".txt" );
    if(ptr)
    {
        strcpy(encInfo->extn_secret_file,ptr);
        printf("%s\n",ptr);
        encInfo -> secret_fname = argv[3];
        // printf("Error: Secret file must be a .txt file\n");
        // return e_success;
    }
    else
    return e_failure;
    if(argv[4]==NULL)
    {
        encInfo -> stego_image_fname = "stego.bmp";
        // printf("Error: Output stego image file must be a .bmp file\n");
        return e_success;
    }
    encInfo -> stego_image_fname = argv[4];
    return e_success;
}
Status do_encoding(EncodeInfo *encInfo)
{
    if(open_files (encInfo) == e_success)
    {
        printf("open file's are done\n");
    }
    else
    {
        return e_failure;
    }
    if(check_capacity(encInfo) == e_success)
    {
        printf("check capacity is done\n");
    }
    else
    {
        return e_failure;
    }
    if(copy_bmp_header(encInfo -> fptr_src_image , encInfo -> fptr_stego_image) == e_success)
    {
        printf("header copied successfully\n");
    }
    else
    {
        return e_failure;
    }
    if(encode_magic_string(MAGIC_STRING,encInfo) == e_success)
    {
        printf("copied magic string successfully\n");
    }
    else{
        return e_failure;
    }
    if(encode_secret_file_extn_size(encInfo -> extn_secret_file,encInfo) == e_success)
    {
        printf("encoding secret file extn size is done\n");
    }
    else
    {
        return e_failure;
    }
    if(encode_secret_file_extn(encInfo -> extn_secret_file,encInfo) == e_success)
    {
        printf("encoding of secret file extn is done\n");
    }
    else
    {
        return e_failure;
    }
    if(encode_secret_file_size(encInfo -> size_secret_file,encInfo) == e_success)
    {
        printf("Encoding of secret file size is done\n");
    }
    else{
        return e_failure;
    }
    if(encode_secret_file_data(encInfo) == e_success)
    {
        printf("Encoding of secret file data is done\n");
    }
    else{
        return e_failure;
    }
    if(copy_remaining_img_data(encInfo -> fptr_src_image,encInfo -> fptr_stego_image) == e_success)
    {
        printf("Remaining image data copied\n");
    }
    else
    {
        return e_failure;
    }
    return e_success;  
}
Status check_capacity(EncodeInfo *encInfo)
{
    //to get the size of beatiful.bmp
    encInfo -> image_capacity = get_image_size_for_bmp(encInfo -> fptr_src_image);
    //to get the size of secretfile.txt
    encInfo -> size_secret_file = get_file_size(encInfo -> fptr_secret);
    //if check image can br hold the secret data arenot
    if(encInfo -> image_capacity >= (54 +(2+4+4+4+(encInfo->size_secret_file))*8))
    {
        return e_success;
    }
    else{   
        printf("Error: secret file dont have enough space\n");
        return e_failure;
    }
}
uint get_file_size(FILE *fptr)
{
    //use fseek(fptr,0,SEEk_END)
    fseek(fptr,0,SEEK_END);
    //use ftell to get the offset position
    uint size = ftell(fptr);
    rewind(fptr);
    //print the size and check
    return size;  
}
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    unsigned char header[54];
    //read 54 bytes from src_image using fread
    if(fread(header,1,54,fptr_src_image) != 54)
    {
        return e_failure;
    }
    //write 54 bytes in dest_image using fwrite
    fwrite(header,1,54,fptr_dest_image);
    return e_success;
}
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    int len_magic=strlen(magic_string);
    if(encode_data_to_image (MAGIC_STRING,len_magic,encInfo -> fptr_src_image,encInfo -> fptr_stego_image) == e_failure)
    {
        return e_failure;
    } 
    return e_success;
}
Status encode_secret_file_extn_size(const char *file_extn, EncodeInfo *encInfo)
{
    char image_buffer[32];
    //read 32 bytes from beautiful.bmp
    fread(image_buffer,1,32,encInfo -> fptr_src_image);
    encode_size_to_lsb(strlen(file_extn),image_buffer);
    fwrite(image_buffer,1,32,encInfo -> fptr_stego_image);
    return e_success;
}
Status encode_size_to_lsb(char size,char *image_buffer)
{
    for(int i=0;i<32;i++)
    {
    //get the mab bit from size
    int lsb = (size >> (31-i)) & 1; 
    //claer the lsb bit of image_buffer[i]
    image_buffer[i] = image_buffer[i] & ~1;
    //set the getted in Lsb of image_buffer[i]
    image_buffer[i] = image_buffer[i] | lsb;
    }
}
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{

    encode_data_to_image(encInfo -> extn_secret_file,strlen(file_extn),encInfo ->fptr_src_image,encInfo -> fptr_stego_image);
    return e_success;
}
Status encode_data_to_image(char *data,int size,FILE *fptr_src_image,FILE *fptr_stego_image)
{
    char image_buffer[8];
    for(int i=0;i<size;i++)
    {
        //readed 8 bytes for encoding
        if(fread(image_buffer,1,8,fptr_src_image) != 8)
        return e_failure;
        //emcode_byte_to lsb(data[i],image_buffer)
        encode_byte_to_lsb(data[i], image_buffer);
        if(fwrite(image_buffer,1,8,fptr_stego_image) != 8)
        return e_failure;//writing encoded 8 bytes
    }
    return e_success;
}
Status encode_byte_to_lsb(char data,char *image_buffer)
{
    for(int i=0;i<8;i++)
    {
        //get the msb bit of data
        int bit = (data >> (7-i)) & 1; 
        //clear the lsb bit of image_buffer
        image_buffer[i] = image_buffer[i] & ~1;
        //set the getted bit in lsb of image_buffer
        image_buffer[i] = image_buffer[i] | bit;
    }
    return e_success;
}
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    //read 32 bytes from src file
    char image_buffer[32];
    if(fread(image_buffer,1,32,encInfo -> fptr_src_image) != 32)
    {
        return e_failure;
    }
    //call encode size_to_lsb
    encode_size_to_lsb(file_size,image_buffer);
    //write 32 bytes into stego.bmp
   if(fwrite(image_buffer,1,32,encInfo -> fptr_stego_image) != 32)
   {
    return e_failure;
   }
   return e_success;
}
Status encode_secret_file_data(EncodeInfo *encInfo)
{
  //read data from secret.txt 
    fseek(encInfo -> fptr_secret,0,SEEK_SET);

    for(int i=0;i<encInfo -> size_secret_file;i++)
    {
        fread(encInfo -> secret_data,1,1,encInfo -> fptr_secret);
        //call  encode_data_to_image()
        //call encode_byte_to_lsb()
        encode_data_to_image(encInfo -> secret_data,1,encInfo -> fptr_src_image,encInfo -> fptr_stego_image);
    }

    return e_success;
}
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    //read byte byte upto EOF from src.tile
    char ch;
    while(fread(&ch, 1, 1, fptr_src) == 1)
    {
        //write byte by byte in stego.bmp
        if (fwrite(&ch, 1, 1, fptr_dest) != 1)
            return e_failure;
    }
    fclose(fptr_src);
    fclose(fptr_dest);
    return e_success;
}
/*Status encode_size_to_lsb(char data, char *image_buffer)
{
    //run a loop for 32 times
     for (int i = 0; i < 32; i++)
    {
        //encoding logic
        int shift = 7 - (i % 8);
        int bit = (data >> shift) & 1;
        image_buffer[i] = (image_buffer[i]  & ~1) | bit;
    }
    return e_success;
}*/
 