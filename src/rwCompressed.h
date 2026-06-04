#ifndef RWCompressed_H
#define RWCompressed_H

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include <cstdio>
#include <cstdlib>
#include <blosc2.h>


int readCompressedTIFF(
  long int img_select, 
  bool readdata=false, 
  bool mapData=false
)
{
  std::fseek(fimg, 0, SEEK_END);
  size_t compressed_size = std::ftell(fimg);
  std::rewind(fimg);

  void *compressed = (void*)malloc(compressed_size);
  size_t ret = fread(compressed, 1, compressed_size, fimg);
  if (ret != compressed_size) {
    if (feof(fimg))
      compressed_size = ret;
    else if (ferror(fimg))
      REPORT_ERROR("Could not read compressed file into memory");
  }

  int32_t new_csize = 0, decompressed_size = 0, blocksize = 0;
  blosc2_cbuffer_sizes(compressed, &decompressed_size, &new_csize, &blocksize);
  void *decompressed = (void*)malloc(decompressed_size);

  blosc2_dparams dparams = BLOSC2_DPARAMS_DEFAULTS;
  blosc2_context *dctx = blosc2_create_dctx(dparams);

  int result = blosc2_decompress_ctx(
      dctx, 
      compressed, 
      new_csize, 
      decompressed, 
      decompressed_size
  );

  free(compressed);
  blosc2_free_ctx(dctx);

  readTiffInMemory(decompressed, result, readdata, img_select, mapData);

  free(decompressed);

  return 0;
}


#endif

