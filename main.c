/* NAME: VISHWAJIT SAWANT
BATCH : 25036A
DATE : 16/02/2026
PROJECT TITLE : Steaganography
*/


#include <stdio.h>
#include "encode.h"
#include "types.h"
#include <string.h>
#include "decode.h"

OperationType check_operation_type(char *symbol);

int main(int argc, char *argv[])
{
    //step1 -> check_operation_type(argv[1])
    //step2 -> check the return value == e_encode
    if(argc < 2)
    {
        printf("Atleast 4 CLA are necessary\n");
        return 1;
    }

    OperationType ret = check_operation_type(argv[1]);
    
    if(ret == e_encode)
    {
        //declare structure variable EncodeInfo encInfo
        EncodeInfo encInfo;
        //--> read_and_validate_encode_args(pass command line arg, &encInfo) == e_success or e_failure
        if(argc < 4)
        {
            printf("Atleast 4 CLA are necessary\n");
            return 1;
        }
        if(read_and_validate_encode_args(argv, &encInfo) == e_failure)
        {
            printf("Read and Validation Failed\n");  // e_failure -> print error msg and stop the program
            return 1;
        }       // e_success -> next step.
        if(do_encoding(&encInfo) == e_success)  // call do_encoding(&encInfo);
        {
            printf("Encoding : Success\n");   
        }
        else
        {
            printf("Encoding : Failure\n");    //e_failure -> print error msg and stop the program
            return 1;
        }
            
    }
    else if(ret == e_decode)     //if return value == e_decode
    {
       DecodeInfo decInfo;

        if(argc < 3)
        {
            printf("Atleast 3 CLA are necessary\n");
            return 1;
        }

        if(read_and_validate_decode_args(argv, &decInfo) == e_failure)
        {
            printf("Read and Validation Failed\n");  // e_failure -> print error msg and stop the program
            return 1;
        }       // e_success -> next step.
        if(do_decoding(&decInfo) == e_success)  // call do_encoding(&encInfo);
        {
            printf("Decoding : Success\n");   
        }
        else
        {
            printf("Decoding : Failure\n");    //e_failure -> print error msg and stop the program
            return 1;
        }
    }
    else        //if return value == e_unsupported
    {
        printf("Unsupported Function\n");   // -d  -> decode
        return 1;
    } 
    return 0;
}

OperationType check_operation_type(char *symbol)
{
    //step1 -> check it is -e or -d 
    if(strcmp(symbol, "-e") == 0)
        return e_encode;
    // if it is -e return e_encode
    else if(strcmp(symbol, "-d") == 0)
        return e_decode;
    // else if it is -d return e_decode
    else
        return e_unsupported;
    // else return e_unsuported
}