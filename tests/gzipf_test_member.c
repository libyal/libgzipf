/*
 * Library member type test program
 *
 * Copyright (C) 2019-2027, Joachim Metz <joachim.metz@gmail.com>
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

#include "gzipf_test_libcerror.h"
#include "gzipf_test_libgzipf.h"
#include "gzipf_test_macros.h"
#include "gzipf_test_memory.h"
#include "gzipf_test_unused.h"

#include "../libgzipf/libgzipf_io_handle.h"
#include "../libgzipf/libgzipf_member.h"
#include "../libgzipf/libgzipf_member_descriptor.h"

#if defined( __GNUC__ ) && !defined( LIBGZIPF_DLL_IMPORT )

/* Creates a test member descriptor with optional name and comments
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_member_create_descriptor(
     libgzipf_member_descriptor_t **member_descriptor,
     int with_strings,
     libcerror_error_t **error )
{
	void *memcpy_result = NULL;
	int result          = 0;

	result = libgzipf_member_descriptor_initialize(
	          member_descriptor,
	          error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "member_descriptor",
	 *member_descriptor );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 *error );

	( *member_descriptor )->modification_time = 0x501416d7UL;

	if( with_strings != 0 )
	{
		( *member_descriptor )->name = (uint8_t *) memory_allocate(
		                                            9 );

		GZIPF_TEST_ASSERT_IS_NOT_NULL(
		 "member_descriptor->name",
		 ( *member_descriptor )->name );

		memcpy_result = memory_copy(
		                 ( *member_descriptor )->name,
		                 "test.txt",
		                 9 );

		GZIPF_TEST_ASSERT_IS_NOT_NULL(
		 "memcpy_result",
		 memcpy_result );

		( *member_descriptor )->name_size = 9;

		( *member_descriptor )->comments = (uint8_t *) memory_allocate(
		                                                13 );

		GZIPF_TEST_ASSERT_IS_NOT_NULL(
		 "member_descriptor->comments",
		 ( *member_descriptor )->comments );

		memcpy_result = memory_copy(
		                 ( *member_descriptor )->comments,
		                 "test comment",
		                 13 );

		GZIPF_TEST_ASSERT_IS_NOT_NULL(
		 "memcpy_result",
		 memcpy_result );

		( *member_descriptor )->comments_size = 13;
	}
	return( 1 );

on_error:
	if( *member_descriptor != NULL )
	{
		libgzipf_member_descriptor_free(
		 member_descriptor,
		 NULL );
	}
	return( 0 );
}

/* Tests the libgzipf_member_initialize function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_member_initialize(
     void )
{
	libcerror_error_t *error                        = NULL;
	libgzipf_io_handle_t *io_handle                 = NULL;
	libgzipf_member_descriptor_t *member_descriptor = NULL;
	libgzipf_member_t *member                       = NULL;
	int result                                      = 0;

#if defined( HAVE_GZIPF_TEST_MEMORY )
	int number_of_malloc_fail_tests                 = 2;
	int number_of_memset_fail_tests                 = 1;
	int test_number                                 = 0;
#endif

	/* Initialize test
	 */
	result = libgzipf_io_handle_initialize(
	          &io_handle,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libgzipf_member_descriptor_initialize(
	          &member_descriptor,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "member_descriptor",
	 member_descriptor );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libgzipf_member_initialize(
	          &member,
	          io_handle,
	          NULL,
	          member_descriptor,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "member",
	 member );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libgzipf_member_free(
	          &member,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "member",
	 member );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libgzipf_member_initialize(
	          NULL,
	          io_handle,
	          NULL,
	          member_descriptor,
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

	member = (libgzipf_member_t *) 0x12345678UL;

	result = libgzipf_member_initialize(
	          &member,
	          io_handle,
	          NULL,
	          member_descriptor,
	          &error );

	member = NULL;

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_member_initialize(
	          &member,
	          io_handle,
	          NULL,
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

#if defined( HAVE_GZIPF_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libgzipf_member_initialize with malloc failing
		 */
		gzipf_test_malloc_attempts_before_fail = test_number;

		result = libgzipf_member_initialize(
		          &member,
		          io_handle,
		          NULL,
		          member_descriptor,
		          &error );

		if( gzipf_test_malloc_attempts_before_fail != -1 )
		{
			gzipf_test_malloc_attempts_before_fail = -1;

			if( member != NULL )
			{
				libgzipf_member_free(
				 &member,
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
			 "member",
			 member );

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
		/* Test libgzipf_member_initialize with memset failing
		 */
		gzipf_test_memset_attempts_before_fail = test_number;

		result = libgzipf_member_initialize(
		          &member,
		          io_handle,
		          NULL,
		          member_descriptor,
		          &error );

		if( gzipf_test_memset_attempts_before_fail != -1 )
		{
			gzipf_test_memset_attempts_before_fail = -1;

			if( member != NULL )
			{
				libgzipf_member_free(
				 &member,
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
			 "member",
			 member );

			GZIPF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_GZIPF_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libgzipf_member_descriptor_free(
	          &member_descriptor,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "member_descriptor",
	 member_descriptor );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libgzipf_io_handle_free(
	          &io_handle,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( member != NULL )
	{
		libgzipf_member_free(
		 &member,
		 NULL );
	}
	if( member_descriptor != NULL )
	{
		libgzipf_member_descriptor_free(
		 &member_descriptor,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libgzipf_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libgzipf_member_get_modification_time function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_member_get_modification_time(
     void )
{
	libcerror_error_t *error                        = NULL;
	libgzipf_member_descriptor_t *member_descriptor = NULL;
	libgzipf_member_t *member                       = NULL;
	uint32_t modification_time                      = 0;
	int result                                      = 0;

	/* Initialize test
	 */
	result = gzipf_test_member_create_descriptor(
	          &member_descriptor,
	          0,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_member_initialize(
	          &member,
	          NULL,
	          NULL,
	          member_descriptor,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libgzipf_member_get_modification_time(
	          member,
	          &modification_time,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_EQUAL_UINT32(
	 "modification_time",
	 modification_time,
	 (uint32_t) 0x501416d7UL );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libgzipf_member_get_modification_time(
	          NULL,
	          &modification_time,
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

	result = libgzipf_member_get_modification_time(
	          member,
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
	result = libgzipf_member_free(
	          &member,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_member_descriptor_free(
	          &member_descriptor,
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
	if( member != NULL )
	{
		libgzipf_member_free(
		 &member,
		 NULL );
	}
	if( member_descriptor != NULL )
	{
		libgzipf_member_descriptor_free(
		 &member_descriptor,
		 NULL );
	}
	return( 0 );
}

/* Tests the libgzipf_member_get_utf8_name_size function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_member_get_utf8_name_size(
     void )
{
	libcerror_error_t *error                        = NULL;
	libgzipf_member_descriptor_t *member_descriptor = NULL;
	libgzipf_member_t *member                       = NULL;
	size_t utf8_string_size                         = 0;
	int result                                      = 0;

	/* Test regular case without name
	 */
	result = gzipf_test_member_create_descriptor(
	          &member_descriptor,
	          0,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_member_initialize(
	          &member,
	          NULL,
	          NULL,
	          member_descriptor,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_member_get_utf8_name_size(
	          member,
	          &utf8_string_size,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 0 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libgzipf_member_free(
	          &member,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_member_descriptor_free(
	          &member_descriptor,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular case with name
	 */
	result = gzipf_test_member_create_descriptor(
	          &member_descriptor,
	          1,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_member_initialize(
	          &member,
	          NULL,
	          NULL,
	          member_descriptor,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_member_get_utf8_name_size(
	          member,
	          &utf8_string_size,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 9 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libgzipf_member_get_utf8_name_size(
	          NULL,
	          &utf8_string_size,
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

	result = libgzipf_member_get_utf8_name_size(
	          member,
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
	result = libgzipf_member_free(
	          &member,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_member_descriptor_free(
	          &member_descriptor,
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
	if( member != NULL )
	{
		libgzipf_member_free(
		 &member,
		 NULL );
	}
	if( member_descriptor != NULL )
	{
		libgzipf_member_descriptor_free(
		 &member_descriptor,
		 NULL );
	}
	return( 0 );
}

/* Tests the libgzipf_member_get_utf8_name function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_member_get_utf8_name(
     void )
{
	uint8_t utf8_string[ 512 ];

	libcerror_error_t *error                        = NULL;
	libgzipf_member_descriptor_t *member_descriptor = NULL;
	libgzipf_member_t *member                       = NULL;
	int result                                      = 0;

	/* Initialize test
	 */
	result = gzipf_test_member_create_descriptor(
	          &member_descriptor,
	          1,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_member_initialize(
	          &member,
	          NULL,
	          NULL,
	          member_descriptor,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libgzipf_member_get_utf8_name(
	          member,
	          utf8_string,
	          512,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          utf8_string,
	          "test.txt",
	          9 );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libgzipf_member_get_utf8_name(
	          NULL,
	          utf8_string,
	          512,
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

	result = libgzipf_member_get_utf8_name(
	          member,
	          NULL,
	          512,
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

	result = libgzipf_member_get_utf8_name(
	          member,
	          utf8_string,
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
	result = libgzipf_member_free(
	          &member,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_member_descriptor_free(
	          &member_descriptor,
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
	if( member != NULL )
	{
		libgzipf_member_free(
		 &member,
		 NULL );
	}
	if( member_descriptor != NULL )
	{
		libgzipf_member_descriptor_free(
		 &member_descriptor,
		 NULL );
	}
	return( 0 );
}

/* Tests the libgzipf_member_get_utf16_name_size function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_member_get_utf16_name_size(
     void )
{
	libcerror_error_t *error                        = NULL;
	libgzipf_member_descriptor_t *member_descriptor = NULL;
	libgzipf_member_t *member                       = NULL;
	size_t utf16_string_size                        = 0;
	int result                                      = 0;

	/* Initialize test
	 */
	result = gzipf_test_member_create_descriptor(
	          &member_descriptor,
	          1,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_member_initialize(
	          &member,
	          NULL,
	          NULL,
	          member_descriptor,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libgzipf_member_get_utf16_name_size(
	          member,
	          &utf16_string_size,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 9 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libgzipf_member_get_utf16_name_size(
	          NULL,
	          &utf16_string_size,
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

	result = libgzipf_member_get_utf16_name_size(
	          member,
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
	result = libgzipf_member_free(
	          &member,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_member_descriptor_free(
	          &member_descriptor,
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
	if( member != NULL )
	{
		libgzipf_member_free(
		 &member,
		 NULL );
	}
	if( member_descriptor != NULL )
	{
		libgzipf_member_descriptor_free(
		 &member_descriptor,
		 NULL );
	}
	return( 0 );
}

/* Tests the libgzipf_member_get_utf16_name function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_member_get_utf16_name(
     void )
{
	uint16_t utf16_string[ 512 ];

	libcerror_error_t *error                        = NULL;
	libgzipf_member_descriptor_t *member_descriptor = NULL;
	libgzipf_member_t *member                       = NULL;
	int result                                      = 0;

	/* Initialize test
	 */
	result = gzipf_test_member_create_descriptor(
	          &member_descriptor,
	          1,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_member_initialize(
	          &member,
	          NULL,
	          NULL,
	          member_descriptor,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libgzipf_member_get_utf16_name(
	          member,
	          utf16_string,
	          512,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_string[ 0 ]",
	 utf16_string[ 0 ],
	 (uint16_t) 't' );

	GZIPF_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_string[ 8 ]",
	 utf16_string[ 8 ],
	 (uint16_t) 0 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libgzipf_member_get_utf16_name(
	          NULL,
	          utf16_string,
	          512,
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

	result = libgzipf_member_get_utf16_name(
	          member,
	          NULL,
	          512,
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

	result = libgzipf_member_get_utf16_name(
	          member,
	          utf16_string,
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
	result = libgzipf_member_free(
	          &member,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_member_descriptor_free(
	          &member_descriptor,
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
	if( member != NULL )
	{
		libgzipf_member_free(
		 &member,
		 NULL );
	}
	if( member_descriptor != NULL )
	{
		libgzipf_member_descriptor_free(
		 &member_descriptor,
		 NULL );
	}
	return( 0 );
}

/* Tests the libgzipf_member_get_utf8_comments_size function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_member_get_utf8_comments_size(
     void )
{
	libcerror_error_t *error                        = NULL;
	libgzipf_member_descriptor_t *member_descriptor = NULL;
	libgzipf_member_t *member                       = NULL;
	size_t utf8_string_size                         = 0;
	int result                                      = 0;

	/* Initialize test
	 */
	result = gzipf_test_member_create_descriptor(
	          &member_descriptor,
	          1,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_member_initialize(
	          &member,
	          NULL,
	          NULL,
	          member_descriptor,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libgzipf_member_get_utf8_comments_size(
	          member,
	          &utf8_string_size,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 13 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libgzipf_member_get_utf8_comments_size(
	          NULL,
	          &utf8_string_size,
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

	result = libgzipf_member_get_utf8_comments_size(
	          member,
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
	result = libgzipf_member_free(
	          &member,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_member_descriptor_free(
	          &member_descriptor,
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
	if( member != NULL )
	{
		libgzipf_member_free(
		 &member,
		 NULL );
	}
	if( member_descriptor != NULL )
	{
		libgzipf_member_descriptor_free(
		 &member_descriptor,
		 NULL );
	}
	return( 0 );
}

/* Tests the libgzipf_member_get_utf8_comments function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_member_get_utf8_comments(
     void )
{
	uint8_t utf8_string[ 512 ];

	libcerror_error_t *error                        = NULL;
	libgzipf_member_descriptor_t *member_descriptor = NULL;
	libgzipf_member_t *member                       = NULL;
	int result                                      = 0;

	/* Initialize test
	 */
	result = gzipf_test_member_create_descriptor(
	          &member_descriptor,
	          1,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_member_initialize(
	          &member,
	          NULL,
	          NULL,
	          member_descriptor,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libgzipf_member_get_utf8_comments(
	          member,
	          utf8_string,
	          512,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          utf8_string,
	          "test comment",
	          13 );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libgzipf_member_get_utf8_comments(
	          NULL,
	          utf8_string,
	          512,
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

	result = libgzipf_member_get_utf8_comments(
	          member,
	          NULL,
	          512,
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

	result = libgzipf_member_get_utf8_comments(
	          member,
	          utf8_string,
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
	result = libgzipf_member_free(
	          &member,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_member_descriptor_free(
	          &member_descriptor,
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
	if( member != NULL )
	{
		libgzipf_member_free(
		 &member,
		 NULL );
	}
	if( member_descriptor != NULL )
	{
		libgzipf_member_descriptor_free(
		 &member_descriptor,
		 NULL );
	}
	return( 0 );
}

/* Tests the libgzipf_member_get_utf16_comments_size function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_member_get_utf16_comments_size(
     void )
{
	libcerror_error_t *error                        = NULL;
	libgzipf_member_descriptor_t *member_descriptor = NULL;
	libgzipf_member_t *member                       = NULL;
	size_t utf16_string_size                        = 0;
	int result                                      = 0;

	/* Initialize test
	 */
	result = gzipf_test_member_create_descriptor(
	          &member_descriptor,
	          1,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_member_initialize(
	          &member,
	          NULL,
	          NULL,
	          member_descriptor,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libgzipf_member_get_utf16_comments_size(
	          member,
	          &utf16_string_size,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 13 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libgzipf_member_get_utf16_comments_size(
	          NULL,
	          &utf16_string_size,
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

	result = libgzipf_member_get_utf16_comments_size(
	          member,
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
	result = libgzipf_member_free(
	          &member,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_member_descriptor_free(
	          &member_descriptor,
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
	if( member != NULL )
	{
		libgzipf_member_free(
		 &member,
		 NULL );
	}
	if( member_descriptor != NULL )
	{
		libgzipf_member_descriptor_free(
		 &member_descriptor,
		 NULL );
	}
	return( 0 );
}

/* Tests the libgzipf_member_get_utf16_comments function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_member_get_utf16_comments(
     void )
{
	uint16_t utf16_string[ 512 ];

	libcerror_error_t *error                        = NULL;
	libgzipf_member_descriptor_t *member_descriptor = NULL;
	libgzipf_member_t *member                       = NULL;
	int result                                      = 0;

	/* Initialize test
	 */
	result = gzipf_test_member_create_descriptor(
	          &member_descriptor,
	          1,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_member_initialize(
	          &member,
	          NULL,
	          NULL,
	          member_descriptor,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libgzipf_member_get_utf16_comments(
	          member,
	          utf16_string,
	          512,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_string[ 0 ]",
	 utf16_string[ 0 ],
	 (uint16_t) 't' );

	GZIPF_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_string[ 12 ]",
	 utf16_string[ 12 ],
	 (uint16_t) 0 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libgzipf_member_get_utf16_comments(
	          NULL,
	          utf16_string,
	          512,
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

	result = libgzipf_member_get_utf16_comments(
	          member,
	          NULL,
	          512,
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

	result = libgzipf_member_get_utf16_comments(
	          member,
	          utf16_string,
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
	result = libgzipf_member_free(
	          &member,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_member_descriptor_free(
	          &member_descriptor,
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
	if( member != NULL )
	{
		libgzipf_member_free(
		 &member,
		 NULL );
	}
	if( member_descriptor != NULL )
	{
		libgzipf_member_descriptor_free(
		 &member_descriptor,
		 NULL );
	}
	return( 0 );
}

/* Tests the libgzipf_member_get_operating_system function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_member_get_operating_system(
     void )
{
	libcerror_error_t *error                        = NULL;
	libgzipf_member_t *member                       = NULL;
	libgzipf_member_descriptor_t *member_descriptor = NULL;
	uint8_t operating_system                        = 0;
	int result                                      = 0;

	/* Initialize test
	 */
	result = libgzipf_member_descriptor_initialize(
	          &member_descriptor,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	member_descriptor->operating_system = 3;

	result = libgzipf_member_initialize(
	          &member,
	          NULL,
	          NULL,
	          member_descriptor,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libgzipf_member_get_operating_system(
	          member,
	          &operating_system,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_EQUAL_UINT8(
	 "operating_system",
	 operating_system,
	 3 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libgzipf_member_get_operating_system(
	          NULL,
	          &operating_system,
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

	result = libgzipf_member_get_operating_system(
	          member,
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
	result = libgzipf_member_free(
	          &member,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_member_descriptor_free(
	          &member_descriptor,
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
	if( member != NULL )
	{
		libgzipf_member_free(
		 &member,
		 NULL );
	}
	if( member_descriptor != NULL )
	{
		libgzipf_member_descriptor_free(
		 &member_descriptor,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBGZIPF_DLL_IMPORT ) */

/* Tests the libgzipf_member_free function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_member_free(
     void )
{
	libcerror_error_t *error  = NULL;
	libgzipf_member_t *member = NULL;
	int result                = 0;

	/* Test regular cases
	 */
	result = libgzipf_member_free(
	          &member,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "member",
	 member );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libgzipf_member_free(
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
	 "libgzipf_member_initialize",
	 gzipf_test_member_initialize );

#endif

	GZIPF_TEST_RUN(
	 "libgzipf_member_free",
	 gzipf_test_member_free );

#if defined( __GNUC__ ) && !defined( LIBGZIPF_DLL_IMPORT )

	GZIPF_TEST_RUN(
	 "libgzipf_member_get_modification_time",
	 gzipf_test_member_get_modification_time );

	GZIPF_TEST_RUN(
	 "libgzipf_member_get_utf8_name_size",
	 gzipf_test_member_get_utf8_name_size );

	GZIPF_TEST_RUN(
	 "libgzipf_member_get_utf8_name",
	 gzipf_test_member_get_utf8_name );

	GZIPF_TEST_RUN(
	 "libgzipf_member_get_utf16_name_size",
	 gzipf_test_member_get_utf16_name_size );

	GZIPF_TEST_RUN(
	 "libgzipf_member_get_utf16_name",
	 gzipf_test_member_get_utf16_name );

	GZIPF_TEST_RUN(
	 "libgzipf_member_get_utf8_comments_size",
	 gzipf_test_member_get_utf8_comments_size );

	GZIPF_TEST_RUN(
	 "libgzipf_member_get_utf8_comments",
	 gzipf_test_member_get_utf8_comments );

	GZIPF_TEST_RUN(
	 "libgzipf_member_get_utf16_comments_size",
	 gzipf_test_member_get_utf16_comments_size );

	GZIPF_TEST_RUN(
	 "libgzipf_member_get_utf16_comments",
	 gzipf_test_member_get_utf16_comments );

	GZIPF_TEST_RUN(
	 "libgzipf_member_get_operating_system",
	 gzipf_test_member_get_operating_system );

#endif /* defined( __GNUC__ ) && !defined( LIBGZIPF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
