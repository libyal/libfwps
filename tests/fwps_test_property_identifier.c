/*
 * Library property_identifier and format_class_identifier test program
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
#include <file_stream.h>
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

#include "../libfwps/libfwps_format_class_identifier.h"
#include "../libfwps/libfwps_property_identifier.h"

static const uint8_t fwps_test_format_class_identifier_document_summary_information[ 16 ] = {
	0x02, 0xd5, 0xcd, 0xd5, 0x9c, 0x2e, 0x1b, 0x10, 0x93, 0x97, 0x08, 0x00, 0x2b, 0x2c, 0xf9, 0xae };

static const uint8_t fwps_test_format_class_identifier_summary_information[ 16 ] = {
	0xe0, 0x85, 0x9f, 0xf2, 0xf9, 0x4f, 0x68, 0x10, 0xab, 0x91, 0x08, 0x00, 0x2b, 0x27, 0xb3, 0xd9 };

static const uint8_t fwps_test_format_class_identifier_user_defined[ 16 ] = {
	0x05, 0xd5, 0xcd, 0xd5, 0x9c, 0x2e, 0x1b, 0x10, 0x93, 0x97, 0x08, 0x00, 0x2b, 0x2c, 0xf9, 0xae };

static const uint8_t fwps_test_format_class_identifier_unknown[ 16 ] = {
	0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f };

/* Tests the libfwps_format_class_identifier_get_identifier function
 * Returns 1 if successful or 0 if not
 */
int fwps_test_format_class_identifier_get_identifier(
     void )
{
	const char *identifier = NULL;
	int result             = 0;

	/* Test regular cases
	 */
	identifier = libfwps_format_class_identifier_get_identifier(
	              fwps_test_format_class_identifier_document_summary_information );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "identifier",
	 identifier );

	result = narrow_string_compare(
	          identifier,
	          "FMTID_DocumentSummaryInformation",
	          33 );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	identifier = libfwps_format_class_identifier_get_identifier(
	              fwps_test_format_class_identifier_summary_information );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "identifier",
	 identifier );

	result = narrow_string_compare(
	          identifier,
	          "FMTID_SummaryInformation",
	          25 );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	identifier = libfwps_format_class_identifier_get_identifier(
	              fwps_test_format_class_identifier_user_defined );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "identifier",
	 identifier );

	result = narrow_string_compare(
	          identifier,
	          "FMTID_UserDefinedProperties",
	          28 );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	identifier = libfwps_format_class_identifier_get_identifier(
	              fwps_test_format_class_identifier_unknown );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "identifier",
	 identifier );

	result = narrow_string_compare(
	          identifier,
	          "Unknown",
	          8 );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	identifier = libfwps_format_class_identifier_get_identifier(
	              NULL );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "identifier",
	 identifier );

	result = narrow_string_compare(
	          identifier,
	          "Invalid format class identifier",
	          32 );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libfwps_format_class_identifier_get_description function
 * Returns 1 if successful or 0 if not
 */
int fwps_test_format_class_identifier_get_description(
     void )
{
	const char *description = NULL;
	int result              = 0;

	/* Test regular cases
	 */
	description = libfwps_format_class_identifier_get_description(
	               fwps_test_format_class_identifier_document_summary_information );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	result = narrow_string_compare(
	          description,
	          "Document summary information",
	          29 );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = libfwps_format_class_identifier_get_description(
	               fwps_test_format_class_identifier_summary_information );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	result = narrow_string_compare(
	          description,
	          "Summary information",
	          20 );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = libfwps_format_class_identifier_get_description(
	               fwps_test_format_class_identifier_user_defined );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	result = narrow_string_compare(
	          description,
	          "User defined",
	          13 );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = libfwps_format_class_identifier_get_description(
	               fwps_test_format_class_identifier_unknown );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	result = narrow_string_compare(
	          description,
	          "Unknown",
	          8 );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	description = libfwps_format_class_identifier_get_description(
	               NULL );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	result = narrow_string_compare(
	          description,
	          "Invalid format class identifier",
	          32 );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBFWPS_DLL_IMPORT )
#if defined( HAVE_DEBUG_OUTPUT )

/* Tests the libfwps_property_identifier_get_identifier function
 * Returns 1 if successful or 0 if not
 */
