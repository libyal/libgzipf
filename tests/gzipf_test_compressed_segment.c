/*
 * Library compressed_segment type test program
 *
 * Copyright (C) 2019-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <common.h>
#include <file_stream.h>
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "gzipf_test_functions.h"
#include "gzipf_test_libbfio.h"
#include "gzipf_test_libcerror.h"
#include "gzipf_test_libgzipf.h"
#include "gzipf_test_macros.h"
#include "gzipf_test_memory.h"
#include "gzipf_test_unused.h"

#include "../libgzipf/libgzipf_compressed_segment.h"
#include "../libgzipf/libgzipf_libcdata.h"
#include "../libgzipf/libgzipf_libfcache.h"
#include "../libgzipf/libgzipf_libfdata.h"
#include "../libgzipf/libgzipf_segment_descriptor.h"

uint8_t gzipf_test_compressed_segment_data1[ 53 ] = {
	0xf3, 0x48, 0xcd, 0xc9, 0xc9, 0xd7, 0x51, 0xc8, 0xc9, 0x4c, 0x4a, 0xaf, 0xca, 0x2c, 0x48, 0x53,
	0x28, 0x49, 0x2d, 0x2e, 0x51, 0x48, 0xce, 0xcf, 0x2d, 0x28, 0x4a, 0x2d, 0x2e, 0x4e, 0x4d, 0x51,
	0x28, 0x4e, 0x4d, 0xcf, 0x4d, 0xcd, 0x2b, 0x51, 0x48, 0x49, 0x2c, 0x49, 0x54, 0x54, 0xf0, 0x18,
	0x55, 0x4d, 0xa1, 0x6a, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBGZIPF_DLL_IMPORT )

/* Tests the libgzipf_compressed_segment_initialize function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_compressed_segment_initialize(
     void )
{
	libcerror_error_t *error                          = NULL;
	libgzipf_compressed_segment_t *compressed_segment = NULL;
	int result                                        = 0;

#if defined( HAVE_GZIPF_TEST_MEMORY )
	int number_of_malloc_fail_tests                   = 3;
	int number_of_memset_fail_tests                   = 1;
	int test_number                                   = 0;
#endif

	/* Test regular cases
	 */
	result = libgzipf_compressed_segment_initialize(
	          &compressed_segment,
	          53,
	          368,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_segment",
	 compressed_segment );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libgzipf_compressed_segment_free(
	          &compressed_segment,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "compressed_segment",
	 compressed_segment );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libgzipf_compressed_segment_initialize(
	          NULL,
	          53,
	          368,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	compressed_segment = (libgzipf_compressed_segment_t *) 0x12345678UL;

	result = libgzipf_compressed_segment_initialize(
	          &compressed_segment,
	          53,
	          368,
	          &error );

	compressed_segment = NULL;

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_compressed_segment_initialize(
	          &compressed_segment,
	          0,
	          368,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_compressed_segment_initialize(
	          &compressed_segment,
	          (size64_t) MEMORY_MAXIMUM_ALLOCATION_SIZE + 1,
	          368,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_compressed_segment_initialize(
	          &compressed_segment,
	          53,
	          0,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_compressed_segment_initialize(
	          &compressed_segment,
	          53,
	          (size64_t) MEMORY_MAXIMUM_ALLOCATION_SIZE + 1,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_GZIPF_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libgzipf_compressed_segment_initialize with malloc failing
		 */
		gzipf_test_malloc_attempts_before_fail = test_number;

		result = libgzipf_compressed_segment_initialize(
		          &compressed_segment,
		          53,
		          368,
		          &error );

		if( gzipf_test_malloc_attempts_before_fail != -1 )
		{
			gzipf_test_malloc_attempts_before_fail = -1;

			if( compressed_segment != NULL )
			{
				libgzipf_compressed_segment_free(
				 &compressed_segment,
				 NULL );
			}
		}
		else
		{
			GZIPF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			GZIPF_TEST_ASSERT_IS_NULL(
			 "compressed_segment",
			 compressed_segment );

			GZIPF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libgzipf_compressed_segment_initialize with memset failing
		 */
		gzipf_test_memset_attempts_before_fail = test_number;

		result = libgzipf_compressed_segment_initialize(
		          &compressed_segment,
		          53,
		          368,
		          &error );

		if( gzipf_test_memset_attempts_before_fail != -1 )
		{
			gzipf_test_memset_attempts_before_fail = -1;

			if( compressed_segment != NULL )
			{
				libgzipf_compressed_segment_free(
				 &compressed_segment,
				 NULL );
			}
		}
		else
		{
			GZIPF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			GZIPF_TEST_ASSERT_IS_NULL(
			 "compressed_segment",
			 compressed_segment );

			GZIPF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_GZIPF_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( compressed_segment != NULL )
	{
		libgzipf_compressed_segment_free(
		 &compressed_segment,
		 NULL );
	}
	return( 0 );
}

/* Tests the libgzipf_compressed_segment_free function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_compressed_segment_free(
     void )
{
	libcerror_error_t *error                          = NULL;
	libgzipf_compressed_segment_t *compressed_segment = NULL;
	int result                                        = 0;

	/* Test regular cases
	 */
	result = libgzipf_compressed_segment_free(
	          &compressed_segment,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "compressed_segment",
	 compressed_segment );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libgzipf_compressed_segment_free(
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libgzipf_compressed_segment_read_data function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_compressed_segment_read_data(
     void )
{
	uint8_t invalid_data[ 8 ] = {
		0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff };

	libcerror_error_t *error                          = NULL;
	libgzipf_compressed_segment_t *compressed_segment = NULL;
	libgzipf_segment_descriptor_t *segment_descriptor = NULL;
	uint8_t *saved_uncompressed_data                  = NULL;
	int result                                        = 0;

	/* Initialize test
	 */
	result = libgzipf_compressed_segment_initialize(
	          &compressed_segment,
	          53,
	          368,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_segment_descriptor_initialize(
	          &segment_descriptor,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libgzipf_compressed_segment_read_data(
	          compressed_segment,
	          segment_descriptor,
	          gzipf_test_compressed_segment_data1,
	          53,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          compressed_segment->uncompressed_data,
	          "Hello, libgzipf test compressed segment data! ",
	          46 );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if ( defined( HAVE_ZLIB ) && defined( HAVE_ZLIB_INFLATE ) ) || defined( ZLIB_DLL )
	/* Test with non-zero bit offset (inflatePrime path)
	 */
	segment_descriptor->number_of_bits = 4;

	result = libgzipf_compressed_segment_read_data(
	          compressed_segment,
	          segment_descriptor,
	          gzipf_test_compressed_segment_data1,
	          53,
	          &error );

	segment_descriptor->number_of_bits = 0;

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test with truncated compressed data (Z_BUF_ERROR path)
	 */
/* TODO fix test
	result = libgzipf_compressed_segment_read_data(
	          compressed_segment,
	          segment_descriptor,
	          gzipf_test_compressed_segment_data1,
	          10,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );
*/

#endif /* ( defined( HAVE_ZLIB ) && defined( HAVE_ZLIB_INFLATE ) ) || defined( ZLIB_DLL ) */

	/* Test error cases
	 */
	result = libgzipf_compressed_segment_read_data(
	          NULL,
	          segment_descriptor,
	          gzipf_test_compressed_segment_data1,
	          53,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	saved_uncompressed_data               = compressed_segment->uncompressed_data;
	compressed_segment->uncompressed_data = NULL;

	result = libgzipf_compressed_segment_read_data(
	          compressed_segment,
	          segment_descriptor,
	          gzipf_test_compressed_segment_data1,
	          53,
	          &error );

	compressed_segment->uncompressed_data = saved_uncompressed_data;

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_compressed_segment_read_data(
	          compressed_segment,
	          NULL,
	          gzipf_test_compressed_segment_data1,
	          53,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_compressed_segment_read_data(
	          compressed_segment,
	          segment_descriptor,
	          NULL,
	          53,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if ( defined( HAVE_ZLIB ) && defined( HAVE_ZLIB_INFLATE ) ) || defined( ZLIB_DLL )
	result = libgzipf_compressed_segment_read_data(
	          compressed_segment,
	          segment_descriptor,
	          invalid_data,
	          8,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );
#else
	result = libgzipf_compressed_segment_read_data(
	          compressed_segment,
	          segment_descriptor,
	          invalid_data,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );
#endif /* ( defined( HAVE_ZLIB ) && defined( HAVE_ZLIB_INFLATE ) ) || defined( ZLIB_DLL ) */

	/* Clean up
	 */
	result = libgzipf_segment_descriptor_free(
	          &segment_descriptor,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_compressed_segment_free(
	          &compressed_segment,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( segment_descriptor != NULL )
	{
		libgzipf_segment_descriptor_free(
		 &segment_descriptor,
		 NULL );
	}
	if( compressed_segment != NULL )
	{
		libgzipf_compressed_segment_free(
		 &compressed_segment,
		 NULL );
	}
	return( 0 );
}

/* Tests the libgzipf_compressed_segment_read_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_compressed_segment_read_file_io_handle(
     void )
{
	libbfio_handle_t *file_io_handle                  = NULL;
	libcerror_error_t *error                          = NULL;
	libgzipf_compressed_segment_t *compressed_segment = NULL;
	libgzipf_segment_descriptor_t *segment_descriptor = NULL;
	uint8_t *saved_data                               = NULL;
	int result                                        = 0;

	/* Initialize test
	 */
	result = libgzipf_compressed_segment_initialize(
	          &compressed_segment,
	          53,
	          368,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_segment_descriptor_initialize(
	          &segment_descriptor,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = gzipf_test_open_file_io_handle(
	          &file_io_handle,
	          gzipf_test_compressed_segment_data1,
	          53,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libgzipf_compressed_segment_read_file_io_handle(
	          compressed_segment,
	          segment_descriptor,
	          file_io_handle,
	          0,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libgzipf_compressed_segment_read_file_io_handle(
	          NULL,
	          segment_descriptor,
	          file_io_handle,
	          0,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	saved_data                          = compressed_segment->compressed_data;
	compressed_segment->compressed_data = NULL;

	result = libgzipf_compressed_segment_read_file_io_handle(
	          compressed_segment,
	          segment_descriptor,
	          file_io_handle,
	          0,
	          &error );

	compressed_segment->compressed_data = saved_data;

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	saved_data                            = compressed_segment->uncompressed_data;
	compressed_segment->uncompressed_data = NULL;

	result = libgzipf_compressed_segment_read_file_io_handle(
	          compressed_segment,
	          segment_descriptor,
	          file_io_handle,
	          0,
	          &error );

	compressed_segment->uncompressed_data = saved_data;

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_compressed_segment_read_file_io_handle(
	          compressed_segment,
	          NULL,
	          file_io_handle,
	          0,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_compressed_segment_read_file_io_handle(
	          compressed_segment,
	          segment_descriptor,
	          NULL,
	          0,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_compressed_segment_read_file_io_handle(
	          compressed_segment,
	          segment_descriptor,
	          file_io_handle,
	          100,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = gzipf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libgzipf_segment_descriptor_free(
	          &segment_descriptor,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_compressed_segment_free(
	          &compressed_segment,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( segment_descriptor != NULL )
	{
		libgzipf_segment_descriptor_free(
		 &segment_descriptor,
		 NULL );
	}
	if( compressed_segment != NULL )
	{
		libgzipf_compressed_segment_free(
		 &compressed_segment,
		 NULL );
	}
	return( 0 );
}

/* Tests the libgzipf_compressed_segment_read_element_data function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_compressed_segment_read_element_data(
     void )
{
	libbfio_handle_t *file_io_handle                  = NULL;
	libcdata_array_t *segment_descriptors_array       = NULL;
	libcerror_error_t *error                          = NULL;
	libfcache_cache_t *cache                          = NULL;
	libfdata_list_t *list                             = NULL;
	libgzipf_compressed_segment_t *compressed_segment = NULL;
	libgzipf_segment_descriptor_t *segment_descriptor = NULL;
	int element_index                                 = 0;
	int entry_index                                   = 0;
	int result                                        = 0;

	/* Initialize test
	 */
	result = libcdata_array_initialize(
	          &segment_descriptors_array,
	          0,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_segment_descriptor_initialize(
	          &segment_descriptor,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_append_entry(
	          segment_descriptors_array,
	          &entry_index,
	          (intptr_t *) segment_descriptor,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	segment_descriptor = NULL;

	result = libfcache_cache_initialize(
	          &cache,
	          1,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_list_initialize(
	          &list,
	          (intptr_t *) segment_descriptors_array,
	          NULL,
	          NULL,
	          (int (*)(intptr_t *, intptr_t *, libfdata_list_element_t *, libfdata_cache_t *, int, off64_t, size64_t, uint32_t, uint8_t, libcerror_error_t **)) &libgzipf_compressed_segment_read_element_data,
	          NULL,
	          0,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_list_append_element(
	          list,
	          &element_index,
	          0,
	          0,
	          53,
	          0,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_list_set_mapped_size_by_index(
	          list,
	          element_index,
	          368,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = gzipf_test_open_file_io_handle(
	          &file_io_handle,
	          gzipf_test_compressed_segment_data1,
	          53,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases (invokes libgzipf_compressed_segment_read_element_data callback)
	 */
	result = libfdata_list_get_element_value_by_index(
	          list,
	          (intptr_t *) file_io_handle,
	          (libfdata_cache_t *) cache,
	          0,
	          (intptr_t **) &compressed_segment,
	          0,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_segment",
	 compressed_segment );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libgzipf_compressed_segment_read_element_data(
	          NULL,
	          file_io_handle,
	          NULL,
	          (libfdata_cache_t *) cache,
	          0,
	          0,
	          53,
	          0,
	          0,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_compressed_segment_read_element_data(
	          segment_descriptors_array,
	          file_io_handle,
	          NULL,
	          (libfdata_cache_t *) cache,
	          0,
	          0,
	          53,
	          0,
	          0,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = gzipf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfdata_list_free(
	          &list,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfcache_cache_free(
	          &cache,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_free(
	          &segment_descriptors_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libgzipf_segment_descriptor_free,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( list != NULL )
	{
		libfdata_list_free(
		 &list,
		 NULL );
	}
	if( cache != NULL )
	{
		libfcache_cache_free(
		 &cache,
		 NULL );
	}
	if( segment_descriptor != NULL )
	{
		libgzipf_segment_descriptor_free(
		 &segment_descriptor,
		 NULL );
	}
	if( segment_descriptors_array != NULL )
	{
		libcdata_array_free(
		 &segment_descriptors_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libgzipf_segment_descriptor_free,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBGZIPF_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc GZIPF_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] GZIPF_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc GZIPF_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] GZIPF_TEST_ATTRIBUTE_UNUSED )
#endif
{
	GZIPF_TEST_UNREFERENCED_PARAMETER( argc )
	GZIPF_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBGZIPF_DLL_IMPORT )

	GZIPF_TEST_RUN(
	 "libgzipf_compressed_segment_initialize",
	 gzipf_test_compressed_segment_initialize );

	GZIPF_TEST_RUN(
	 "libgzipf_compressed_segment_free",
	 gzipf_test_compressed_segment_free );

	GZIPF_TEST_RUN(
	 "libgzipf_compressed_segment_read_data",
	 gzipf_test_compressed_segment_read_data );

	GZIPF_TEST_RUN(
	 "libgzipf_compressed_segment_read_file_io_handle",
	 gzipf_test_compressed_segment_read_file_io_handle );

	GZIPF_TEST_RUN(
	 "libgzipf_compressed_segment_read_element_data",
	 gzipf_test_compressed_segment_read_element_data );

#endif /* defined( __GNUC__ ) && !defined( LIBGZIPF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBGZIPF_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
