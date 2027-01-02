/*
 * Tools signal functions test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "gzipf_test_function_hooks.h"
#include "gzipf_test_libcerror.h"
#include "gzipf_test_macros.h"
#include "gzipf_test_unused.h"

#include "../gzipftools/gzipftools_signal.h"

void gzipf_test_tools_signal_handler_function(
      gzipftools_signal_t signal GZIPF_TEST_ATTRIBUTE_UNUSED )
{
	GZIPF_TEST_UNREFERENCED_PARAMETER( signal )
}

#if defined( WINAPI )

/* Tests the gzipftools_signal_handler function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_tools_signal_handler(
     void )
{
	BOOL result = 0;

	/* Test regular cases
	 */
	result = gzipftools_signal_handler(
	          CTRL_C_EVENT );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 (int) TRUE );

	result = gzipftools_signal_handler(
	          CTRL_LOGOFF_EVENT );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 (int) FALSE );

	return( 1 );

on_error:
	return( 0 );
}

#if defined( _MSC_VER )

	/* TODO add tests for gzipftools_signal_initialize_memory_debug
	 */

#endif /* defined( _MSC_VER ) */

#endif /* defined( WINAPI ) */

/* Tests the gzipftools_signal_attach function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_tools_signal_attach(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = gzipftools_signal_attach(
	          gzipf_test_tools_signal_handler_function,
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
	result = gzipftools_signal_attach(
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

#if !defined( WINAPI ) && defined( HAVE_GZIPF_TEST_FUNCTION_HOOKS )

	/* Test gzipftools_signal_attach with signal failing
	 */
	gzipf_test_signal_attempts_before_fail = 0;

	result = gzipftools_signal_attach(
	          gzipf_test_tools_signal_handler_function,
	          &error );

	if( gzipf_test_signal_attempts_before_fail != -1 )
	{
		gzipf_test_signal_attempts_before_fail = -1;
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
#endif /* !defined( WINAPI ) && defined( HAVE_GZIPF_TEST_FUNCTION_HOOKS ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the gzipftools_signal_detach function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_tools_signal_detach(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = gzipftools_signal_attach(
	          gzipf_test_tools_signal_handler_function,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = gzipftools_signal_detach(
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if !defined( WINAPI ) && defined( HAVE_GZIPF_TEST_FUNCTION_HOOKS )

	/* Test gzipftools_signal_detach with signal failing
	 */
	gzipf_test_signal_attempts_before_fail = 0;

	result = gzipftools_signal_detach(
	          &error );

	if( gzipf_test_signal_attempts_before_fail != -1 )
	{
		gzipf_test_signal_attempts_before_fail = -1;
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
	/* Restore the default signal handler
	 */
	result = gzipftools_signal_detach(
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif /* !defined( WINAPI ) && defined( HAVE_GZIPF_TEST_FUNCTION_HOOKS ) */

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

#if defined( WINAPI )

	GZIPF_TEST_RUN(
	 "gzipftools_signal_handler",
	 gzipf_test_tools_signal_handler );

#if defined( _MSC_VER )

	/* TODO add tests for gzipftools_signal_initialize_memory_debug
	 */

#endif /* defined( _MSC_VER ) */

#endif /* defined( WINAPI ) */

	GZIPF_TEST_RUN(
	 "gzipftools_signal_attach",
	 gzipf_test_tools_signal_attach );

	GZIPF_TEST_RUN(
	 "gzipftools_signal_detach",
	 gzipf_test_tools_signal_detach );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
