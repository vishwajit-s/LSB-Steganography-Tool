#include <stdio.h>
#include<string.h>
#include"common.h"
#include "encode.h"
#include "types.h"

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

    // Return image capacity
    return width * height * 3;
}

uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);
    long int size = ftell(fptr);
    rewind(fptr);   // 

    return size;
}


/*
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    //step 1 = check source file having .bmp extension or not
    if (strstr(argv[2], ".bmp") != NULL)
    {
        encInfo->src_image_fname = argv[2];
       // return e_success;
    }

    else
    {   
        printf("ERROR: Source file should be of .bmp\n");
        return e_failure;
    }

    //step 2 = check secret file having extn or not
    if(strstr(argv[3],".txt") != NULL)
    {
        encInfo ->secret_fname = argv[3];
    }

    else
    {   
        printf("ERROR: Source file should be of .bmp\n");
        return e_failure;
    }

    //step 3 = option file passed or not
      if (argv[4] != NULL)
    {
        if (strstr(argv[4], ".bmp") != NULL)
        {
            encInfo->stego_image_fname = argv[4];
        }
        else
        {
            printf("ERROR: Output file should be .bmp\n");
            return e_failure;
        }
    }
    else
    {
        encInfo->stego_image_fname = "stego.bmp";
    }

    return e_success;




    //step1 -> check source file name having .bmp present or not
            // no -> return e_failure
            // yes -> store source file name into encInfo->src_image_fname
    //step2 -> check secret file having extn or not
            // no -> return e_failure
            // yes -> store secret file name into encInfo->src_image_fname
    // step3 -> check optional file is passed or not
            // yes -> check the file having .bmp or not
                    // no -> return e_failure
                    //yes -> store the file name into encInfo->stego_image_fname
            // no -> store default name to encInfo->stego_image_fname = "stego.bmp";
    //step4 -> return e_success
}

Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "rb");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

        return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "rb");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

        return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");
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

Status check_capacity(EncodeInfo *encInfo)
{
  
    // step1 -> 
    encInfo->image_capacity = get_image_size_for_bmp(encInfo ->fptr_src_image);



    // step2 -> find secret file size 
    encInfo->size_secret_file = get_file_size(encInfo -> fptr_secret);

    // step3 -> compare
    if((encInfo->image_capacity) > (16 + 32 + 32 + 32 + 54 + (encInfo -> size_secret_file * 8)))
    {
        return e_success;
    }

    else
    {
        printf("capacity exceeded\n");
        return e_failure;
    }
            //yes -> return e_success
            // no -> return e_failure
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
   fseek(fptr_src_image,0,SEEK_SET);
   char arr[54];
   fread(arr,sizeof(char),54,fptr_src_image);
   fwrite(arr,sizeof(char),54,fptr_dest_image);
   return e_success;
}

Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    char buffer[8];
    for(int i=0; i < strlen(magic_string);i++)
    {
        fread(buffer,sizeof(char),8,encInfo -> fptr_src_image);
        if(encode_byte_to_lsb(magic_string[i],buffer))
        {
            fwrite(buffer,sizeof(char),8,encInfo->fptr_stego_image);
        }
    }
    return e_success;
}


Status encode_secret_file_extn_size(int size, EncodeInfo *encInfo)
{
   char buffer[32];
   fread(buffer,sizeof(char),32,encInfo -> fptr_src_image);
   if(encode_size_to_lsb(size,buffer) == e_success)
   {
        printf("File extn secret success\n");
        fwrite(buffer,sizeof(char),32,encInfo -> fptr_stego_image);
        return e_success;
   }
 
}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    char buffer[8];
    char *temp = strstr(file_extn,".");
    
    for(int i=0;temp[i] != 0;i++)
    {
        fread(buffer,sizeof(char),8,encInfo -> fptr_src_image);
        if(encode_byte_to_lsb(temp[i],buffer))
        {
            fwrite(buffer,sizeof(char),8,encInfo->fptr_stego_image);
        }
    }
    return e_success;


}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char buffer[32];
    fread(buffer,sizeof(char),32,encInfo -> fptr_src_image);
    if(encode_size_to_lsb(file_size,buffer) == e_success)
   {
        fwrite(buffer,sizeof(char),32,encInfo -> fptr_stego_image);
        return e_success;
   }

}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    for(int i=0;i<encInfo->size_secret_file;i++)
    {
        char ch = getc(encInfo->fptr_secret);
        char buffer[8];
        fread(buffer,sizeof(char),8,encInfo -> fptr_src_image);
        if(encode_byte_to_lsb(ch,buffer) == e_success)
        {
            fwrite(buffer,sizeof(char),8,encInfo -> fptr_stego_image);
        
        }
    }
    return e_success;
}



Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char ch;

    while (fread(&ch, 1, 1, fptr_src) != 0)
    {
        fwrite(&ch, 1, 1, fptr_dest);
    }

    return e_success;
}




Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for(int i = 7; i >= 0; i--)
    {
        image_buffer[7 - i] =  (image_buffer[7 - i] & 0xFE) | ((data >> i) & 1);
    }

    return e_success;
}



Status encode_size_to_lsb(int size, char *imageBuffer)
{
    for(int i=31;i>=0;i--)
    {
        imageBuffer[31 - i] = (imageBuffer[31 - i] & 0xFE) | ((size >> i) & 1);
 
    }
    return e_success;
}


Status do_encoding(EncodeInfo *encInfo)
{
    if(open_files(encInfo) == e_success)
    {
        if(check_capacity(encInfo) == e_success)
        {
            //next step
            printf("Enough capacity\n");
            if(copy_bmp_header(encInfo -> fptr_src_image,encInfo -> fptr_stego_image) == e_success)
            {
                if(encode_magic_string(MAGIC_STRING,encInfo) ==e_success)
                {
                    printf("MAGIC STRING ENCODING SUCCESFULL\n");
                    char *ptr = strstr(encInfo->secret_fname,".");
                    int extsize = strlen(ptr);
                    
                    if(encode_secret_file_extn_size(extsize,encInfo)== e_success)
                    {
                            if(encode_secret_file_extn(encInfo->secret_fname,encInfo) == e_success)
                            {
                                if(encode_secret_file_size(encInfo -> size_secret_file,encInfo) == e_success)
                                {
                                    if(encode_secret_file_data(encInfo) == e_success)
                                    {
                                        if(copy_remaining_img_data(encInfo->fptr_src_image,encInfo->fptr_stego_image))
                                        {
                                            //printf("ENCODING SUCCESSFULL\n");
                                            return e_success;
                                        }
                                    }
                                }
                            }
                    }
                }

            }

            else
            {
                printf("Failed to copy header\n");
            }

        }

        else
        {
            printf("Capatity is not enough\n");
            return e_failure;
        }
    }

    else
    {
        printf("Failed to open file\n");
        return e_failure;
    }


    //step1 -> call open file(encInfo)
            // e_failure -> print error msg and return e_failure
            // e_success -> print success msg goto next step

    // step2 -> call check_capacity(encInfo)
            // e_failure -> print error msg and return e_failure
            // e_success -> print success msg goto next step

}
