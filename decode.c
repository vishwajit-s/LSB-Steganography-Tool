#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "common.h"
#include "decode.h"

#define MAGIC_STRING "#*"

/* Validate arguments */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if (argv[2] && strstr(argv[2], ".bmp") != NULL) //check whether passes file contains bmp extension or not
    {
        decInfo->src_image_fname = argv[2]; //store second argument 
        return e_success; //return success 
    }
    else
    {
        printf("Invalid number of arguments passes\n");
        return e_failure; //if not enough argument passed return failure
    }
}

/* Open input file */
Status open_dfiles(DecodeInfo *decInfo)
{
    decInfo->fptr_src_image = fopen(decInfo->src_image_fname, "rb");

    if (decInfo->fptr_src_image == NULL)
    {
        perror("fopen");
        return e_failure;
    }

    return e_success;
}

/* Main decoding function */
Status do_decoding(DecodeInfo *decInfo)
{
    /* Step 1: Open required files (stego image) */
    if (open_dfiles(decInfo) == e_failure)
    {
        printf("failed to open file\n");
        return e_failure;
    }

    /* Step 2: Skip BMP header (first 54 bytes are header data) */
    fseek(decInfo->fptr_src_image, 54, SEEK_SET);

     /* Step 3: Decode and validate magic string */
    /* This ensures that image contains hidden data */
    if (decode_magic_string(MAGIC_STRING, decInfo) == e_failure)
    {
        printf("failed to decode magic string\n");
        return e_failure;
    }

    /* Step 4: Decode secret file extension size */
    int extn_size;

    if (decode_secret_file_extn_size(&extn_size, decInfo) == e_failure)
    {
        printf("failed to decode secret file extn size \n");
        return e_failure;
    }

     /* Store extension size */
    decInfo->size_extn_file = extn_size;

    /* Step 5: Decode secret file extension (like .txt, .c, etc.) */
    if (decode_secret_file_extn(decInfo) == e_failure)
    {
        printf("failed to decode secret file extn\n");
        return e_failure;
    }

     /* Step 6: Decode secret file size */
    long file_size;
    if (decode_secret_file_size(&file_size, decInfo) == e_failure)
        return e_failure;

    /* Store decoded file size */
    decInfo->size_output_file = file_size;

    /* Create output file name */
    char output_name[50] = "decoded";
    strcat(output_name, decInfo->extn_secret_file);

    decInfo->output_fname = strdup(output_name);

    /* Open output file in write-binary mode */
    decInfo->fptr_output = fopen(decInfo->output_fname, "wb");

    if (decInfo->fptr_output == NULL)
        return e_failure;

    if (decode_secret_file_data(decInfo) == e_failure)
        return e_failure;

    /* Step 9: Close all opened files */
    fclose(decInfo->fptr_src_image);
    fclose(decInfo->fptr_output);

    printf("Decoding Successful\n");
    return e_success;
}

/* Decode magic string */
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo)
{
    char buffer[8];
    char ch;
 /* Read 8 bytes for each character of magic string */
    for (int i = 0; i < strlen(magic_string); i++)
    {
        /* Read 8 bytes from image */
        if (fread(buffer, 1, 8, decInfo->fptr_src_image) != 8)
            return e_failure;

         /* Extract original character from LSBs */
        decode_byte_to_lsb(buffer, &ch);

         /* Compare with expected magic string */
        if (ch != magic_string[i])
            return e_failure;
    }

    return e_success;
}

/* Decode 1 byte from LSB */
Status decode_byte_to_lsb(char *buffer, char *c)
{
    *c = 0;

    /* Combine LSB of each byte to reconstruct original character */
    for (int i = 0; i < 8; i++)
    {
        *c = (*c << 1) | (buffer[i] & 1);
    }

    return e_success;
}

/* Decode extension size */
Status decode_secret_file_extn_size(int *size, DecodeInfo *decInfo)
{
    char buffer[32];

    /* Read 32 bytes (1 LSB per byte) */
    if (fread(buffer, 1, 32, decInfo->fptr_src_image) != 32)
        return e_failure;

    /* Extract integer size from LSBs */
    *size = decode_size_to_lsb(buffer);

    return e_success;
}

/* Decode extension */
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    char buffer[8];
    char ch;

     /* Decode each character of extension */
    for (int i = 0; i < decInfo->size_extn_file; i++)
    {
        if (fread(buffer, 1, 8, decInfo->fptr_src_image) != 8)
            return e_failure;

        decode_byte_to_lsb(buffer, &ch);

        decInfo->extn_secret_file[i] = ch;
    }

        /* Null terminate the extension string */
    decInfo->extn_secret_file[decInfo->size_extn_file] = '\0';

    return e_success;
}

/* Decode secret file size */
Status decode_secret_file_size(long *file_size, DecodeInfo *decInfo)
{
    char buffer[32];

      /* Read 32 bytes from image */
    if (fread(buffer, 1, 32, decInfo->fptr_src_image) != 32)
        return e_failure;

        /* Extract file size from LSBs */
    *file_size = decode_size_to_lsb(buffer);

    return e_success;
}

/* Decode and verify magic string from stego image */
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char buffer[8];
    char ch;

     /* Read 8 bytes for each character of magic string */
    for (long i = 0; i < decInfo->size_output_file; i++)
    {
         /* Read 8 bytes from image */
        if (fread(buffer, 1, 8, decInfo->fptr_src_image) != 8)
            return e_failure;

        /* Extract original character from LSBs */
        decode_byte_to_lsb(buffer, &ch);

        fwrite(&ch, 1, 1, decInfo->fptr_output);
    }

    return e_success;
}

/* Decode 32-bit size */
int decode_size_to_lsb(char *buffer)
{
    int size = 0;

    for (int i = 0; i < 32; i++)
    {
        size = (size << 1) | (buffer[i] & 1);
    }

    return size;
}
