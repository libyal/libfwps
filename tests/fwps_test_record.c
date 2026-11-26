/*
 * Library record type test program
 *
 * Copyright (C) 2013-2026, Joachim Metz <joachim.metz@gmail.com>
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
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fwps_test_libcerror.h"
#include "fwps_test_libfwps.h"
#include "fwps_test_macros.h"
#include "fwps_test_memory.h"
#include "fwps_test_unused.h"

#include "../libfwps/libfwps_debug.h"
#include "../libfwps/libfwps_definitions.h"
#include "../libfwps/libfwps_libuna.h"
#include "../libfwps/libfwps_record.h"

uint8_t fwps_test_record_data1[ 113 ] = {
	0x6d, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x1f, 0x00, 0x00, 0x00, 0x2e, 0x00, 0x00,
	0x00, 0x53, 0x00, 0x2d, 0x00, 0x31, 0x00, 0x2d, 0x00, 0x35, 0x00, 0x2d, 0x00, 0x32, 0x00, 0x31,
	0x00, 0x2d, 0x00, 0x34, 0x00, 0x30, 0x00, 0x36, 0x00, 0x30, 0x00, 0x32, 0x00, 0x38, 0x00, 0x39,
	0x00, 0x33, 0x00, 0x32, 0x00, 0x33, 0x00, 0x2d, 0x00, 0x31, 0x00, 0x39, 0x00, 0x39, 0x00, 0x37,
	0x00, 0x30, 0x00, 0x31, 0x00, 0x30, 0x00, 0x32, 0x00, 0x32, 0x00, 0x2d, 0x00, 0x33, 0x00, 0x39,
	0x00, 0x32, 0x00, 0x34, 0x00, 0x38, 0x00, 0x30, 0x00, 0x31, 0x00, 0x36, 0x00, 0x38, 0x00, 0x31,
	0x00, 0x2d, 0x00, 0x31, 0x00, 0x30, 0x00, 0x30, 0x00, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00 };

/* Record with value of type 0x101f
 */
uint8_t fwps_test_record_data2[ 281 ] = {
	0x19, 0x01, 0x00, 0x00, 0x15, 0x00, 0x00, 0x00, 0x00, 0x1f, 0x10, 0x00, 0x00, 0x03, 0x00, 0x00,
	0x00, 0x29, 0x00, 0x00, 0x00, 0x7b, 0x00, 0x46, 0x00, 0x32, 0x00, 0x39, 0x00, 0x46, 0x00, 0x38,
	0x00, 0x35, 0x00, 0x45, 0x00, 0x30, 0x00, 0x2d, 0x00, 0x34, 0x00, 0x46, 0x00, 0x46, 0x00, 0x39,
	0x00, 0x2d, 0x00, 0x31, 0x00, 0x30, 0x00, 0x36, 0x00, 0x38, 0x00, 0x2d, 0x00, 0x41, 0x00, 0x42,
	0x00, 0x39, 0x00, 0x31, 0x00, 0x2d, 0x00, 0x30, 0x00, 0x38, 0x00, 0x30, 0x00, 0x30, 0x00, 0x32,
	0x00, 0x42, 0x00, 0x32, 0x00, 0x37, 0x00, 0x42, 0x00, 0x33, 0x00, 0x44, 0x00, 0x39, 0x00, 0x7d,
	0x00, 0x2c, 0x00, 0x36, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2a, 0x00, 0x00, 0x00, 0x7b, 0x00, 0x42,
	0x00, 0x37, 0x00, 0x32, 0x00, 0x35, 0x00, 0x46, 0x00, 0x31, 0x00, 0x33, 0x00, 0x30, 0x00, 0x2d,
	0x00, 0x34, 0x00, 0x37, 0x00, 0x45, 0x00, 0x46, 0x00, 0x2d, 0x00, 0x31, 0x00, 0x30, 0x00, 0x31,
	0x00, 0x41, 0x00, 0x2d, 0x00, 0x41, 0x00, 0x35, 0x00, 0x46, 0x00, 0x31, 0x00, 0x2d, 0x00, 0x30,
	0x00, 0x32, 0x00, 0x36, 0x00, 0x30, 0x00, 0x38, 0x00, 0x43, 0x00, 0x39, 0x00, 0x45, 0x00, 0x45,
	0x00, 0x42, 0x00, 0x41, 0x00, 0x43, 0x00, 0x7d, 0x00, 0x2c, 0x00, 0x31, 0x00, 0x30, 0x00, 0x00,
	0x00, 0x29, 0x00, 0x00, 0x00, 0x7b, 0x00, 0x46, 0x00, 0x32, 0x00, 0x39, 0x00, 0x46, 0x00, 0x38,
	0x00, 0x35, 0x00, 0x45, 0x00, 0x30, 0x00, 0x2d, 0x00, 0x34, 0x00, 0x46, 0x00, 0x46, 0x00, 0x39,
	0x00, 0x2d, 0x00, 0x31, 0x00, 0x30, 0x00, 0x36, 0x00, 0x38, 0x00, 0x2d, 0x00, 0x41, 0x00, 0x42,
	0x00, 0x39, 0x00, 0x31, 0x00, 0x2d, 0x00, 0x30, 0x00, 0x38, 0x00, 0x30, 0x00, 0x30, 0x00, 0x32,
	0x00, 0x42, 0x00, 0x32, 0x00, 0x37, 0x00, 0x42, 0x00, 0x33, 0x00, 0x44, 0x00, 0x39, 0x00, 0x7d,
	0x00, 0x2c, 0x00, 0x32, 0x00, 0x00, 0x00, 0x00, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBFWPS_DLL_IMPORT )

/* Helper to create and populate a numeric record from raw header + payload
 * Returns 1 if successful or 0 if not
 */
static int fwps_test_record_create_numeric(
            libfwps_record_t **record,
            uint32_t entry_type,
            uint32_t value_type,
            const uint8_t *payload,
            size_t payload_size,
            int ascii_codepage )
{
	uint8_t buffer[ 256 ];

	libcerror_error_t *error = NULL;
	size_t total_size        = 13 + payload_size;
	int result               = 0;

	if( total_size > sizeof( buffer ) )
	{
		return( 0 );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 0 ] ),
	 (uint32_t) total_size );

	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 4 ] ),
	 entry_type );

	buffer[ 8 ] = 0;

	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 9 ] ),
	 value_type );

	if( ( payload != NULL )
	 && ( payload_size > 0 ) )
	{
		memory_copy(
		 &( buffer[ 13 ] ),
		 payload,
		 payload_size );
	}
	result = libfwps_record_initialize(
	          record,
	          LIBFWPS_RECORD_TYPE_NUMERIC,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "record",
	 *record );

	FWPS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfwps_record_copy_from_byte_stream(
	          *record,
	          buffer,
	          total_size,
	          ascii_codepage,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FWPS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( *record != NULL )
	{
		libfwps_internal_record_free(
		 (libfwps_internal_record_t **) record,
		 NULL );
	}
	return( 0 );
}

/* Helper to create and populate a named record
 * Returns 1 if successful or 0 if not
 */
