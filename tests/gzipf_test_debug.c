/*
 * Library debug functions test program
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
#include <narrow_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "gzipf_test_functions.h"
#include "gzipf_test_libbfio.h"
#include "gzipf_test_libcerror.h"
#include "gzipf_test_libgzipf.h"
#include "gzipf_test_macros.h"
#include "gzipf_test_unused.h"

#include "../libgzipf/libgzipf_debug.h"
#include "../libgzipf/libgzipf_libfdatetime.h"
#include "../libgzipf/libgzipf_libuna.h"

#if defined( __GNUC__ ) && !defined( LIBGZIPF_DLL_IMPORT )

#if defined( HAVE_DEBUG_OUTPUT )

/* Tests the libgzipf_debug_print_flags function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_debug_print_flags(
     void )
{
	/* Test invocation of function only
	 */
	libgzipf_debug_print_flags(
	 0x00 );

	libgzipf_debug_print_flags(
	 0xff );

	return( 1 );
}

/* Tests the libgzipf_debug_print_compression_flags function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_debug_print_compression_flags(
     void )
{
	/* Test invocation of function only
	 */
	libgzipf_debug_print_compression_flags(
	 8,
	 0x00 );

	libgzipf_debug_print_compression_flags(
	 8,
	 0xff );

	libgzipf_debug_print_compression_flags(
	 0,
	 0xff );

	return( 1 );
}

/* Tests the libgzipf_debug_print_compression_method function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_debug_print_compression_method(
     void )
{
	const char *string = NULL;
	int result         = 0;

	/* Test regular cases
	 */
	string = libgzipf_debug_print_compression_method(
	          8 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	result = narrow_string_compare(
	          string,
	          "deflate",
	          8 );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	string = libgzipf_debug_print_compression_method(
	          0 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	result = narrow_string_compare(
	          string,
	          "Unknown",
	          8 );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libgzipf_debug_print_posix_time_value function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_debug_print_posix_time_value(
     void )
{
	uint8_t byte_stream[ 4 ] = { 0x01, 0x02, 0x03, 0x04 };

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libgzipf_debug_print_posix_time_value(
	          "gzipf_test_debug_print_posix_time_value",
	          "modification time",
	          byte_stream,
	          4,
	          LIBFDATETIME_ENDIAN_LITTLE,
	          LIBFDATETIME_POSIX_TIME_VALUE_TYPE_SECONDS_32BIT_SIGNED,
	          LIBFDATETIME_STRING_FORMAT_TYPE_CTIME | LIBFDATETIME_STRING_FORMAT_FLAG_DATE_TIME,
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
	result = libgzipf_debug_print_posix_time_value(
	          "gzipf_test_debug_print_posix_time_value",
	          "modification time",
	          NULL,
	          4,
	          LIBFDATETIME_ENDIAN_LITTLE,
	          LIBFDATETIME_POSIX_TIME_VALUE_TYPE_SECONDS_32BIT_SIGNED,
	          LIBFDATETIME_STRING_FORMAT_TYPE_CTIME | LIBFDATETIME_STRING_FORMAT_FLAG_DATE_TIME,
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

	result = libgzipf_debug_print_posix_time_value(
	          "gzipf_test_debug_print_posix_time_value",
	          "modification time",
	          byte_stream,
	          4,
	          LIBFDATETIME_ENDIAN_LITTLE,
	          LIBFDATETIME_POSIX_TIME_VALUE_TYPE_SECONDS_32BIT_SIGNED,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libgzipf_debug_print_string_value function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_debug_print_string_value(
     void )
{
	uint8_t byte_stream[ 5 ] = { 't', 'e', 's', 't', 0 };

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libgzipf_debug_print_string_value(
	          "gzipf_test_debug_print_string_value",
	          "name",
	          NULL,
	          0,
	          LIBUNA_CODEPAGE_ISO_8859_1,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libgzipf_debug_print_string_value(
	          "gzipf_test_debug_print_string_value",
	          "name",
	          byte_stream,
	          5,
	          LIBUNA_CODEPAGE_ISO_8859_1,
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
	result = libgzipf_debug_print_string_value(
	          "gzipf_test_debug_print_string_value",
	          "name",
	          byte_stream,
	          5,
	          -1,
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

/* Tests the libgzipf_debug_print_read_offsets function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_debug_print_read_offsets(
     void )
{
	uint8_t buffer[ 4 ];
	uint8_t data[ 8 ] = { 0, 1, 2, 3, 4, 5, 6, 7 };

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	ssize_t read_count               = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = gzipf_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          8,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_set_track_offsets_read(
	          file_io_handle,
	          1,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libbfio_handle_read_buffer_at_offset(
	              file_io_handle,
	              buffer,
	              4,
	              0,
	              &error );

	GZIPF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 4 );

	/* Test regular cases
	 */
	result = libgzipf_debug_print_read_offsets(
	          file_io_handle,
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
	result = libgzipf_debug_print_read_offsets(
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

	/* Clean up
	 */
	result = gzipf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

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
	return( 0 );
}

#endif /* defined( HAVE_DEBUG_OUTPUT ) */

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

#if defined( HAVE_DEBUG_OUTPUT )

	libgzipf_notify_set_stream(
	 NULL,
	 NULL );
	libgzipf_notify_set_verbose(
	 1 );

	GZIPF_TEST_RUN(
	 "libgzipf_debug_print_flags",
	 gzipf_test_debug_print_flags );

	GZIPF_TEST_RUN(
	 "libgzipf_debug_print_compression_flags",
	 gzipf_test_debug_print_compression_flags );

	GZIPF_TEST_RUN(
	 "libgzipf_debug_print_compression_method",
	 gzipf_test_debug_print_compression_method );

	GZIPF_TEST_RUN(
	 "libgzipf_debug_print_posix_time_value",
	 gzipf_test_debug_print_posix_time_value );

	GZIPF_TEST_RUN(
	 "libgzipf_debug_print_string_value",
	 gzipf_test_debug_print_string_value );

	GZIPF_TEST_RUN(
	 "libgzipf_debug_print_read_offsets",
	 gzipf_test_debug_print_read_offsets );

#endif /* defined( HAVE_DEBUG_OUTPUT ) */

#endif /* defined( __GNUC__ ) && !defined( LIBGZIPF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBGZIPF_DLL_IMPORT )
#if defined( HAVE_DEBUG_OUTPUT )

on_error:
	return( EXIT_FAILURE );

#endif
#endif
}
