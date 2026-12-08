#include <stdio.h>
#include "encode.h"
#include "types.h"
#include<stdlib.h>
#include"decode.h"



int main(int argc,char *argv[])
{
   
    EncodeInfo encInfo;
    OperationType type = check_operation_type(&argv[1]);
    if(type == e_encode)
    {
        Status s1=read_and_validate_encode_args(argv,&encInfo);
       
        if(s1 == e_failure)
        {
           return 0;
        }
        if(s1 == e_success)
        {
            if(e_success==check_capacity(&encInfo))
            {
                 do_encoding(&encInfo);
            }
            else
            {
                printf("Cannot put the %s file  in %s file\n",encInfo.secret_fname,encInfo.src_image_fname);
            }
            
        }
        
    }
    else if(type == e_decode)
    {
         if(e_failure ==read_and_validate_decode_args(argv,&encInfo))
         {
            printf("Error while validating\n");
            return 0;
         }

         if(e_failure == decode_magic_string(&encInfo))
         {
            printf("Warning ! \n");
            return 0;
         }
         if(e_failure==do_decoding(&encInfo))
         {
        printf("Error while decoding\n");
        return 0;
         }
    }
    else if(type == e_unsupported)
    {
        printf("Unsportted format\n");
    }
}
