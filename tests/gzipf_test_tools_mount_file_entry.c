/*
 * Tools mount_file_entry type test program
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

#include "gzipf_test_functions.h"
#include "gzipf_test_libbfio.h"
#include "gzipf_test_libcerror.h"
#include "gzipf_test_libgzipf.h"
#include "gzipf_test_macros.h"
#include "gzipf_test_memory.h"
#include "gzipf_test_unused.h"

#include "../gzipftools/mount_file_entry.h"
#include "../gzipftools/mount_file_system.h"
#include "../libgzipf/libgzipf_file.h"

uint8_t gzipf_test_tools_mount_file_entry_gzip_data[ 38 ] = {
	0x1f, 0x8b, 0x08, 0x09, 0xd7, 0x16, 0x14, 0x50, 0x00, 0x03, 0x6f, 0x6e, 0x65, 0x2e, 0x74, 0x78,
	0x74, 0x00, 0x01, 0x07, 0x00, 0xf8, 0xff, 0x48, 0x65, 0x6c, 0x6c, 0x6f, 0x2c, 0x20, 0x05, 0x6f,
	0x57, 0xde, 0x07, 0x00, 0x00, 0x00 };

/* Tests the mount_file_entry_initialize and mount_file_entry_free functions
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_tools_mount_file_entry_initialize(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_entry_t *file_entry   = NULL;
	mount_file_system_t *file_system = NULL;
	int result                       = 0;

#if defined( HAVE_GZIPF_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 2;
	int number_of_memset_fail_tests  = 1;
	int test_number                  = 0;
#endif

	/* Initialize test
	 */
	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases (with name, empty name, and NULL name)
	 */
	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "gzipf1" ),
	          6,
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          NULL,
	          0,
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = mount_file_entry_initialize(
	          NULL,
	          file_system,
	          _SYSTEM_STRING( "gzipf1" ),
	          6,
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	file_entry = (mount_file_entry_t *) 0x12345678UL;

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "gzipf1" ),
	          6,
	          NULL,
	          &error );

	file_entry = NULL;

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_initialize(
	          &file_entry,
	          NULL,
	          _SYSTEM_STRING( "gzipf1" ),
	          6,
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "gzipf1" ),
	          (size_t) SSIZE_MAX,
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_free(
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_GZIPF_TEST_MEMORY )
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		gzipf_test_malloc_attempts_before_fail = test_number;

		result = mount_file_entry_initialize(
		          &file_entry,
		          file_system,
		          _SYSTEM_STRING( "gzipf1" ),
		          6,
		          NULL,
		          &error );

		if( gzipf_test_malloc_attempts_before_fail != -1 )
		{
			gzipf_test_malloc_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				mount_file_entry_free(
				 &file_entry,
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
			 "file_entry",
			 file_entry );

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

		result = mount_file_entry_initialize(
		          &file_entry,
		          file_system,
		          _SYSTEM_STRING( "gzipf1" ),
		          6,
		          NULL,
		          &error );

		if( gzipf_test_memset_attempts_before_fail != -1 )
		{
			gzipf_test_memset_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				mount_file_entry_free(
				 &file_entry,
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
			 "file_entry",
			 file_entry );

			GZIPF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#if defined( OPTIMIZATION_DISABLED )
	gzipf_test_memcpy_attempts_before_fail = 0;

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "gzipf1" ),
	          6,
	          NULL,
	          &error );

	if( gzipf_test_memcpy_attempts_before_fail != -1 )
	{
		gzipf_test_memcpy_attempts_before_fail = -1;

		if( file_entry != NULL )
		{
			mount_file_entry_free(
			 &file_entry,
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
		 "file_entry",
		 file_entry );

		GZIPF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( OPTIMIZATION_DISABLED ) */
#endif /* defined( HAVE_GZIPF_TEST_MEMORY ) */

	/* Clean up
	 */
	result = mount_file_system_free(
	          &file_system,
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
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Tests mount_file_entry getters, sub entries, and read functions
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_tools_mount_file_entry_operations(
     void )
{
	system_character_t name[ 32 ];
	uint8_t buffer[ 16 ];

	libbfio_handle_t *file_io_handle      = NULL;
	libcerror_error_t *error              = NULL;
	libgzipf_file_t *gzipf_file           = NULL;
	mount_file_entry_t *parent_file_entry = NULL;
	mount_file_entry_t *root_entry        = NULL;
	mount_file_entry_t *sub_file_entry    = NULL;
	mount_file_system_t *file_system      = NULL;
	mount_file_system_t *saved_fs         = NULL;
	system_character_t *saved_path_prefix = NULL;
	size64_t size                         = 0;
	size_t name_size                      = 0;
	ssize_t read_count                    = 0;
	uint64_t timestamp                    = 0;
	uint16_t file_mode                    = 0;
	int number_of_sub_file_entries        = 0;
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

	result = mount_file_system_set_path_prefix(
	          file_system,
	          _SYSTEM_STRING( "/gzipf" ),
	          7,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = gzipf_test_open_file_io_handle(
	          &file_io_handle,
	          gzipf_test_tools_mount_file_entry_gzip_data,
	          38,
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

	result = libgzipf_file_open_file_io_handle(
	          gzipf_file,
	          file_io_handle,
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_append_file(
	          file_system,
	          gzipf_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test root entry (gzipf_file == NULL)
	 */
	result = mount_file_entry_initialize(
	          &root_entry,
	          file_system,
	          NULL,
	          0,
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_parent_file_entry(
	          root_entry,
	          &parent_file_entry,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_file_entry_get_file_mode(
	          root_entry,
	          &file_mode,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_size(
	          root_entry,
	          &size,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 0 );

	result = mount_file_entry_get_size(
	          root_entry,
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Missing name error case
	 */
	result = mount_file_entry_get_name(
	          root_entry,
	          name,
	          32,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Sub file entries of root
	 */
	result = mount_file_entry_get_number_of_sub_file_entries(
	          root_entry,
	          &number_of_sub_file_entries,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "number_of_sub_file_entries",
	 number_of_sub_file_entries,
	 1 );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          0,
	          &sub_file_entry,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "sub_file_entry",
	 sub_file_entry );

	/* Test sub file entry (gzipf_file != NULL)
	 */
	result = mount_file_entry_get_parent_file_entry(
	          sub_file_entry,
	          &parent_file_entry,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "parent_file_entry",
	 parent_file_entry );

	result = mount_file_entry_free(
	          &parent_file_entry,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_creation_time(
	          sub_file_entry,
	          &timestamp,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_access_time(
	          sub_file_entry,
	          &timestamp,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_modification_time(
	          sub_file_entry,
	          &timestamp,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_inode_change_time(
	          sub_file_entry,
	          &timestamp,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_file_mode(
	          sub_file_entry,
	          &file_mode,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_name_size(
	          sub_file_entry,
	          &name_size,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_EQUAL_SIZE(
	 "name_size",
	 name_size,
	 (size_t) 7 );

	result = mount_file_entry_get_name(
	          sub_file_entry,
	          name,
	          32,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = system_string_compare(
	          name,
	          _SYSTEM_STRING( "gzipf1" ),
	          7 );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_file_entry_get_number_of_sub_file_entries(
	          sub_file_entry,
	          &number_of_sub_file_entries,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "number_of_sub_file_entries",
	 number_of_sub_file_entries,
	 0 );

	result = mount_file_entry_get_size(
	          sub_file_entry,
	          &size,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 7 );

	read_count = mount_file_entry_read_buffer_at_offset(
	              sub_file_entry,
	              buffer,
	              16,
	              0,
	              &error );

	GZIPF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 7 );

	result = memory_compare(
	          buffer,
	          "Hello, ",
	          7 );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases on getters and read
	 */
	result = mount_file_entry_get_parent_file_entry(
	          NULL,
	          &parent_file_entry,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_parent_file_entry(
	          sub_file_entry,
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	parent_file_entry = (mount_file_entry_t *) 0x12345678UL;

	result = mount_file_entry_get_parent_file_entry(
	          sub_file_entry,
	          &parent_file_entry,
	          &error );

	parent_file_entry = NULL;

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_creation_time(
	          NULL,
	          &timestamp,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_creation_time(
	          sub_file_entry,
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_access_time(
	          NULL,
	          &timestamp,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_access_time(
	          sub_file_entry,
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_modification_time(
	          NULL,
	          &timestamp,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_modification_time(
	          sub_file_entry,
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_inode_change_time(
	          NULL,
	          &timestamp,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_inode_change_time(
	          sub_file_entry,
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_file_mode(
	          NULL,
	          &file_mode,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_file_mode(
	          sub_file_entry,
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name_size(
	          NULL,
	          &name_size,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name_size(
	          sub_file_entry,
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name(
	          NULL,
	          name,
	          32,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name(
	          sub_file_entry,
	          NULL,
	          32,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name(
	          sub_file_entry,
	          name,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name(
	          sub_file_entry,
	          name,
	          2,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_number_of_sub_file_entries(
	          NULL,
	          &number_of_sub_file_entries,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_number_of_sub_file_entries(
	          root_entry,
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          NULL,
	          0,
	          &parent_file_entry,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          0,
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          0,
	          &sub_file_entry,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          99,
	          &parent_file_entry,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	read_count = mount_file_entry_read_buffer_at_offset(
	              NULL,
	              buffer,
	              16,
	              0,
	              &error );

	GZIPF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = mount_file_entry_read_buffer_at_offset(
	              root_entry,
	              buffer,
	              16,
	              0,
	              &error );

	GZIPF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_size(
	          NULL,
	          &size,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_size(
	          sub_file_entry,
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_GZIPF_TEST_MEMORY )
	/* Test parent_file_entry and sub_file_entry_by_index with malloc failing
	 */
	gzipf_test_malloc_attempts_before_fail = 0;

	result = mount_file_entry_get_parent_file_entry(
	          sub_file_entry,
	          &parent_file_entry,
	          &error );

	if( gzipf_test_malloc_attempts_before_fail != -1 )
	{
		gzipf_test_malloc_attempts_before_fail = -1;

		if( parent_file_entry != NULL )
		{
			mount_file_entry_free(
			 &parent_file_entry,
			 NULL );
		}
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

	result = mount_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          0,
	          &parent_file_entry,
	          &error );

	if( gzipf_test_malloc_attempts_before_fail != -1 )
	{
		gzipf_test_malloc_attempts_before_fail = -1;

		if( parent_file_entry != NULL )
		{
			mount_file_entry_free(
			 &parent_file_entry,
			 NULL );
		}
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

	result = mount_file_entry_get_name(
	          sub_file_entry,
	          name,
	          32,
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
#endif /* defined( HAVE_GZIPF_TEST_MEMORY ) */

	/* Test error cases when file_system or path_prefix is NULL
	 */
	saved_fs                = root_entry->file_system;
	root_entry->file_system = NULL;

	result = mount_file_entry_get_number_of_sub_file_entries(
	          root_entry,
	          &number_of_sub_file_entries,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          0,
	          &parent_file_entry,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	root_entry->file_system = saved_fs;
	saved_fs                = NULL;

	saved_path_prefix        = file_system->path_prefix;
	file_system->path_prefix = NULL;

	result = mount_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          0,
	          &parent_file_entry,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	file_system->path_prefix = saved_path_prefix;
	saved_path_prefix        = NULL;

	/* Clean up
	 */
	result = mount_file_entry_free(
	          &sub_file_entry,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_free(
	          &root_entry,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_free(
	          &file_system,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_close(
	          gzipf_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libgzipf_file_free(
	          &gzipf_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( parent_file_entry != NULL )
	{
		mount_file_entry_free(
		 &parent_file_entry,
		 NULL );
	}
	if( sub_file_entry != NULL )
	{
		mount_file_entry_free(
		 &sub_file_entry,
		 NULL );
	}
	if( root_entry != NULL )
	{
		mount_file_entry_free(
		 &root_entry,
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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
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
	 "mount_file_entry_initialize",
	 gzipf_test_tools_mount_file_entry_initialize );

	GZIPF_TEST_RUN(
	 "mount_file_entry_operations",
	 gzipf_test_tools_mount_file_entry_operations );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
