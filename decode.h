#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include <string.h>
#include "types.h"

typedef struct Decode_Info
{
    /* Source Image info */
    char *src_image_fname;
    FILE *fptr_src_image;  

    /* Secret File Info */
    char *output_fname;       
    FILE *fptr_output;     
    char extn_secret_file[10];   // increased size
    long size_output_file;   
    long size_extn_file;  

} DecodeInfo;

/* Function Prototypes */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* do decoding function declaration */
Status do_decoding(DecodeInfo *decInfo);

/*open file  function declaration */
Status open_dfiles(DecodeInfo *decInfo);

/*decode magic string  function declaration */
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo);

/*decode secret file extn size  function declaration */
Status decode_secret_file_extn_size(int *size, DecodeInfo *decInfo);

/*decode secret file extn  function declaration */
Status decode_secret_file_extn(DecodeInfo *decInfo);

/*decode secret file size  function declaration */
Status decode_secret_file_size(long *file_size, DecodeInfo *decInfo);

/*decode secret file data  function declaration */
Status decode_secret_file_data(DecodeInfo *decInfo);

/*decode byte to lsb function declaration */
Status decode_byte_to_lsb(char buffer[], char *);

/*decode size to lsb function declaration */
int decode_size_to_lsb(char *buffer);

#endif


