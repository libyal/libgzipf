/*
 * Tools mount_file_system type test program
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "gzipf_test_libcerror.h"
#include "gzipf_test_libgzipf.h"
#include "gzipf_test_macros.h"
#include "gzipf_test_memory.h"
#include "gzipf_test_unused.h"

#include "../gzipftools/mount_file_system.h"

/* Tests the mount_file_system_initialize function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_tools_mount_file_system_initialize(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_system_t *file_system = NULL;
	int result                       = 0;

#if defined( HAVE_GZIPF_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 3;
	int number_of_memset_fail_tests  = 1;
	int test_number                  = 0;
#endif

	/* Test regular cases
	 */
	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "file_system",
	 file_system );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_free(
	          &file_system,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "file_system",
	 file_system );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = mount_file_system_initialize(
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

	file_system = (mount_file_system_t *) 0x12345678UL;

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	file_system = NULL;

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
		gzipf_test_malloc_attempts_before_fail = test_number;

		result = mount_file_system_initialize(
		          &file_system,
		          &error );

		if( gzipf_test_malloc_attempts_before_fail != -1 )
		{
			gzipf_test_malloc_attempts_before_fail = -1;

			if( file_system != NULL )
			{
				mount_file_system_free(
				 &file_system,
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
			 "file_system",
			 file_system );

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
		gzipf_test_memset_attempts_before_fail = test_number;

		result = mount_file_system_initialize(
		          &file_system,
		          &error );

		if( gzipf_test_memset_attempts_before_fail != -1 )
		{
			gzipf_test_memset_attempts_before_fail = -1;

			if( file_system != NULL )
			{
				mount_file_system_free(
				 &file_system,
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
			 "file_system",
			 file_system );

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
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_file_system_free function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_tools_mount_file_system_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = mount_file_system_free(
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

/* Tests mount_file_system operations (path prefix, timestamps, files, paths, abort)
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_tools_mount_file_system_operations(
     void )
{
	system_character_t path[ 32 ];

	libcdata_array_t *saved_files_array   = NULL;
	libcerror_error_t *error              = NULL;
	libgzipf_file_t *gzipf_file           = NULL;
	libgzipf_file_t *retrieved_file       = NULL;
	mount_file_system_t *file_system      = NULL;
	mount_file_system_t *test_file_system = NULL;
	uint64_t mounted_timestamp            = 0;
	int number_of_files                   = 0;
	int result                            = 0;

	/* Initialize test
	 */
	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_initialize(
	          &gzipf_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_mounted_timestamp
	 */
	result = mount_file_system_get_mounted_timestamp(
	          file_system,
	          &mounted_timestamp,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_get_mounted_timestamp(
	          NULL,
	          &mounted_timestamp,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_mounted_timestamp(
	          file_system,
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_file_by_path and get_path_from_file_index before path_prefix is set
	 */
	result = mount_file_system_get_file_by_path(
	          file_system,
	          _SYSTEM_STRING( "/gzipf1" ),
	          7,
	          &retrieved_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_path_from_file_index(
	          file_system,
	          0,
	          path,
	          32,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test set_path_prefix error cases before setting valid prefix
	 */
	result = mount_file_system_set_path_prefix(
	          NULL,
	          _SYSTEM_STRING( "/gzipf" ),
	          7,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_set_path_prefix(
	          file_system,
	          NULL,
	          7,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_set_path_prefix(
	          file_system,
	          _SYSTEM_STRING( "/gzipf" ),
	          0,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_set_path_prefix(
	          file_system,
	          _SYSTEM_STRING( "/gzipf" ),
	          (size_t) ( SSIZE_MAX / sizeof( system_character_t ) ) + 1,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test set_path_prefix regular and already-set cases
	 */
	result = mount_file_system_set_path_prefix(
	          file_system,
	          _SYSTEM_STRING( "/gzipf" ),
	          7,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_set_path_prefix(
	          file_system,
	          _SYSTEM_STRING( "/gzipf" ),
	          7,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test append_file, get_number_of_files, get_file_by_index, signal_abort
	 */
	result = mount_file_system_append_file(
	          NULL,
	          gzipf_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_append_file(
	          file_system,
	          gzipf_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_get_number_of_files(
	          file_system,
	          &number_of_files,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "number_of_files",
	 number_of_files,
	 1 );

	result = mount_file_system_get_number_of_files(
	          NULL,
	          &number_of_files,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_file_by_index(
	          file_system,
	          0,
	          &retrieved_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "retrieved_file",
	 retrieved_file );

	result = mount_file_system_get_file_by_index(
	          NULL,
	          0,
	          &retrieved_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_file_by_index(
	          file_system,
	          99,
	          &retrieved_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_signal_abort(
	          file_system,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_signal_abort(
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_file_by_path regular, not-found, and error cases
	 */
	result = mount_file_system_get_file_by_path(
	          file_system,
	          _SYSTEM_STRING( "/" ),
	          1,
	          &retrieved_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "retrieved_file",
	 retrieved_file );

	result = mount_file_system_get_file_by_path(
	          file_system,
	          _SYSTEM_STRING( "/gzipf1" ),
	          7,
	          &retrieved_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "retrieved_file",
	 retrieved_file );

	result = mount_file_system_get_file_by_path(
	          file_system,
	          _SYSTEM_STRING( "/x" ),
	          2,
	          &retrieved_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_file_system_get_file_by_path(
	          file_system,
	          _SYSTEM_STRING( "/other1" ),
	          7,
	          &retrieved_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_file_system_get_file_by_path(
	          file_system,
	          _SYSTEM_STRING( "/gzipfa" ),
	          7,
	          &retrieved_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_file_system_get_file_by_path(
	          file_system,
	          _SYSTEM_STRING( "/gzipf99" ),
	          8,
	          &retrieved_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_file_by_path(
	          NULL,
	          _SYSTEM_STRING( "/gzipf1" ),
	          7,
	          &retrieved_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_file_by_path(
	          file_system,
	          NULL,
	          7,
	          &retrieved_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_file_by_path(
	          file_system,
	          _SYSTEM_STRING( "/gzipf1" ),
	          (size_t) SSIZE_MAX,
	          &retrieved_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_file_by_path(
	          file_system,
	          _SYSTEM_STRING( "/gzipf1" ),
	          7,
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_path_from_file_index regular and error cases
	 */
	result = mount_file_system_get_path_from_file_index(
	          file_system,
	          0,
	          path,
	          32,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = system_string_compare(
	          path,
	          _SYSTEM_STRING( "/gzipf1" ),
	          8 );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_file_system_get_path_from_file_index(
	          NULL,
	          0,
	          path,
	          32,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_path_from_file_index(
	          file_system,
	          0,
	          NULL,
	          32,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_path_from_file_index(
	          file_system,
	          0,
	          path,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_path_from_file_index(
	          file_system,
	          0,
	          path,
	          4,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_GZIPF_TEST_MEMORY )
	/* Test set_path_prefix and append_file with malloc/memcpy failing
	 */
	result = mount_file_system_initialize(
	          &test_file_system,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	gzipf_test_malloc_attempts_before_fail = 0;

	result = mount_file_system_set_path_prefix(
	          test_file_system,
	          _SYSTEM_STRING( "/gzipf" ),
	          7,
	          &error );

	if( gzipf_test_malloc_attempts_before_fail != -1 )
	{
		gzipf_test_malloc_attempts_before_fail = -1;
	}
	else
	{
		GZIPF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		GZIPF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	gzipf_test_malloc_attempts_before_fail = 0;

	result = mount_file_system_append_file(
	          test_file_system,
	          gzipf_file,
	          &error );

	if( gzipf_test_malloc_attempts_before_fail != -1 )
	{
		gzipf_test_malloc_attempts_before_fail = -1;
	}
	else
	{
		GZIPF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		GZIPF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#if defined( OPTIMIZATION_DISABLED )
	gzipf_test_memcpy_attempts_before_fail = 0;

	result = mount_file_system_set_path_prefix(
	          test_file_system,
	          _SYSTEM_STRING( "/gzipf" ),
	          7,
	          &error );

	if( gzipf_test_memcpy_attempts_before_fail != -1 )
	{
		gzipf_test_memcpy_attempts_before_fail = -1;
	}
	else
	{
		GZIPF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		GZIPF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( OPTIMIZATION_DISABLED ) */

	result = mount_file_system_free(
	          &test_file_system,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
#endif /* defined( HAVE_GZIPF_TEST_MEMORY ) */

	/* Test error cases when files_array is NULL
	 */
	saved_files_array        = file_system->files_array;
	file_system->files_array = NULL;

	result = mount_file_system_signal_abort(
	          file_system,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_number_of_files(
	          file_system,
	          &number_of_files,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_append_file(
	          file_system,
	          gzipf_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	file_system->files_array = saved_files_array;
	saved_files_array        = NULL;

	/* Clean up
	 */
	result = mount_file_system_free(
	          &file_system,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_free(
	          &gzipf_file,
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
	if( test_file_system != NULL )
	{
		mount_file_system_free(
		 &test_file_system,
		 NULL );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	if( gzipf_file != NULL )
	{
		libgzipf_file_free(
		 &gzipf_file,
		 NULL );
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

	GZIPF_TEST_RUN(
	 "mount_file_system_initialize",
	 gzipf_test_tools_mount_file_system_initialize );

	GZIPF_TEST_RUN(
	 "mount_file_system_free",
	 gzipf_test_tools_mount_file_system_free );

	GZIPF_TEST_RUN(
	 "mount_file_system_operations",
	 gzipf_test_tools_mount_file_system_operations );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