int fwps_test_property_identifier_get_identifier(
     void )
{
	const char *identifier = NULL;
	int result             = 0;

	/* Test regular cases
	 */
	identifier = libfwps_property_identifier_get_identifier(
	              fwps_test_format_class_identifier_document_summary_information,
	              0x0001,
	              0x0002 );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "identifier",
	 identifier );

	result = narrow_string_compare(
	          identifier,
	          "PIDDSI_CODEPAGE",
	          16 );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	identifier = libfwps_property_identifier_get_identifier(
	              fwps_test_format_class_identifier_document_summary_information,
	              0x0002,
	              0x001f );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "identifier",
	 identifier );

	result = narrow_string_compare(
	          identifier,
	          "PIDDSI_CATEGORY",
	          16 );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	identifier = libfwps_property_identifier_get_identifier(
	              fwps_test_format_class_identifier_document_summary_information,
	              0x000d,
	              0x101f );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "identifier",
	 identifier );

	result = narrow_string_compare(
	          identifier,
	          "PIDDSI_DOCPARTS",
	          16 );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	identifier = libfwps_property_identifier_get_identifier(
	              fwps_test_format_class_identifier_document_summary_information,
	              0xffff,
	              0x0001 );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "identifier",
	 identifier );

	result = narrow_string_compare(
	          identifier,
	          "_UNKNOWN_",
	          10 );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	identifier = libfwps_property_identifier_get_identifier(
	              fwps_test_format_class_identifier_summary_information,
	              0x0002,
	              0x001e );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "identifier",
	 identifier );

	result = narrow_string_compare(
	          identifier,
	          "PIDSI_TITLE",
	          12 );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	identifier = libfwps_property_identifier_get_identifier(
	              fwps_test_format_class_identifier_summary_information,
	              0x0002,
	              0x001f );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "identifier",
	 identifier );

	result = narrow_string_compare(
	          identifier,
	          "PIDSI_TITLE",
	          12 );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	identifier = libfwps_property_identifier_get_identifier(
	              fwps_test_format_class_identifier_unknown,
	              0x0002,
	              0x001e );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "identifier",
	 identifier );

	result = narrow_string_compare(
	          identifier,
	          "_UNKNOWN_",
	          10 );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	identifier = libfwps_property_identifier_get_identifier(
	              NULL,
	              0x0002,
	              0x001e );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "identifier",
	 identifier );

	result = narrow_string_compare(
	          identifier,
	          "_UNKNOWN_",
	          10 );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libfwps_property_identifier_get_description function
 * Returns 1 if successful or 0 if not
 */
int fwps_test_property_identifier_get_description(
     void )
{
	const char *description = NULL;
	int result              = 0;

	/* Test regular cases
	 */
	description = libfwps_property_identifier_get_description(
	               fwps_test_format_class_identifier_document_summary_information,
	               0x0001,
	               0x0002 );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	result = narrow_string_compare(
	          description,
	          "Codepage",
	          9 );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = libfwps_property_identifier_get_description(
	               fwps_test_format_class_identifier_document_summary_information,
	               0x0002,
	               0x001f );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	result = narrow_string_compare(
	          description,
	          "Category",
	          9 );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = libfwps_property_identifier_get_description(
	               fwps_test_format_class_identifier_document_summary_information,
	               0x000d,
	               0x101f );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	result = narrow_string_compare(
	          description,
	          "Document parts",
	          15 );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = libfwps_property_identifier_get_description(
	               fwps_test_format_class_identifier_document_summary_information,
	               0xffff,
	               0x0001 );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	result = narrow_string_compare(
	          description,
	          "Unknown",
	          8 );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = libfwps_property_identifier_get_description(
	               fwps_test_format_class_identifier_summary_information,
	               0x0002,
	               0x001e );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	result = narrow_string_compare(
	          description,
	          "Title",
	          6 );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = libfwps_property_identifier_get_description(
	               fwps_test_format_class_identifier_summary_information,
	               0x0002,
	               0x001f );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	result = narrow_string_compare(
	          description,
	          "Title",
	          6 );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = libfwps_property_identifier_get_description(
	               fwps_test_format_class_identifier_unknown,
	               0x0002,
	               0x001e );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	result = narrow_string_compare(
	          description,
	          "Unknown",
	          8 );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	description = libfwps_property_identifier_get_description(
	               NULL,
	               0x0002,
	               0x001e );

	FWPS_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	result = narrow_string_compare(
	          description,
	          "Unknown",
	          8 );

	FWPS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( HAVE_DEBUG_OUTPUT ) */
#endif /* defined( __GNUC__ ) && !defined( LIBFWPS_DLL_IMPORT ) */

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
	FWPS_TEST_UNREFERENCED_PARAMETER( argc )
	FWPS_TEST_UNREFERENCED_PARAMETER( argv )

	FWPS_TEST_RUN(
	 "libfwps_format_class_identifier_get_identifier",
	 fwps_test_format_class_identifier_get_identifier );

	FWPS_TEST_RUN(
	 "libfwps_format_class_identifier_get_description",
	 fwps_test_format_class_identifier_get_description );

#if defined( __GNUC__ ) && !defined( LIBFWPS_DLL_IMPORT )
#if defined( HAVE_DEBUG_OUTPUT )

	FWPS_TEST_RUN(
	 "libfwps_property_identifier_get_identifier",
	 fwps_test_property_identifier_get_identifier );

	FWPS_TEST_RUN(
	 "libfwps_property_identifier_get_description",
	 fwps_test_property_identifier_get_description );

#endif /* defined( HAVE_DEBUG_OUTPUT ) */
#endif /* defined( __GNUC__ ) && !defined( LIBFWPS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
