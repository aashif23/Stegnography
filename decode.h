#ifndef DECODE_H
#define DECODE_H
#include"encode.h"
#include "common.h"

Status open_files_secret(EncodeInfo *encInfo);

Status close_file(EncodeInfo *encInfo);

Status open_files_decode(EncodeInfo *encInfo);

Status decode_magic_string( EncodeInfo *encInfo);

Status do_decoding(EncodeInfo *encInfo);

Status read_and_validate_decode_args(char* argv[],EncodeInfo *encInfo);

Status decode_secret_file_extn_size(EncodeInfo *encInfo);

/* Encode secret file extenstion */
Status decode_secret_file_extn(EncodeInfo *encInfo);

/* Encode secret file size */
Status decode_secret_file_size(EncodeInfo *encInfo);

/* Encode secret file data*/
Status decode_secret_file_data(EncodeInfo *encInfo);

int decode_byte_from_lsb(EncodeInfo *encInfo);

#endif
