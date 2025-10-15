#ifndef DECODE_H
#define DECODE_H

#include "types.h" // Contains user defined types

/* 
 * Structure to store information required for
 * encoding secret file to source Image
 * Info about output and intermediate data is
 * also stored
 */

#define MAX_SECRET_BUF_SIZE 1//i  byte read from secret
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)//hiding the 1 byte of data into bmp file(1*8)
#define MAX_FILE_SUFFIX 4//file extension file(.txt)4byte

typedef struct _DecodeInfo
{
    
char *stego_image_fname; // input stego image
FILE *fptr_stego_image; 
FILE *fptr_output;
char output_file[30];  //to store decoded output

char magic_string[2];       // store decoded magic string
char extn_secret_file[MAX_FILE_SUFFIX]; // store extension
long size_secret_file;      // store secret file size
char secret_data[100];           // decoded character
uint  secret_file_extn_size;

} DecodeInfo;


/* Encoding function prototype */

/* Check operation type */
//OperationType check_operation_type(char *argv[]);

/* Read and validate Encode args from argv */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Perform the encoding */
Status do_decoding(DecodeInfo *decInfo);

/* Get File pointers for i/p and o/p files */
//Status open_files(DecodeInfo *decInfo);

/* check capacity */
//Status check_capacity(DecodeInfo *decInfo);

/* Get image size */
//uint get_image_size_for_bmp(FILE *fptr_image);

/* Get file size */
//uint get_file_size(FILE *fptr);

/* Copy bmp image header */
//Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image);

/* Store Magic String */
Status decode_magic_string( DecodeInfo *decInfo);

/* Encode secret file extenstion */
Status decode_secret_file_extn(DecodeInfo *decInfo);

/*Encode secret file extension size*/
Status decode_secret_file_extn_size(DecodeInfo *decInfo);

/* Encode secret file size */
Status decode_secret_file_size(DecodeInfo *decInfo);

/* Encode secret file data*/
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Encode function, which does the real encoding */
Status decode_data_from_image(int size, FILE *fptr_src_image,char arr[size]);

/* Encode a byte into LSB of image data array */
Status decode_byte_from_lsb(char *buffer);

/* Encode a size into LSB of image data array */
Status decode_size_from_lsb(int *size, char *image_buffer);

/* Copy remaining image bytes from src to stego image after encoding */
//Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest);

#endif
