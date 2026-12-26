/*
 * Tools getopt functions test program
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
#include <system_string.h>
#include <types.h>

#include <stdio.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "gzipf_test_libcerror.h"
#include "gzipf_test_macros.h"
#include "gzipf_test_unused.h"

#include "../gzipftools/gzipftools_getopt.h"

/* Tests the gzipftools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_tools_getopt_wrapped_fprint(
     void )
{
	const char *long_text = "This is a long description string that should wrap cleanly across multiple lines when printed.";
	FILE *stream          = NULL;

	stream = tmpfile();

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	/* Test regular cases
	 */
	gzipftools_getopt_wrapped_fprint(
	 stream,
	 40,
	 4,
	 "\t",
	 long_text,
	 narrow_string_length(
	  long_text ) );

	gzipftools_getopt_wrapped_fprint(
	 stream,
	 80,
	 0,
	 "",
	 "Short text\nwith newline",
	 23 );

	/* Test error cases
	 */
	gzipftools_getopt_wrapped_fprint(
	 NULL,
	 80,
	 0,
	 "",
	 long_text,
	 10 );

	gzipftools_getopt_wrapped_fprint(
	 stream,
	 80,
	 0,
	 "",
	 NULL,
	 10 );

	gzipftools_getopt_wrapped_fprint(
	 stream,
	 80,
	 0,
	 NULL,
	 long_text,
	 10 );

	fclose(
	 stream );

	stream = NULL;

	return( 1 );

on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	return( 0 );
}

/* Tests the gzipftools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_tools_getopt_usage_fprint(
     void )
{
	gzipftools_option_t options[] = {
		{ 'a', "argument_one_very_long_name", "first option with a very long name" },
		{ 'b', "argument_two_very_long_name", "second option with a very long name" },
		{ 'c', "argument_three_very_long_name", "third option that forces line wrapping in the usage line" },
		{ 'h', NULL, "shows this help" },
		{ 'v', NULL, "verbose output to stderr, while tool remains running in the foreground for testing" },
		{ 'V', NULL, "print version" },
		{ 'z', NULL, NULL },
		{ 0, "source", "the source file" },
		{ 0, "mount_point", "the directory to serve as mount point" }
	};

	FILE *stream          = NULL;
	int number_of_options = (int) ( sizeof( options ) / sizeof( gzipftools_option_t ) );

	stream = tmpfile();

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	/* Test regular cases
	 */
	gzipftools_getopt_usage_fprint(
	 stream,
	 "gzipfmount",
	 "Use gzipfmount to mount a GZIP file.",
	 options,
	 number_of_options );

	gzipftools_getopt_usage_fprint(
	 stream,
	 "gzipfmount",
	 NULL,
	 options,
	 number_of_options );

	/* Test error cases
	 */
	gzipftools_getopt_usage_fprint(
	 NULL,
	 "gzipfmount",
	 "description",
	 options,
	 number_of_options );

	gzipftools_getopt_usage_fprint(
	 stream,
	 NULL,
	 "description",
	 options,
	 number_of_options );

	gzipftools_getopt_usage_fprint(
	 stream,
	 "gzipfmount",
	 "description",
	 NULL,
	 number_of_options );

	fclose(
	 stream );

	stream = NULL;

	return( 1 );

on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	return( 0 );
}

/* Tests the gzipftools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_tools_getopt_get_options_string(
     void )
{
	gzipftools_option_t options[] = {
		{ 'h', NULL, "shows this help" },
		{ 'v', NULL, "verbose output" },
		{ 'X', "extended_options", "extended options" },
		{ 'z', NULL, NULL },
		{ 0, "source", "the source file" }
	};
	system_character_t options_string[ 16 ];

	int number_of_options = (int) ( sizeof( options ) / sizeof( gzipftools_option_t ) );
	int result            = 0;

	/* Test regular cases
	 */
	result = gzipftools_getopt_get_options_string(
	          options,
	          number_of_options,
	          options_string,
	          16 );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = system_string_compare(
	          options_string,
	          _SYSTEM_STRING( "hvX:" ),
	          5 );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = gzipftools_getopt_get_options_string(
	          NULL,
	          number_of_options,
	          options_string,
	          16 );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = gzipftools_getopt_get_options_string(
	          options,
	          number_of_options,
	          NULL,
	          16 );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = gzipftools_getopt_get_options_string(
	          options,
	          number_of_options,
	          options_string,
	          0 );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = gzipftools_getopt_get_options_string(
	          options,
	          number_of_options,
	          options_string,
	          3 );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = gzipftools_getopt_get_options_string(
	          options,
	          number_of_options,
	          options_string,
	          4 );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	return( 1 );

on_error:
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
	 "gzipftools_getopt_wrapped_fprint",
	 gzipf_test_tools_getopt_wrapped_fprint );

	GZIPF_TEST_RUN(
	 "gzipftools_getopt_usage_fprint",
	 gzipf_test_tools_getopt_usage_fprint );

	GZIPF_TEST_RUN(
	 "gzipftools_getopt_get_options_string",
	 gzipf_test_tools_getopt_get_options_string );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