static int fwps_test_record_create_named(
            libfwps_record_t **record,
            const uint8_t *entry_name,
            size_t entry_name_size,
            uint32_t value_type,
            const uint8_t *payload,
            size_t payload_size,
            int ascii_codepage )
{
	uint8_t buffer[ 256 ];

	libcerror_error_t *error = NULL;
	size_t offset            = 9;
	size_t total_size        = 9 + entry_name_size + 4 + payload_size;
	int result               = 0;

	if( total_size > sizeof( buffer ) )
	{
		return( 0 );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 0 ] ),
	 (uint32_t) total_size );

	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 4 ] ),
	 (uint32_t) entry_name_size );

	buffer[ 8 ] = 0;

	if( ( entry_name != NULL )
	 && ( entry_name_size > 0 ) )
	{
		memory_copy(
		 &( buffer[ offset ] ),
		 entry_name,
		 entry_name_size );

		offset += entry_name_size;
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ offset ] ),
	 value_type );

	offset += 4;

	if( ( payload != NULL )
	 && ( payload_size > 0 ) )
	{
		memory_copy(
		 &( buffer[ offset ] ),
		 payload,
		 payload_size );
	}
	result = libfwps_record_initialize(
	          record,
	          LIBFWPS_RECORD_TYPE_NAMED,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfwps_record_copy_from_byte_stream(
	          *record,
	          buffer,
	          total_size,
	          ascii_codepage,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FWPS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( *record != NULL )
	{
		libfwps_internal_record_free(
		 (libfwps_internal_record_t **) record,
		 NULL );
	}
	return( 0 );
}

/* Helper to create and populate a numeric variable-size record (with 4-byte length prefix)
 * Returns 1 if successful or 0 if not
 */
static int fwps_test_record_create_variable(
            libfwps_record_t **record,
            uint32_t value_type,
            uint32_t declared_length,
            const uint8_t *data,
            size_t data_size,
            int ascii_codepage )
{
	uint8_t payload[ 220 ];

	if( ( 4 + data_size ) > sizeof( payload ) )
	{
		return( 0 );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( payload[ 0 ] ),
	 declared_length );

	if( ( data != NULL )
	 && ( data_size > 0 ) )
	{
		memory_copy(
		 &( payload[ 4 ] ),
		 data,
		 data_size );
	}
	return( fwps_test_record_create_numeric(
	         record,
	         1,
	         value_type,
	         payload,
	         4 + data_size,
	         ascii_codepage ) );
}

/* Tests the libfwps_record_initialize function
 * Returns 1 if successful or 0 if not
 */
int fwps_test_record_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libfwps_record_t *record        = NULL;
	int result                      = 0;

#if defined( HAVE_FWPS_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libfwps_record_initialize(
	          &record,
	          LIBFWPS_RECORD_TYPE_NUMERIC,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "record",
	 record );

	FWPS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfwps_internal_record_free(
	          (libfwps_internal_record_t **) &record,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FWPS_TEST_ASSERT_IS_NULL(
	 "record",
	 record );

	FWPS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfwps_record_initialize(
	          &record,
	          LIBFWPS_RECORD_TYPE_NAMED,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "record",
	 record );

	FWPS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfwps_internal_record_free(
	          (libfwps_internal_record_t **) &record,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libfwps_record_initialize(
	          NULL,
	          LIBFWPS_RECORD_TYPE_NUMERIC,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	record = (libfwps_record_t *) 0x12345678UL;

	result = libfwps_record_initialize(
	          &record,
	          LIBFWPS_RECORD_TYPE_NUMERIC,
	          &error );

	record = NULL;

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfwps_record_initialize(
	          &record,
	          0xff,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FWPS_TEST_ASSERT_IS_NULL(
	 "record",
	 record );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FWPS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfwps_record_initialize with malloc failing
		 */
		fwps_test_malloc_attempts_before_fail = test_number;

		result = libfwps_record_initialize(
		          &record,
		          LIBFWPS_RECORD_TYPE_NUMERIC,
		          &error );

		if( fwps_test_malloc_attempts_before_fail != -1 )
		{
			fwps_test_malloc_attempts_before_fail = -1;

			if( record != NULL )
			{
				libfwps_internal_record_free(
				 (libfwps_internal_record_t **) &record,
				 NULL );
			}
		}
		else
		{
			FWPS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FWPS_TEST_ASSERT_IS_NULL(
			 "record",
			 record );

			FWPS_TEST_ASSERT_IS_NOT_NULL(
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
		/* Test libfwps_record_initialize with memset failing
		 */
		fwps_test_memset_attempts_before_fail = test_number;

		result = libfwps_record_initialize(
		          &record,
		          LIBFWPS_RECORD_TYPE_NUMERIC,
		          &error );

		if( fwps_test_memset_attempts_before_fail != -1 )
		{
			fwps_test_memset_attempts_before_fail = -1;

			if( record != NULL )
			{
				libfwps_internal_record_free(
				 (libfwps_internal_record_t **) &record,
				 NULL );
			}
		}
		else
		{
			FWPS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FWPS_TEST_ASSERT_IS_NULL(
			 "record",
			 record );

			FWPS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FWPS_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( record != NULL )
	{
		libfwps_internal_record_free(
		 (libfwps_internal_record_t **) &record,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFWPS_DLL_IMPORT ) */

/* Tests the libfwps_record_free function
 * Returns 1 if successful or 0 if not
 */
int fwps_test_record_free(
     void )
{
	libcerror_error_t *error = NULL;
	libfwps_record_t *record = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfwps_record_free(
	          &record,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FWPS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	record = (libfwps_record_t *) 0x12345678UL;

	result = libfwps_record_free(
	          &record,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FWPS_TEST_ASSERT_IS_NULL(
	 "record",
	 record );

	FWPS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfwps_record_free(
	          NULL,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( __GNUC__ ) && !defined( LIBFWPS_DLL_IMPORT )

	result = libfwps_internal_record_free(
	          (libfwps_internal_record_t **) &record,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FWPS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfwps_internal_record_free(
	          NULL,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#endif /* defined( __GNUC__ ) && !defined( LIBFWPS_DLL_IMPORT ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBFWPS_DLL_IMPORT )

/* Tests the libfwps_record_copy_from_byte_stream function
 * Returns 1 if successful or 0 if not
 */
int fwps_test_record_copy_from_byte_stream(
     void )
{
	uint8_t fixed16_payload[ 16 ] = {
		0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
		0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10 };
	uint8_t entry_name_ab[ 6 ] = { 'A', 0x00, 'B', 0x00, 0x00, 0x00 };
	uint8_t stream_payload[ 19 ] = {
		/* value_name_size = 6 */
		0x06, 0x00, 0x00, 0x00,
		/* value_name = "S1\0" (UTF-16LE) */
		'S', 0x00, '1', 0x00, 0x00, 0x00,
		/* unknown1 (2 bytes) */
		0x00, 0x00,
		/* value_data_size = 3 */
		0x03, 0x00, 0x00, 0x00,
		/* value_data */
		0xde, 0xad, 0xbe };
	uint8_t stream_empty_name_payload[ 10 ] = {
		0x00, 0x00, 0x00, 0x00,
		0x00, 0x00,
		0x00, 0x00, 0x00, 0x00 };
	uint8_t fixed_vector_payload[ 12 ] = {
		/* number_of_values = 2 */
		0x02, 0x00, 0x00, 0x00,
		0x01, 0x00, 0x00, 0x00,
		0x02, 0x00, 0x00, 0x00 };
	uint8_t ascii_vector_payload[ 18 ] = {
		/* number_of_values = 2 */
		0x02, 0x00, 0x00, 0x00,
		/* elem 0: len 2 "A\0", followed by 2-byte alignment padding 0x00 0x00 */
		0x02, 0x00, 0x00, 0x00, 'A', 0x00, 0x00, 0x00,
		/* elem 1: len 2 "B\0" */
		0x02, 0x00, 0x00, 0x00, 'B', 0x00 };
	uint8_t bad_buf[ 64 ];

	libcerror_error_t *error = NULL;
	libfwps_record_t *record = NULL;
	int result               = 0;

	/* Test regular cases: data1 & data2
	 */
	result = libfwps_record_initialize(
	          &record,
	          LIBFWPS_RECORD_TYPE_NUMERIC,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfwps_record_copy_from_byte_stream(
	          record,
	          fwps_test_record_data1,
	          113,
	          LIBFWPS_CODEPAGE_WINDOWS_1252,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FWPS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case: value_data already set
	 */
	result = libfwps_record_copy_from_byte_stream(
	          record,
	          fwps_test_record_data1,
	          113,
	          LIBFWPS_CODEPAGE_WINDOWS_1252,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfwps_internal_record_free(
	          (libfwps_internal_record_t **) &record,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test data2 (0x101f vector) with verbose output enabled
	 */
	libfwps_notify_set_stream(
	 NULL,
	 NULL );
	libfwps_notify_set_verbose(
	 1 );

	result = libfwps_record_initialize(
	          &record,
	          LIBFWPS_RECORD_TYPE_NUMERIC,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfwps_record_copy_from_byte_stream(
	          record,
	          fwps_test_record_data2,
	          281,
	          LIBFWPS_CODEPAGE_WINDOWS_1252,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FWPS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfwps_internal_record_free(
	          (libfwps_internal_record_t **) &record,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test data1 with verbose output enabled (also exercises trailing data printing)
	 */
	result = libfwps_record_initialize(
	          &record,
	          LIBFWPS_RECORD_TYPE_NUMERIC,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfwps_record_copy_from_byte_stream(
	          record,
	          fwps_test_record_data1,
	          113,
	          LIBFWPS_CODEPAGE_WINDOWS_1252,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfwps_internal_record_free(
	          (libfwps_internal_record_t **) &record,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test all fixed-size, variable-size, named, stream, and vector types with verbose enabled
	 */
	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create NULL",
	 fwps_test_record_create_numeric( &record, 1, LIBFWPS_VALUE_TYPE_NULL, NULL, 0, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );
	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create BOOLEAN",
	 fwps_test_record_create_numeric( &record, 1, LIBFWPS_VALUE_TYPE_BOOLEAN, fixed16_payload, 1, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );
	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create INT8S",
	 fwps_test_record_create_numeric( &record, 1, LIBFWPS_VALUE_TYPE_INTEGER_8BIT_SIGNED, fixed16_payload, 1, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );
	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create INT8U",
	 fwps_test_record_create_numeric( &record, 1, LIBFWPS_VALUE_TYPE_INTEGER_8BIT_UNSIGNED, fixed16_payload, 1, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );
	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create INT16S",
	 fwps_test_record_create_numeric( &record, 1, LIBFWPS_VALUE_TYPE_INTEGER_16BIT_SIGNED, fixed16_payload, 2, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );
	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create INT16U",
	 fwps_test_record_create_numeric( &record, 1, LIBFWPS_VALUE_TYPE_INTEGER_16BIT_UNSIGNED, fixed16_payload, 2, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );
	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create ERROR",
	 fwps_test_record_create_numeric( &record, 1, LIBFWPS_VALUE_TYPE_ERROR, fixed16_payload, 4, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );
	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create FLOAT32",
	 fwps_test_record_create_numeric( &record, 1, LIBFWPS_VALUE_TYPE_FLOAT_32BIT, fixed16_payload, 4, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );
	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create INT32S",
	 fwps_test_record_create_numeric( &record, 1, LIBFWPS_VALUE_TYPE_INTEGER_32BIT_SIGNED, fixed16_payload, 4, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );
	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create INT32U",
	 fwps_test_record_create_numeric( &record, 1, LIBFWPS_VALUE_TYPE_INTEGER_32BIT_UNSIGNED, fixed16_payload, 4, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );
	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create INTS",
	 fwps_test_record_create_numeric( &record, 1, LIBFWPS_VALUE_TYPE_INTEGER_SIGNED, fixed16_payload, 4, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );
	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create INTU",
	 fwps_test_record_create_numeric( &record, 1, LIBFWPS_VALUE_TYPE_INTEGER_UNSIGNED, fixed16_payload, 4, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );
	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create APPTIME",
	 fwps_test_record_create_numeric( &record, 1, LIBFWPS_VALUE_TYPE_APPLICATION_TIME, fixed16_payload, 8, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );
	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create CURRENCY",
	 fwps_test_record_create_numeric( &record, 1, LIBFWPS_VALUE_TYPE_CURRENCY, fixed16_payload, 8, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );
	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create DOUBLE64",
	 fwps_test_record_create_numeric( &record, 1, LIBFWPS_VALUE_TYPE_DOUBLE_64BIT, fixed16_payload, 8, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );
	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create FILETIME",
	 fwps_test_record_create_numeric( &record, 1, LIBFWPS_VALUE_TYPE_FILETIME, fixed16_payload, 8, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );
	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create INT64S",
	 fwps_test_record_create_numeric( &record, 1, LIBFWPS_VALUE_TYPE_INTEGER_64BIT_SIGNED, fixed16_payload, 8, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );
	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create INT64U",
	 fwps_test_record_create_numeric( &record, 1, LIBFWPS_VALUE_TYPE_INTEGER_64BIT_UNSIGNED, fixed16_payload, 8, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );
	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create FIXED128",
	 fwps_test_record_create_numeric( &record, 1, LIBFWPS_VALUE_TYPE_FIXED_POINT_128BIT, fixed16_payload, 16, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );
	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create GUID",
	 fwps_test_record_create_numeric( &record, 1, LIBFWPS_VALUE_TYPE_GUID, fixed16_payload, 16, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );
	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create BINARY_DATA",
	 fwps_test_record_create_variable( &record, LIBFWPS_VALUE_TYPE_BINARY_DATA, 4, fixed16_payload, 4, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );
	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create BINARY_STRING",
	 fwps_test_record_create_variable( &record, LIBFWPS_VALUE_TYPE_BINARY_STRING, 6, entry_name_ab, 6, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );
	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create STREAM",
	 fwps_test_record_create_numeric( &record, 1, LIBFWPS_VALUE_TYPE_STREAM, stream_payload, 19, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );

	/* Test error case: value_name already set
	 */
	result = libfwps_record_copy_from_byte_stream(
	          record,
	          fwps_test_record_data1,
	          113,
	          LIBFWPS_CODEPAGE_WINDOWS_1252,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create STREAM empty name",
	 fwps_test_record_create_numeric( &record, 1, LIBFWPS_VALUE_TYPE_STREAM, stream_empty_name_payload, 10, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );
	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	/* Named record with non-empty name
	 */
	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create NAMED",
	 fwps_test_record_create_named( &record, entry_name_ab, 6, LIBFWPS_VALUE_TYPE_BOOLEAN, fixed16_payload, 1, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );

	/* Test error case: entry_name already set
	 */
	result = libfwps_record_copy_from_byte_stream(
	          record,
	          fwps_test_record_data1,
	          113,
	          LIBFWPS_CODEPAGE_WINDOWS_1252,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	/* Named record with empty name
	 */
	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create NAMED empty",
	 fwps_test_record_create_named( &record, NULL, 0, LIBFWPS_VALUE_TYPE_NULL, NULL, 0, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );
	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	/* Fixed-size vector (0x1003)
	 */
	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create fixed vector",
	 fwps_test_record_create_numeric( &record, 1, 0x00001003UL, fixed_vector_payload, 12, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );
	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	/* Variable-size ASCII vector (0x101e)
	 */
	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create ascii vector",
	 fwps_test_record_create_numeric( &record, 1, 0x0000101eUL, ascii_vector_payload, 18, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );
	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	libfwps_notify_set_verbose(
	 0 );

	/* Test error cases
	 */
	result = libfwps_record_initialize(
	          &record,
	          LIBFWPS_RECORD_TYPE_NUMERIC,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfwps_record_copy_from_byte_stream(
	          NULL,
	          fwps_test_record_data1,
	          113,
	          LIBFWPS_CODEPAGE_WINDOWS_1252,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfwps_record_copy_from_byte_stream(
	          record,
	          NULL,
	          113,
	          LIBFWPS_CODEPAGE_WINDOWS_1252,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfwps_record_copy_from_byte_stream(
	          record,
	          fwps_test_record_data1,
	          (size_t) SSIZE_MAX + 1,
	          LIBFWPS_CODEPAGE_WINDOWS_1252,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfwps_record_copy_from_byte_stream(
	          record,
	          fwps_test_record_data1,
	          0,
	          LIBFWPS_CODEPAGE_WINDOWS_1252,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfwps_record_copy_from_byte_stream(
	          record,
	          fwps_test_record_data1,
	          12,
	          LIBFWPS_CODEPAGE_WINDOWS_1252,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Record size < 13
	 */
	memory_set( bad_buf, 0, sizeof( bad_buf ) );
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 0 ] ), 12 );

	result = libfwps_record_copy_from_byte_stream(
	          record,
	          bad_buf,
	          16,
	          LIBFWPS_CODEPAGE_WINDOWS_1252,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Record size > byte_stream_size
	 */
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 0 ] ), 32 );

	result = libfwps_record_copy_from_byte_stream(
	          record,
	          bad_buf,
	          16,
	          LIBFWPS_CODEPAGE_WINDOWS_1252,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Unsupported value type
	 */
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 0 ] ), 13 );
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 9 ] ), 0x00ff );

	result = libfwps_record_copy_from_byte_stream(
	          record,
	          bad_buf,
	          13,
	          LIBFWPS_CODEPAGE_WINDOWS_1252,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* STREAM truncated before name_size
	 */
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 0 ] ), 13 );
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 9 ] ), LIBFWPS_VALUE_TYPE_STREAM );

	result = libfwps_record_copy_from_byte_stream(
	          record,
	          bad_buf,
	          13,
	          LIBFWPS_CODEPAGE_WINDOWS_1252,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* STREAM with name_size out of bounds
	 */
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 0 ] ), 17 );
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 9 ] ), LIBFWPS_VALUE_TYPE_STREAM );
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 13 ] ), 10 );

	result = libfwps_record_copy_from_byte_stream(
	          record,
	          bad_buf,
	          17,
	          LIBFWPS_CODEPAGE_WINDOWS_1252,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* STREAM truncated before 2-byte unknown1
	 */
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 0 ] ), 18 );
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 9 ] ), LIBFWPS_VALUE_TYPE_STREAM );
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 13 ] ), 0 );

	result = libfwps_record_copy_from_byte_stream(
	          record,
	          bad_buf,
	          18,
	          LIBFWPS_CODEPAGE_WINDOWS_1252,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Vector truncated before number_of_values
	 */
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 0 ] ), 15 );
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 9 ] ), 0x00001003UL );

	result = libfwps_record_copy_from_byte_stream(
	          record,
	          bad_buf,
	          15,
	          LIBFWPS_CODEPAGE_WINDOWS_1252,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Fixed-size vector with out-of-bounds data size (tested with verbose output enabled)
	 */
	libfwps_notify_set_verbose( 1 );

	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 0 ] ), 17 );
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 9 ] ), 0x00001048UL );
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 13 ] ), 2 );

	result = libfwps_record_copy_from_byte_stream(
	          record,
	          bad_buf,
	          17,
	          LIBFWPS_CODEPAGE_WINDOWS_1252,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Variable-size vector with number_of_values == 0xffffffff
	 */
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 0 ] ), 21 );
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 9 ] ), 0x0000101fUL );
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 13 ] ), 0xffffffffUL );

	result = libfwps_record_copy_from_byte_stream(
	          record,
	          bad_buf,
	          21,
	          LIBFWPS_CODEPAGE_WINDOWS_1252,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Variable-size unicode vector with element size > UINT32_MAX / 2
	 */
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 0 ] ), 21 );
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 9 ] ), 0x0000101fUL );
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 13 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 17 ] ), 0x80000001UL );

	result = libfwps_record_copy_from_byte_stream(
	          record,
	          bad_buf,
	          21,
	          LIBFWPS_CODEPAGE_WINDOWS_1252,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Variable-size vector with element data size exceeding remaining byte stream
	 */
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 0 ] ), 21 );
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 9 ] ), 0x0000101eUL );
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 13 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 17 ] ), 100 );

	result = libfwps_record_copy_from_byte_stream(
	          record,
	          bad_buf,
	          21,
	          LIBFWPS_CODEPAGE_WINDOWS_1252,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Variable-size vector truncated before second element size
	 */
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 0 ] ), 25 );
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 9 ] ), 0x0000101eUL );
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 13 ] ), 2 );
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 17 ] ), 2 );
	bad_buf[ 21 ] = 'A';
	bad_buf[ 22 ] = 0;
	bad_buf[ 23 ] = 0xff;
	bad_buf[ 24 ] = 0xff;

	result = libfwps_record_copy_from_byte_stream(
	          record,
	          bad_buf,
	          25,
	          LIBFWPS_CODEPAGE_WINDOWS_1252,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	libfwps_notify_set_verbose( 0 );

	/* Non-vector variable-size truncated before value_data_size
	 */
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 0 ] ), 15 );
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 9 ] ), LIBFWPS_VALUE_TYPE_STRING_ASCII );

	result = libfwps_record_copy_from_byte_stream(
	          record,
	          bad_buf,
	          15,
	          LIBFWPS_CODEPAGE_WINDOWS_1252,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Non-vector variable-size value_data_size out of bounds
	 */
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 0 ] ), 17 );
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 9 ] ), LIBFWPS_VALUE_TYPE_STRING_ASCII );
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 13 ] ), 10 );

	result = libfwps_record_copy_from_byte_stream(
	          record,
	          bad_buf,
	          17,
	          LIBFWPS_CODEPAGE_WINDOWS_1252,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Fixed-size record truncated value_data
	 */
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 0 ] ), 15 );
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 9 ] ), LIBFWPS_VALUE_TYPE_FILETIME );

	result = libfwps_record_copy_from_byte_stream(
	          record,
	          bad_buf,
	          15,
	          LIBFWPS_CODEPAGE_WINDOWS_1252,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfwps_internal_record_free(
	          (libfwps_internal_record_t **) &record,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Named record error cases
	 */
	result = libfwps_record_initialize(
	          &record,
	          LIBFWPS_RECORD_TYPE_NAMED,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Named record with name_size > byte_stream_size
	 */
	memory_set( bad_buf, 0, sizeof( bad_buf ) );
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 0 ] ), 16 );
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 4 ] ), 100 );

	result = libfwps_record_copy_from_byte_stream(
	          record,
	          bad_buf,
	          16,
	          LIBFWPS_CODEPAGE_WINDOWS_1252,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Named record truncated before value_type
	 */
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 0 ] ), 15 );
	byte_stream_copy_from_uint32_little_endian( &( bad_buf[ 4 ] ), 4 );

	result = libfwps_record_copy_from_byte_stream(
	          record,
	          bad_buf,
	          15,
	          LIBFWPS_CODEPAGE_WINDOWS_1252,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfwps_internal_record_free(
	          (libfwps_internal_record_t **) &record,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	libfwps_notify_set_verbose( 0 );

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( record != NULL )
	{
		libfwps_internal_record_free(
		 (libfwps_internal_record_t **) &record,
		 NULL );
	}
	return( 0 );
}

/* Tests entry name and entry type getter functions
 * Returns 1 if successful or 0 if not
 */
int fwps_test_record_entry_name_and_type(
     libfwps_record_t *numeric_record )
{
	uint8_t entry_name_ab[ 6 ] = { 'A', 0x00, 'B', 0x00, 0x00, 0x00 };
	uint8_t utf8_string[ 16 ];
	uint16_t utf16_string[ 16 ];

	libcerror_error_t *error       = NULL;
	libfwps_record_t *named_record = NULL;
	libfwps_record_t *empty_named  = NULL;
	uint32_t entry_type            = 0;
	size_t utf8_string_size        = 0;
	size_t utf16_string_size       = 0;
	int result                     = 0;

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create named",
	 fwps_test_record_create_named( &named_record, entry_name_ab, 6, LIBFWPS_VALUE_TYPE_NULL, NULL, 0, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create empty named",
	 fwps_test_record_create_named( &empty_named, NULL, 0, LIBFWPS_VALUE_TYPE_NULL, NULL, 0, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );

	/* Test libfwps_record_get_utf8_entry_name_size
	 */
	result = libfwps_record_get_utf8_entry_name_size( named_record, &utf8_string_size, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FWPS_TEST_ASSERT_EQUAL_SIZE( "utf8_string_size", utf8_string_size, (size_t) 3 );
	FWPS_TEST_ASSERT_IS_NULL( "error", error );

	result = libfwps_record_get_utf8_entry_name_size( numeric_record, &utf8_string_size, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libfwps_record_get_utf8_entry_name_size( empty_named, &utf8_string_size, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libfwps_record_get_utf8_entry_name_size( NULL, &utf8_string_size, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfwps_record_get_utf8_entry_name_size( named_record, NULL, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test libfwps_record_get_utf8_entry_name
	 */
	result = libfwps_record_get_utf8_entry_name( named_record, utf8_string, 16, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FWPS_TEST_ASSERT_EQUAL_INT( "compare", narrow_string_compare( (char *) utf8_string, "AB", 3 ), 0 );

	result = libfwps_record_get_utf8_entry_name( numeric_record, utf8_string, 16, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libfwps_record_get_utf8_entry_name( empty_named, utf8_string, 16, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libfwps_record_get_utf8_entry_name( NULL, utf8_string, 16, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfwps_record_get_utf8_entry_name( named_record, NULL, 16, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfwps_record_get_utf8_entry_name( named_record, utf8_string, 1, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test libfwps_record_get_utf16_entry_name_size
	 */
	result = libfwps_record_get_utf16_entry_name_size( named_record, &utf16_string_size, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FWPS_TEST_ASSERT_EQUAL_SIZE( "utf16_string_size", utf16_string_size, (size_t) 3 );

	result = libfwps_record_get_utf16_entry_name_size( numeric_record, &utf16_string_size, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libfwps_record_get_utf16_entry_name_size( empty_named, &utf16_string_size, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libfwps_record_get_utf16_entry_name_size( NULL, &utf16_string_size, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfwps_record_get_utf16_entry_name_size( named_record, NULL, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test libfwps_record_get_utf16_entry_name
	 */
	result = libfwps_record_get_utf16_entry_name( named_record, utf16_string, 16, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FWPS_TEST_ASSERT_EQUAL_UINT16( "utf16_string[0]", utf16_string[ 0 ], (uint16_t) 'A' );
	FWPS_TEST_ASSERT_EQUAL_UINT16( "utf16_string[1]", utf16_string[ 1 ], (uint16_t) 'B' );
	FWPS_TEST_ASSERT_EQUAL_UINT16( "utf16_string[2]", utf16_string[ 2 ], (uint16_t) 0 );

	result = libfwps_record_get_utf16_entry_name( numeric_record, utf16_string, 16, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libfwps_record_get_utf16_entry_name( empty_named, utf16_string, 16, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libfwps_record_get_utf16_entry_name( NULL, utf16_string, 16, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfwps_record_get_utf16_entry_name( named_record, NULL, 16, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfwps_record_get_utf16_entry_name( named_record, utf16_string, 1, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test libfwps_record_get_entry_type
	 */
	result = libfwps_record_get_entry_type( numeric_record, &entry_type, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FWPS_TEST_ASSERT_EQUAL_UINT32( "entry_type", entry_type, 4 );

	result = libfwps_record_get_entry_type( named_record, &entry_type, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libfwps_record_get_entry_type( NULL, &entry_type, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfwps_record_get_entry_type( numeric_record, NULL, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	libfwps_internal_record_free( (libfwps_internal_record_t **) &named_record, NULL );
	libfwps_internal_record_free( (libfwps_internal_record_t **) &empty_named, NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free( &error );
	}
	if( named_record != NULL )
	{
		libfwps_internal_record_free( (libfwps_internal_record_t **) &named_record, NULL );
	}
	if( empty_named != NULL )
	{
		libfwps_internal_record_free( (libfwps_internal_record_t **) &empty_named, NULL );
	}
	return( 0 );
}

/* Tests value name getter functions
 * Returns 1 if successful or 0 if not
 */
int fwps_test_record_value_name(
     libfwps_record_t *non_stream_record )
{
	uint8_t stream_payload[ 19 ] = {
		0x06, 0x00, 0x00, 0x00,
		'S', 0x00, '1', 0x00, 0x00, 0x00,
		0x00, 0x00,
		0x03, 0x00, 0x00, 0x00,
		0x01, 0x02, 0x03 };
	uint8_t utf8_string[ 16 ];
	uint16_t utf16_string[ 16 ];

	libcerror_error_t *error        = NULL;
	libfwps_record_t *stream_record = NULL;
	size_t utf8_string_size         = 0;
	size_t utf16_string_size        = 0;
	int result                      = 0;

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create stream",
	 fwps_test_record_create_numeric( &stream_record, 1, LIBFWPS_VALUE_TYPE_STREAM, stream_payload, 19, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );

	/* UTF-8 value name size
	 */
	result = libfwps_record_get_utf8_value_name_size( stream_record, &utf8_string_size, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FWPS_TEST_ASSERT_EQUAL_SIZE( "utf8_string_size", utf8_string_size, (size_t) 3 );

	result = libfwps_record_get_utf8_value_name_size( non_stream_record, &utf8_string_size, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libfwps_record_get_utf8_value_name_size( NULL, &utf8_string_size, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfwps_record_get_utf8_value_name_size( stream_record, NULL, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* UTF-8 value name
	 */
	result = libfwps_record_get_utf8_value_name( stream_record, utf8_string, 16, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FWPS_TEST_ASSERT_EQUAL_INT( "compare", narrow_string_compare( (char *) utf8_string, "S1", 3 ), 0 );

	result = libfwps_record_get_utf8_value_name( non_stream_record, utf8_string, 16, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libfwps_record_get_utf8_value_name( NULL, utf8_string, 16, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfwps_record_get_utf8_value_name( stream_record, NULL, 16, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfwps_record_get_utf8_value_name( stream_record, utf8_string, 1, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* UTF-16 value name size
	 */
	result = libfwps_record_get_utf16_value_name_size( stream_record, &utf16_string_size, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FWPS_TEST_ASSERT_EQUAL_SIZE( "utf16_string_size", utf16_string_size, (size_t) 3 );

	result = libfwps_record_get_utf16_value_name_size( non_stream_record, &utf16_string_size, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libfwps_record_get_utf16_value_name_size( NULL, &utf16_string_size, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfwps_record_get_utf16_value_name_size( stream_record, NULL, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* UTF-16 value name
	 */
	result = libfwps_record_get_utf16_value_name( stream_record, utf16_string, 16, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FWPS_TEST_ASSERT_EQUAL_UINT16( "utf16_string[0]", utf16_string[ 0 ], (uint16_t) 'S' );
	FWPS_TEST_ASSERT_EQUAL_UINT16( "utf16_string[1]", utf16_string[ 1 ], (uint16_t) '1' );
	FWPS_TEST_ASSERT_EQUAL_UINT16( "utf16_string[2]", utf16_string[ 2 ], (uint16_t) 0 );

	result = libfwps_record_get_utf16_value_name( non_stream_record, utf16_string, 16, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libfwps_record_get_utf16_value_name( NULL, utf16_string, 16, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfwps_record_get_utf16_value_name( stream_record, NULL, 16, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfwps_record_get_utf16_value_name( stream_record, utf16_string, 1, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	libfwps_internal_record_free( (libfwps_internal_record_t **) &stream_record, NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free( &error );
	}
	if( stream_record != NULL )
	{
		libfwps_internal_record_free( (libfwps_internal_record_t **) &stream_record, NULL );
	}
	return( 0 );
}

/* Tests libfwps_record_get_data_size and libfwps_record_get_data
 * Returns 1 if successful or 0 if not
 */
int fwps_test_record_data(
     libfwps_record_t *record )
{
	uint8_t data[ 128 ];

	libcerror_error_t *error      = NULL;
	libfwps_record_t *null_record = NULL;
	size_t data_size              = 0;
	int result                    = 0;

	/* Regular cases
	 */
	result = libfwps_record_get_data_size( record, &data_size, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FWPS_TEST_ASSERT_EQUAL_SIZE( "data_size", data_size, (size_t) 92 );
	FWPS_TEST_ASSERT_IS_NULL( "error", error );

	result = libfwps_record_get_data( record, data, data_size, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FWPS_TEST_ASSERT_IS_NULL( "error", error );
	FWPS_TEST_ASSERT_EQUAL_INT( "compare", memory_compare( data, &( fwps_test_record_data1[ 17 ] ), 92 ), 0 );

	/* Error cases for get_data_size
	 */
	result = libfwps_record_get_data_size( NULL, &data_size, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfwps_record_get_data_size( record, NULL, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Error cases for get_data
	 */
	result = libfwps_record_get_data( NULL, data, sizeof( data ), &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create null",
	 fwps_test_record_create_numeric( &null_record, 1, LIBFWPS_VALUE_TYPE_NULL, NULL, 0, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );

	result = libfwps_record_get_data( null_record, data, sizeof( data ), &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	libfwps_internal_record_free( (libfwps_internal_record_t **) &null_record, NULL );

	result = libfwps_record_get_data( record, NULL, sizeof( data ), &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfwps_record_get_data( record, data, 10, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfwps_record_get_data( record, data, (size_t) SSIZE_MAX + 1, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free( &error );
	}
	if( null_record != NULL )
	{
		libfwps_internal_record_free( (libfwps_internal_record_t **) &null_record, NULL );
	}
	return( 0 );
}

/* Tests scalar data getter functions (boolean, integers, timestamps, floating point, GUID)
 * Returns 1 if successful or 0 if not
 */
int fwps_test_record_scalar_getters(
     void )
{
	uint8_t bool_bytes[ 1 ]    = { 0x01 };
	uint8_t int8_bytes[ 1 ]    = { 0x7f };
	uint8_t int16_bytes[ 2 ]   = { 0x34, 0x12 };
	uint8_t int32_bytes[ 4 ]   = { 0x78, 0x56, 0x34, 0x12 };
	uint8_t int64_bytes[ 8 ]   = { 0x88, 0x77, 0x66, 0x55, 0x44, 0x33, 0x22, 0x11 };
	uint8_t float32_bytes[ 4 ] = { 0x00, 0x00, 0xc0, 0x3f }; /* 1.5f */
	uint8_t float64_bytes[ 8 ] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x40 }; /* 2.5 */
	uint8_t guid_bytes[ 16 ]   = {
		0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
		0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10 };
	uint8_t guid_out[ 16 ];

	libcerror_error_t *error              = NULL;
	libfwps_record_t *record              = NULL;
	libfwps_internal_record_t *int_record = NULL;
	uint8_t value_boolean                 = 0;
	uint8_t value_8bit                    = 0;
	uint16_t value_16bit                  = 0;
	uint32_t value_32bit                  = 0;
	uint64_t value_64bit                  = 0;
	double value_double                   = 0.0;
	int result                            = 0;

	/* Boolean
	 */
	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create bool",
	 fwps_test_record_create_numeric( &record, 1, LIBFWPS_VALUE_TYPE_BOOLEAN, bool_bytes, 1, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );
	int_record = (libfwps_internal_record_t *) record;

	result = libfwps_record_get_data_as_boolean( record, &value_boolean, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FWPS_TEST_ASSERT_EQUAL_UINT8( "value_boolean", value_boolean, 1 );

	result = libfwps_record_get_data_as_boolean( NULL, &value_boolean, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfwps_record_get_data_as_boolean( record, NULL, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	int_record->value_data_size = 2;
	result = libfwps_record_get_data_as_boolean( record, &value_boolean, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	int_record->value_data_size = 1;

	/* Wrong type on 8-bit getter */
	result = libfwps_record_get_data_as_8bit_integer( record, &value_8bit, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Missing value_data */
	{
		uint8_t *saved_data = int_record->value_data;
		int_record->value_data = NULL;
		result = libfwps_record_get_data_as_boolean( record, &value_boolean, &error );
		FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
		libcerror_error_free( &error );
		int_record->value_data = saved_data;
	}
	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	/* 8-bit integer
	 */
	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create int8",
	 fwps_test_record_create_numeric( &record, 1, LIBFWPS_VALUE_TYPE_INTEGER_8BIT_UNSIGNED, int8_bytes, 1, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );
	int_record = (libfwps_internal_record_t *) record;

	result = libfwps_record_get_data_as_8bit_integer( record, &value_8bit, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FWPS_TEST_ASSERT_EQUAL_UINT8( "value_8bit", value_8bit, 0x7f );

	result = libfwps_record_get_data_as_8bit_integer( NULL, &value_8bit, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfwps_record_get_data_as_8bit_integer( record, NULL, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfwps_record_get_data_as_boolean( record, &value_boolean, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	int_record->value_data_size = 2;
	result = libfwps_record_get_data_as_8bit_integer( record, &value_8bit, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	int_record->value_data_size = 1;

	{
		uint8_t *saved_data = int_record->value_data;
		int_record->value_data = NULL;
		result = libfwps_record_get_data_as_8bit_integer( record, &value_8bit, &error );
		FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
		libcerror_error_free( &error );
		int_record->value_data = saved_data;
	}
	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	/* 16-bit integer
	 */
	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create int16",
	 fwps_test_record_create_numeric( &record, 1, LIBFWPS_VALUE_TYPE_INTEGER_16BIT_UNSIGNED, int16_bytes, 2, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );
	int_record = (libfwps_internal_record_t *) record;

	result = libfwps_record_get_data_as_16bit_integer( record, &value_16bit, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FWPS_TEST_ASSERT_EQUAL_UINT16( "value_16bit", value_16bit, 0x1234 );

	result = libfwps_record_get_data_as_16bit_integer( NULL, &value_16bit, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfwps_record_get_data_as_16bit_integer( record, NULL, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfwps_record_get_data_as_32bit_integer( record, &value_32bit, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	int_record->value_data_size = 4;
	result = libfwps_record_get_data_as_16bit_integer( record, &value_16bit, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	int_record->value_data_size = 2;

	{
		uint8_t *saved_data = int_record->value_data;
		int_record->value_data = NULL;
		result = libfwps_record_get_data_as_16bit_integer( record, &value_16bit, &error );
		FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
		libcerror_error_free( &error );
		int_record->value_data = saved_data;
	}
	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	/* 32-bit integer
	 */
	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create int32",
	 fwps_test_record_create_numeric( &record, 1, LIBFWPS_VALUE_TYPE_INTEGER_32BIT_UNSIGNED, int32_bytes, 4, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );
	int_record = (libfwps_internal_record_t *) record;

	result = libfwps_record_get_data_as_32bit_integer( record, &value_32bit, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FWPS_TEST_ASSERT_EQUAL_UINT32( "value_32bit", value_32bit, (uint32_t) 0x12345678UL );

	result = libfwps_record_get_data_as_32bit_integer( NULL, &value_32bit, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfwps_record_get_data_as_32bit_integer( record, NULL, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfwps_record_get_data_as_16bit_integer( record, &value_16bit, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	int_record->value_data_size = 8;
	result = libfwps_record_get_data_as_32bit_integer( record, &value_32bit, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	int_record->value_data_size = 4;

	{
		uint8_t *saved_data = int_record->value_data;
		int_record->value_data = NULL;
		result = libfwps_record_get_data_as_32bit_integer( record, &value_32bit, &error );
		FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
		libcerror_error_free( &error );
		int_record->value_data = saved_data;
	}
	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	/* 64-bit integer
	 */
	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create int64",
	 fwps_test_record_create_numeric( &record, 1, LIBFWPS_VALUE_TYPE_INTEGER_64BIT_UNSIGNED, int64_bytes, 8, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );
	int_record = (libfwps_internal_record_t *) record;

	result = libfwps_record_get_data_as_64bit_integer( record, &value_64bit, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FWPS_TEST_ASSERT_EQUAL_UINT64( "value_64bit", value_64bit, (uint64_t) 0x1122334455667788ULL );

	result = libfwps_record_get_data_as_64bit_integer( NULL, &value_64bit, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfwps_record_get_data_as_64bit_integer( record, NULL, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfwps_record_get_data_as_floatingtime( record, &value_64bit, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfwps_record_get_data_as_filetime( record, &value_64bit, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfwps_record_get_data_as_floating_point( record, &value_double, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfwps_record_get_data_as_guid( record, guid_out, 16, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	int_record->value_data_size = 4;
	result = libfwps_record_get_data_as_64bit_integer( record, &value_64bit, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	int_record->value_data_size = 8;

	{
		uint8_t *saved_data = int_record->value_data;
		int_record->value_data = NULL;
		result = libfwps_record_get_data_as_64bit_integer( record, &value_64bit, &error );
		FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
		libcerror_error_free( &error );
		int_record->value_data = saved_data;
	}
	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	/* Floatingtime (APPLICATION_TIME)
	 */
	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create apptime",
	 fwps_test_record_create_numeric( &record, 1, LIBFWPS_VALUE_TYPE_APPLICATION_TIME, int64_bytes, 8, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );
	int_record = (libfwps_internal_record_t *) record;

	result = libfwps_record_get_data_as_floatingtime( record, &value_64bit, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FWPS_TEST_ASSERT_EQUAL_UINT64( "floatingtime", value_64bit, (uint64_t) 0x1122334455667788ULL );

	result = libfwps_record_get_data_as_floatingtime( NULL, &value_64bit, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfwps_record_get_data_as_floatingtime( record, NULL, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	int_record->value_data_size = 4;
	result = libfwps_record_get_data_as_floatingtime( record, &value_64bit, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	int_record->value_data_size = 8;

	{
		uint8_t *saved_data = int_record->value_data;
		int_record->value_data = NULL;
		result = libfwps_record_get_data_as_floatingtime( record, &value_64bit, &error );
		FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
		libcerror_error_free( &error );
		int_record->value_data = saved_data;
	}
	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	/* FILETIME
	 */
	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create filetime",
	 fwps_test_record_create_numeric( &record, 1, LIBFWPS_VALUE_TYPE_FILETIME, int64_bytes, 8, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );
	int_record = (libfwps_internal_record_t *) record;

	result = libfwps_record_get_data_as_filetime( record, &value_64bit, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FWPS_TEST_ASSERT_EQUAL_UINT64( "filetime", value_64bit, (uint64_t) 0x1122334455667788ULL );

	result = libfwps_record_get_data_as_filetime( NULL, &value_64bit, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfwps_record_get_data_as_filetime( record, NULL, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	int_record->value_data_size = 4;
	result = libfwps_record_get_data_as_filetime( record, &value_64bit, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	int_record->value_data_size = 8;

	{
		uint8_t *saved_data = int_record->value_data;
		int_record->value_data = NULL;
		result = libfwps_record_get_data_as_filetime( record, &value_64bit, &error );
		FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
		libcerror_error_free( &error );
		int_record->value_data = saved_data;
	}
	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	/* Floating point 32-bit
	 */
	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create float32",
	 fwps_test_record_create_numeric( &record, 1, LIBFWPS_VALUE_TYPE_FLOAT_32BIT, float32_bytes, 4, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );
	int_record = (libfwps_internal_record_t *) record;

	result = libfwps_record_get_data_as_floating_point( record, &value_double, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FWPS_TEST_ASSERT_EQUAL_FLOAT( "value_double", value_double, 1.5 );

	result = libfwps_record_get_data_as_floating_point( NULL, &value_double, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfwps_record_get_data_as_floating_point( record, NULL, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	int_record->value_data_size = 2;
	result = libfwps_record_get_data_as_floating_point( record, &value_double, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	int_record->value_data_size = 4;

	{
		uint8_t *saved_data = int_record->value_data;
		int_record->value_data = NULL;
		result = libfwps_record_get_data_as_floating_point( record, &value_double, &error );
		FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
		libcerror_error_free( &error );
		int_record->value_data = saved_data;
	}
	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	/* Floating point 64-bit
	 */
	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create float64",
	 fwps_test_record_create_numeric( &record, 1, LIBFWPS_VALUE_TYPE_DOUBLE_64BIT, float64_bytes, 8, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );

	result = libfwps_record_get_data_as_floating_point( record, &value_double, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FWPS_TEST_ASSERT_EQUAL_FLOAT( "value_double", value_double, 2.5 );

	/* Wrong type for 64-bit integer getter */
	result = libfwps_record_get_data_as_64bit_integer( record, &value_64bit, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	/* GUID
	 */
	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create guid",
	 fwps_test_record_create_numeric( &record, 1, LIBFWPS_VALUE_TYPE_GUID, guid_bytes, 16, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );
	int_record = (libfwps_internal_record_t *) record;

	result = libfwps_record_get_data_as_guid( record, guid_out, 16, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FWPS_TEST_ASSERT_EQUAL_INT( "compare", memory_compare( guid_out, guid_bytes, 16 ), 0 );

	result = libfwps_record_get_data_as_guid( NULL, guid_out, 16, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfwps_record_get_data_as_guid( record, NULL, 16, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfwps_record_get_data_as_guid( record, guid_out, 15, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfwps_record_get_data_as_guid( record, guid_out, (size_t) SSIZE_MAX + 1, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	int_record->value_data_size = 8;
	result = libfwps_record_get_data_as_guid( record, guid_out, 16, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	int_record->value_data_size = 16;

	{
		uint8_t *saved_data = int_record->value_data;
		int_record->value_data = NULL;
		result = libfwps_record_get_data_as_guid( record, guid_out, 16, &error );
		FWPS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
		libcerror_error_free( &error );
		int_record->value_data = saved_data;
	}
	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free( &error );
	}
	if( record != NULL )
	{
		libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );
	}
	return( 0 );
}

/* Tests all 8 string and path string getter functions across UTF-16LE, CP1252, UTF-7, UTF-8,
 * empty data, invalid codepages, unpaired surrogates, and truncated CJK multi-byte lead bytes
 * Returns 1 if successful or 0 if not
 */
int fwps_test_record_string_getters(
     libfwps_record_t *utf16_record )
{
	uint8_t ascii_hello[ 6 ]       = { 'H', 'e', 'l', 'l', 'o', 0x00 };
	uint8_t truncated_lead[ 1 ]    = { 0x81 };
	uint8_t unpaired_surr[ 4 ]     = { 0x00, 0xd8, 0x00, 0x00 };
	uint8_t bool_bytes[ 1 ]        = { 0x01 };
	uint8_t utf8_buf[ 128 ];
	uint16_t utf16_buf[ 128 ];
	int codepages[ 4 ]             = {
		LIBFWPS_CODEPAGE_WINDOWS_932,
		LIBFWPS_CODEPAGE_WINDOWS_936,
		LIBFWPS_CODEPAGE_WINDOWS_949,
		LIBFWPS_CODEPAGE_WINDOWS_950 };

	libcerror_error_t *error       = NULL;
	libfwps_record_t *record       = NULL;
	libfwps_record_t *wrong_record = NULL;
	size_t utf8_size               = 0;
	size_t utf16_size              = 0;
	int idx                        = 0;
	int result                     = 0;

	/* 1. Regular UTF-16LE record (fwps_test_record_data1)
	 */
	result = libfwps_record_get_data_as_utf8_string_size( utf16_record, &utf8_size, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FWPS_TEST_ASSERT_EQUAL_SIZE( "utf8_size", utf8_size, (size_t) 46 );

	result = libfwps_record_get_data_as_utf8_string( utf16_record, utf8_buf, utf8_size, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FWPS_TEST_ASSERT_EQUAL_INT( "compare", narrow_string_compare( (char *) utf8_buf, "S-1-5-21-4060289323-199701022-3924801681-1000", 46 ), 0 );

	result = libfwps_record_get_data_as_utf16_string_size( utf16_record, &utf16_size, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FWPS_TEST_ASSERT_EQUAL_SIZE( "utf16_size", utf16_size, (size_t) 46 );

	result = libfwps_record_get_data_as_utf16_string( utf16_record, utf16_buf, utf16_size, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FWPS_TEST_ASSERT_EQUAL_UINT16( "utf16_buf[0]", utf16_buf[ 0 ], (uint16_t) 'S' );

	result = libfwps_record_get_data_as_utf8_path_string_size( utf16_record, &utf8_size, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FWPS_TEST_ASSERT_EQUAL_SIZE( "utf8_size", utf8_size, (size_t) 46 );

	result = libfwps_record_get_data_as_utf8_path_string( utf16_record, utf8_buf, utf8_size, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libfwps_record_get_data_as_utf16_path_string_size( utf16_record, &utf16_size, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FWPS_TEST_ASSERT_EQUAL_SIZE( "utf16_size", utf16_size, (size_t) 46 );

	result = libfwps_record_get_data_as_utf16_path_string( utf16_record, utf16_buf, utf16_size, &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* 2. Argument error cases on all 8 string getters
	 */
	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create bool",
	 fwps_test_record_create_numeric( &wrong_record, 1, LIBFWPS_VALUE_TYPE_BOOLEAN, bool_bytes, 1, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );

	/* get_data_as_utf8_string_size errors */
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf8_string_size( NULL, &utf8_size, &error ), -1 );
	libcerror_error_free( &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf8_string_size( wrong_record, &utf8_size, &error ), -1 );
	libcerror_error_free( &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf8_string_size( utf16_record, NULL, &error ), -1 );
	libcerror_error_free( &error );

	/* get_data_as_utf8_string errors */
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf8_string( NULL, utf8_buf, 128, &error ), -1 );
	libcerror_error_free( &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf8_string( wrong_record, utf8_buf, 128, &error ), -1 );
	libcerror_error_free( &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf8_string( utf16_record, NULL, 128, &error ), -1 );
	libcerror_error_free( &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf8_string( utf16_record, utf8_buf, 0, &error ), -1 );
	libcerror_error_free( &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf8_string( utf16_record, utf8_buf, (size_t) SSIZE_MAX + 1, &error ), -1 );
	libcerror_error_free( &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf8_string( utf16_record, utf8_buf, 2, &error ), -1 );
	libcerror_error_free( &error );

	/* get_data_as_utf16_string_size errors */
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf16_string_size( NULL, &utf16_size, &error ), -1 );
	libcerror_error_free( &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf16_string_size( wrong_record, &utf16_size, &error ), -1 );
	libcerror_error_free( &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf16_string_size( utf16_record, NULL, &error ), -1 );
	libcerror_error_free( &error );

	/* get_data_as_utf16_string errors */
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf16_string( NULL, utf16_buf, 128, &error ), -1 );
	libcerror_error_free( &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf16_string( wrong_record, utf16_buf, 128, &error ), -1 );
	libcerror_error_free( &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf16_string( utf16_record, NULL, 128, &error ), -1 );
	libcerror_error_free( &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf16_string( utf16_record, utf16_buf, 0, &error ), -1 );
	libcerror_error_free( &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf16_string( utf16_record, utf16_buf, (size_t) SSIZE_MAX + 1, &error ), -1 );
	libcerror_error_free( &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf16_string( utf16_record, utf16_buf, 2, &error ), -1 );
	libcerror_error_free( &error );

	/* get_data_as_utf8_path_string_size errors */
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf8_path_string_size( NULL, &utf8_size, &error ), -1 );
	libcerror_error_free( &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf8_path_string_size( wrong_record, &utf8_size, &error ), -1 );
	libcerror_error_free( &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf8_path_string_size( utf16_record, NULL, &error ), -1 );
	libcerror_error_free( &error );

	/* get_data_as_utf8_path_string errors */
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf8_path_string( NULL, utf8_buf, 128, &error ), -1 );
	libcerror_error_free( &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf8_path_string( wrong_record, utf8_buf, 128, &error ), -1 );
	libcerror_error_free( &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf8_path_string( utf16_record, NULL, 128, &error ), -1 );
	libcerror_error_free( &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf8_path_string( utf16_record, utf8_buf, 0, &error ), -1 );
	libcerror_error_free( &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf8_path_string( utf16_record, utf8_buf, (size_t) SSIZE_MAX + 1, &error ), -1 );
	libcerror_error_free( &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf8_path_string( utf16_record, utf8_buf, 2, &error ), -1 );
	libcerror_error_free( &error );

	/* get_data_as_utf16_path_string_size errors */
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf16_path_string_size( NULL, &utf16_size, &error ), -1 );
	libcerror_error_free( &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf16_path_string_size( wrong_record, &utf16_size, &error ), -1 );
	libcerror_error_free( &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf16_path_string_size( utf16_record, NULL, &error ), -1 );
	libcerror_error_free( &error );

	/* get_data_as_utf16_path_string errors */
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf16_path_string( NULL, utf16_buf, 128, &error ), -1 );
	libcerror_error_free( &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf16_path_string( wrong_record, utf16_buf, 128, &error ), -1 );
	libcerror_error_free( &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf16_path_string( utf16_record, NULL, 128, &error ), -1 );
	libcerror_error_free( &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf16_path_string( utf16_record, utf16_buf, 0, &error ), -1 );
	libcerror_error_free( &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf16_path_string( utf16_record, utf16_buf, (size_t) SSIZE_MAX + 1, &error ), -1 );
	libcerror_error_free( &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf16_path_string( utf16_record, utf16_buf, 2, &error ), -1 );
	libcerror_error_free( &error );

	libfwps_internal_record_free( (libfwps_internal_record_t **) &wrong_record, NULL );

	/* 3. Empty string record (value_data_size == 0)
	 */
	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create empty ascii",
	 fwps_test_record_create_variable( &record, LIBFWPS_VALUE_TYPE_STRING_ASCII, 0, NULL, 0, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );

	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf8_string_size( record, &utf8_size, &error ), 1 );
	FWPS_TEST_ASSERT_EQUAL_SIZE( "utf8_size", utf8_size, (size_t) 0 );
	utf8_buf[ 0 ] = 0xff;
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf8_string( record, utf8_buf, 16, &error ), 1 );
	FWPS_TEST_ASSERT_EQUAL_UINT8( "utf8_buf[0]", utf8_buf[ 0 ], 0 );

	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf16_string_size( record, &utf16_size, &error ), 1 );
	FWPS_TEST_ASSERT_EQUAL_SIZE( "utf16_size", utf16_size, (size_t) 0 );
	utf16_buf[ 0 ] = 0xffff;
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf16_string( record, utf16_buf, 16, &error ), 1 );
	FWPS_TEST_ASSERT_EQUAL_UINT16( "utf16_buf[0]", utf16_buf[ 0 ], 0 );

	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf8_path_string_size( record, &utf8_size, &error ), 1 );
	FWPS_TEST_ASSERT_EQUAL_SIZE( "utf8_size", utf8_size, (size_t) 0 );
	utf8_buf[ 0 ] = 0xff;
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf8_path_string( record, utf8_buf, 16, &error ), 1 );
	FWPS_TEST_ASSERT_EQUAL_UINT8( "utf8_buf[0]", utf8_buf[ 0 ], 0 );

	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf16_path_string_size( record, &utf16_size, &error ), 1 );
	FWPS_TEST_ASSERT_EQUAL_SIZE( "utf16_size", utf16_size, (size_t) 0 );
	utf16_buf[ 0 ] = 0xffff;
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf16_path_string( record, utf16_buf, 16, &error ), 1 );
	FWPS_TEST_ASSERT_EQUAL_UINT16( "utf16_buf[0]", utf16_buf[ 0 ], 0 );

	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	/* 4. ASCII string with CP1252, UTF-7 (65000), UTF-8 (65001), and invalid codepage
	 */
	{
		int test_codepages[ 3 ] = { LIBFWPS_CODEPAGE_WINDOWS_1252, 65000, 65001 };

		for( idx = 0; idx < 3; idx++ )
		{
			FWPS_TEST_ASSERT_EQUAL_INT(
			 "create ascii",
			 fwps_test_record_create_variable( &record, LIBFWPS_VALUE_TYPE_STRING_ASCII, 6, ascii_hello, 6, test_codepages[ idx ] ),
			 1 );

			FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf8_string_size( record, &utf8_size, &error ), 1 );
			FWPS_TEST_ASSERT_EQUAL_SIZE( "utf8_size", utf8_size, (size_t) 6 );
			FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf8_string( record, utf8_buf, utf8_size, &error ), 1 );
			FWPS_TEST_ASSERT_EQUAL_INT( "compare", narrow_string_compare( (char *) utf8_buf, "Hello", 6 ), 0 );

			FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf16_string_size( record, &utf16_size, &error ), 1 );
			FWPS_TEST_ASSERT_EQUAL_SIZE( "utf16_size", utf16_size, (size_t) 6 );
			FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf16_string( record, utf16_buf, utf16_size, &error ), 1 );
			FWPS_TEST_ASSERT_EQUAL_UINT16( "utf16_buf[0]", utf16_buf[ 0 ], (uint16_t) 'H' );

			FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf8_path_string_size( record, &utf8_size, &error ), 1 );
			FWPS_TEST_ASSERT_EQUAL_SIZE( "utf8_size", utf8_size, (size_t) 6 );
			FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf8_path_string( record, utf8_buf, utf8_size, &error ), 1 );
			FWPS_TEST_ASSERT_EQUAL_INT( "compare", narrow_string_compare( (char *) utf8_buf, "Hello", 6 ), 0 );

			FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf16_path_string_size( record, &utf16_size, &error ), 1 );
			FWPS_TEST_ASSERT_EQUAL_SIZE( "utf16_size", utf16_size, (size_t) 6 );
			FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf16_path_string( record, utf16_buf, utf16_size, &error ), 1 );
			FWPS_TEST_ASSERT_EQUAL_UINT16( "utf16_buf[0]", utf16_buf[ 0 ], (uint16_t) 'H' );

			libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );
		}
	}

	/* Invalid codepage failure path on size getters
	 */
	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create invalid cp",
	 fwps_test_record_create_variable( &record, LIBFWPS_VALUE_TYPE_STRING_ASCII, 6, ascii_hello, 6, -1 ),
	 1 );

	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf8_string_size( record, &utf8_size, &error ), -1 );
	libcerror_error_free( &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf16_string_size( record, &utf16_size, &error ), -1 );
	libcerror_error_free( &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf8_path_string_size( record, &utf8_size, &error ), -1 );
	libcerror_error_free( &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf16_path_string_size( record, &utf16_size, &error ), -1 );
	libcerror_error_free( &error );

	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	/* 5. Unpaired surrogate in UTF-16LE (fails regular string getters, succeeds path string getters)
	 */
	FWPS_TEST_ASSERT_EQUAL_INT(
	 "create unpaired surrogate",
	 fwps_test_record_create_variable( &record, LIBFWPS_VALUE_TYPE_STRING_UNICODE, 2, unpaired_surr, 4, LIBFWPS_CODEPAGE_WINDOWS_1252 ),
	 1 );

	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf8_string_size( record, &utf8_size, &error ), -1 );
	libcerror_error_free( &error );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf16_string_size( record, &utf16_size, &error ), -1 );
	libcerror_error_free( &error );

	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf8_path_string_size( record, &utf8_size, &error ), 1 );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf8_path_string( record, utf8_buf, utf8_size, &error ), 1 );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf16_path_string_size( record, &utf16_size, &error ), 1 );
	FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf16_path_string( record, utf16_buf, utf16_size, &error ), 1 );
	FWPS_TEST_ASSERT_EQUAL_UINT16( "utf16_buf[0]", utf16_buf[ 0 ], 0xd800 );

	libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );

	/* 6. Regression test for truncated 1-byte CJK multi-byte lead byte (ASan heap-buffer-overflow)
	 */
	for( idx = 0; idx < 4; idx++ )
	{
		FWPS_TEST_ASSERT_EQUAL_INT(
		 "create cjk truncated lead byte",
		 fwps_test_record_create_variable( &record, LIBFWPS_VALUE_TYPE_STRING_ASCII, 1, truncated_lead, 1, codepages[ idx ] ),
		 1 );

		FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf8_string_size( record, &utf8_size, &error ), 1 );
		FWPS_TEST_ASSERT_EQUAL_SIZE( "utf8_size", utf8_size, (size_t) 4 );
		FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf8_string( record, utf8_buf, utf8_size, &error ), 1 );
		FWPS_TEST_ASSERT_EQUAL_UINT8( "utf8_buf[0]", utf8_buf[ 0 ], 0xef );
		FWPS_TEST_ASSERT_EQUAL_UINT8( "utf8_buf[1]", utf8_buf[ 1 ], 0xbf );
		FWPS_TEST_ASSERT_EQUAL_UINT8( "utf8_buf[2]", utf8_buf[ 2 ], 0xbd );
		FWPS_TEST_ASSERT_EQUAL_UINT8( "utf8_buf[3]", utf8_buf[ 3 ], 0x00 );

		FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf16_string_size( record, &utf16_size, &error ), 1 );
		FWPS_TEST_ASSERT_EQUAL_SIZE( "utf16_size", utf16_size, (size_t) 2 );
		FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf16_string( record, utf16_buf, utf16_size, &error ), 1 );
		FWPS_TEST_ASSERT_EQUAL_UINT16( "utf16_buf[0]", utf16_buf[ 0 ], 0xfffd );
		FWPS_TEST_ASSERT_EQUAL_UINT16( "utf16_buf[1]", utf16_buf[ 1 ], 0x0000 );

		FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf8_path_string_size( record, &utf8_size, &error ), 1 );
		FWPS_TEST_ASSERT_EQUAL_SIZE( "utf8_size", utf8_size, (size_t) 4 );
		FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf8_path_string( record, utf8_buf, utf8_size, &error ), 1 );

		FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf16_path_string_size( record, &utf16_size, &error ), 1 );
		FWPS_TEST_ASSERT_EQUAL_SIZE( "utf16_size", utf16_size, (size_t) 2 );
		FWPS_TEST_ASSERT_EQUAL_INT( "result", libfwps_record_get_data_as_utf16_path_string( record, utf16_buf, utf16_size, &error ), 1 );

		libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free( &error );
	}
	if( record != NULL )
	{
		libfwps_internal_record_free( (libfwps_internal_record_t **) &record, NULL );
	}
	if( wrong_record != NULL )
	{
		libfwps_internal_record_free( (libfwps_internal_record_t **) &wrong_record, NULL );
	}
	return( 0 );
}

#if defined( HAVE_DEBUG_OUTPUT )

/* Tests the libfwps_debug_print_utf16_string_value function
 * Returns 1 if successful or 0 if not
 */
int fwps_test_debug_print_utf16_string_value(
     void )
{
	uint8_t valid_utf16[ 6 ]   = { 'A', 0x00, 'B', 0x00, 0x00, 0x00 };
	uint8_t invalid_utf16[ 1 ] = { 0x41 };

	libcerror_error_t *error   = NULL;
	int result                 = 0;

	libfwps_notify_set_stream(
	 NULL,
	 NULL );

	/* Test NULL and zero-size byte stream
	 */
	result = libfwps_debug_print_utf16_string_value(
	          "test",
	          "value",
	          NULL,
	          0,
	          LIBUNA_ENDIAN_LITTLE,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FWPS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfwps_debug_print_utf16_string_value(
	          "test",
	          "value",
	          valid_utf16,
	          0,
	          LIBUNA_ENDIAN_LITTLE,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test valid UTF-16LE string
	 */
	result = libfwps_debug_print_utf16_string_value(
	          "test",
	          "value",
	          valid_utf16,
	          6,
	          LIBUNA_ENDIAN_LITTLE,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FWPS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case (invalid UTF-16 stream)
	 */
	result = libfwps_debug_print_utf16_string_value(
	          "test",
	          "value",
	          invalid_utf16,
	          1,
	          LIBUNA_ENDIAN_LITTLE,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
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

#endif /* defined( HAVE_DEBUG_OUTPUT ) */

#endif /* defined( __GNUC__ ) && !defined( LIBFWPS_DLL_IMPORT ) */

/* Tests the libfwps_record_get_value_type function
 * Returns 1 if successful or 0 if not
 */
int fwps_test_record_get_value_type(
     libfwps_record_t *record )
{
	libcerror_error_t *error = NULL;
	uint32_t value_type      = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfwps_record_get_value_type(
	          record,
	          &value_type,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FWPS_TEST_ASSERT_EQUAL_UINT32(
	 "value_type",
	 value_type,
	 (uint32_t) 0x0000001fUL );

	FWPS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfwps_record_get_value_type(
	          NULL,
	          &value_type,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfwps_record_get_value_type(
	          record,
	          NULL,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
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
     int argc FWPS_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] FWPS_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc FWPS_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] FWPS_TEST_ATTRIBUTE_UNUSED )
#endif
{
#if defined( __GNUC__ ) && !defined( LIBFWPS_DLL_IMPORT )
#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	libcerror_error_t *error = NULL;
	libfwps_record_t *record = NULL;
	int result               = 0;
#endif
#endif /* defined( __GNUC__ ) && !defined( LIBFWPS_DLL_IMPORT ) */

	FWPS_TEST_UNREFERENCED_PARAMETER( argc )
	FWPS_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBFWPS_DLL_IMPORT )

	FWPS_TEST_RUN(
	 "libfwps_record_initialize",
	 fwps_test_record_initialize );

#endif /* defined( __GNUC__ ) && !defined( LIBFWPS_DLL_IMPORT ) */

	FWPS_TEST_RUN(
	 "libfwps_record_free",
	 fwps_test_record_free );

#if defined( __GNUC__ ) && !defined( LIBFWPS_DLL_IMPORT )

	FWPS_TEST_RUN(
	 "libfwps_record_copy_from_byte_stream",
	 fwps_test_record_copy_from_byte_stream );

#endif /* defined( __GNUC__ ) && !defined( LIBFWPS_DLL_IMPORT ) */

#if defined( __GNUC__ ) && !defined( LIBFWPS_DLL_IMPORT )
#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	/* Initialize record for tests
	 */
	result = libfwps_record_initialize(
	          &record,
	          LIBFWPS_RECORD_TYPE_NUMERIC,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "record",
	 record );

	FWPS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfwps_record_copy_from_byte_stream(
	          record,
	          fwps_test_record_data1,
	          113,
	          LIBFWPS_CODEPAGE_WINDOWS_1252,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FWPS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FWPS_TEST_RUN_WITH_ARGS(
	 "libfwps_record_entry_name_and_type",
	 fwps_test_record_entry_name_and_type,
	 record );

	FWPS_TEST_RUN_WITH_ARGS(
	 "libfwps_record_value_name",
	 fwps_test_record_value_name,
	 record );

	FWPS_TEST_RUN_WITH_ARGS(
	 "libfwps_record_get_value_type",
	 fwps_test_record_get_value_type,
	 record );

	FWPS_TEST_RUN_WITH_ARGS(
	 "libfwps_record_data",
	 fwps_test_record_data,
	 record );

	FWPS_TEST_RUN(
	 "libfwps_record_scalar_getters",
	 fwps_test_record_scalar_getters );

	FWPS_TEST_RUN_WITH_ARGS(
	 "libfwps_record_string_getters",
	 fwps_test_record_string_getters,
	 record );

#if defined( HAVE_DEBUG_OUTPUT )

	FWPS_TEST_RUN(
	 "libfwps_debug_print_utf16_string_value",
	 fwps_test_debug_print_utf16_string_value );

#endif /* defined( HAVE_DEBUG_OUTPUT ) */

	/* Clean up
	 */
	result = libfwps_internal_record_free(
	          (libfwps_internal_record_t **) &record,
	          &error );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FWPS_TEST_ASSERT_IS_NULL(
	 "record",
	 record );

	FWPS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */
#endif /* defined( __GNUC__ ) && !defined( LIBFWPS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
#if defined( __GNUC__ ) && !defined( LIBFWPS_DLL_IMPORT )
#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( record != NULL )
	{
		libfwps_internal_record_free(
		 (libfwps_internal_record_t **) &record,
		 NULL );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */
#endif /* defined( __GNUC__ ) && !defined( LIBFWPS_DLL_IMPORT ) */

	return( EXIT_FAILURE );
}
