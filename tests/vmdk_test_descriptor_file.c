/*
 * Library descriptor_file type test program
 *
 * Copyright (C) 2009-2026, Joachim Metz <joachim.metz@gmail.com>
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

#include "vmdk_test_libbfio.h"
#include "vmdk_test_libcerror.h"
#include "vmdk_test_libvmdk.h"
#include "vmdk_test_macros.h"
#include "vmdk_test_memory.h"
#include "vmdk_test_unused.h"

#include "../libvmdk/libvmdk_definitions.h"
#include "../libvmdk/libvmdk_descriptor_file.h"
#include "../libvmdk/libvmdk_extent_values.h"
#include "../libvmdk/libvmdk_libcdata.h"

#if defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT )

/* Tests the libvmdk_descriptor_file_initialize function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_descriptor_file_initialize(
     void )
{
	libcerror_error_t *error                   = NULL;
	libvmdk_descriptor_file_t *descriptor_file = NULL;
	int result                                 = 0;

#if defined( HAVE_VMDK_TEST_MEMORY )
	int number_of_malloc_fail_tests            = 1;
	int number_of_memset_fail_tests            = 1;
	int test_number                            = 0;
#endif

	/* Test regular cases
	 */
	result = libvmdk_descriptor_file_initialize(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "descriptor_file",
	 descriptor_file );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_descriptor_file_free(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "descriptor_file",
	 descriptor_file );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvmdk_descriptor_file_initialize(
	          NULL,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	descriptor_file = (libvmdk_descriptor_file_t *) 0x12345678UL;

	result = libvmdk_descriptor_file_initialize(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	descriptor_file = NULL;

#if defined( HAVE_VMDK_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libvmdk_descriptor_file_initialize with malloc failing
		 */
		vmdk_test_malloc_attempts_before_fail = test_number;

		result = libvmdk_descriptor_file_initialize(
		          &descriptor_file,
		          &error );

		if( vmdk_test_malloc_attempts_before_fail != -1 )
		{
			vmdk_test_malloc_attempts_before_fail = -1;

			if( descriptor_file != NULL )
			{
				libvmdk_descriptor_file_free(
				 &descriptor_file,
				 NULL );
			}
		}
		else
		{
			VMDK_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			VMDK_TEST_ASSERT_IS_NULL(
			 "descriptor_file",
			 descriptor_file );

			VMDK_TEST_ASSERT_IS_NOT_NULL(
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
		/* Test libvmdk_descriptor_file_initialize with memset failing
		 */
		vmdk_test_memset_attempts_before_fail = test_number;

		result = libvmdk_descriptor_file_initialize(
		          &descriptor_file,
		          &error );

		if( vmdk_test_memset_attempts_before_fail != -1 )
		{
			vmdk_test_memset_attempts_before_fail = -1;

			if( descriptor_file != NULL )
			{
				libvmdk_descriptor_file_free(
				 &descriptor_file,
				 NULL );
			}
		}
		else
		{
			VMDK_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			VMDK_TEST_ASSERT_IS_NULL(
			 "descriptor_file",
			 descriptor_file );

			VMDK_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_VMDK_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( descriptor_file != NULL )
	{
		libvmdk_descriptor_file_free(
		 &descriptor_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_descriptor_file_free function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_descriptor_file_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libvmdk_descriptor_file_free(
	          NULL,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libvmdk_descriptor_file_get_parent_content_identifier function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_descriptor_file_get_parent_content_identifier(
     void )
{
	libcerror_error_t *error                   = NULL;
	libvmdk_descriptor_file_t *descriptor_file = NULL;
	uint32_t parent_content_identifier         = 0;
	int parent_content_identifier_is_set       = 0;
	int result                                 = 0;

	/* Initialize test
	 */
	result = libvmdk_descriptor_file_initialize(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "descriptor_file",
	 descriptor_file );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvmdk_descriptor_file_get_parent_content_identifier(
	          descriptor_file,
	          &parent_content_identifier,
	          &error );

	VMDK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	parent_content_identifier_is_set = result;

	/* Test error cases
	 */
	result = libvmdk_descriptor_file_get_parent_content_identifier(
	          NULL,
	          &parent_content_identifier,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	if( parent_content_identifier_is_set != 0 )
	{
		result = libvmdk_descriptor_file_get_parent_content_identifier(
		          descriptor_file,
		          NULL,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Clean up
	 */
	result = libvmdk_descriptor_file_free(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "descriptor_file",
	 descriptor_file );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( descriptor_file != NULL )
	{
		libvmdk_descriptor_file_free(
		 &descriptor_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_descriptor_file_get_utf8_parent_filename_size function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_descriptor_file_get_utf8_parent_filename_size(
     void )
{
	libcerror_error_t *error                   = NULL;
	libvmdk_descriptor_file_t *descriptor_file = NULL;
	size_t utf8_parent_filename_size           = 0;
	int result                                 = 0;
	int utf8_parent_filename_size_is_set       = 0;

	/* Initialize test
	 */
	result = libvmdk_descriptor_file_initialize(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "descriptor_file",
	 descriptor_file );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvmdk_descriptor_file_get_utf8_parent_filename_size(
	          descriptor_file,
	          &utf8_parent_filename_size,
	          &error );

	VMDK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_parent_filename_size_is_set = result;

	/* Test error cases
	 */
	result = libvmdk_descriptor_file_get_utf8_parent_filename_size(
	          NULL,
	          &utf8_parent_filename_size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	if( utf8_parent_filename_size_is_set != 0 )
	{
		result = libvmdk_descriptor_file_get_utf8_parent_filename_size(
		          descriptor_file,
		          NULL,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Clean up
	 */
	result = libvmdk_descriptor_file_free(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "descriptor_file",
	 descriptor_file );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( descriptor_file != NULL )
	{
		libvmdk_descriptor_file_free(
		 &descriptor_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_descriptor_file_get_utf8_parent_filename function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_descriptor_file_get_utf8_parent_filename(
     void )
{
	uint8_t utf8_parent_filename[ 512 ];

	libcerror_error_t *error                   = NULL;
	libvmdk_descriptor_file_t *descriptor_file = NULL;
	int result                                 = 0;
	int utf8_parent_filename_is_set            = 0;

	/* Initialize test
	 */
	result = libvmdk_descriptor_file_initialize(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "descriptor_file",
	 descriptor_file );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvmdk_descriptor_file_get_utf8_parent_filename(
	          descriptor_file,
	          utf8_parent_filename,
	          512,
	          &error );

	VMDK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_parent_filename_is_set = result;

	/* Test error cases
	 */
	result = libvmdk_descriptor_file_get_utf8_parent_filename(
	          NULL,
	          utf8_parent_filename,
	          512,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	if( utf8_parent_filename_is_set != 0 )
	{
		result = libvmdk_descriptor_file_get_utf8_parent_filename(
		          descriptor_file,
		          NULL,
		          512,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = libvmdk_descriptor_file_get_utf8_parent_filename(
		          descriptor_file,
		          utf8_parent_filename,
		          0,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = libvmdk_descriptor_file_get_utf8_parent_filename(
		          descriptor_file,
		          utf8_parent_filename,
		          (size_t) SSIZE_MAX + 1,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Clean up
	 */
	result = libvmdk_descriptor_file_free(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "descriptor_file",
	 descriptor_file );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( descriptor_file != NULL )
	{
		libvmdk_descriptor_file_free(
		 &descriptor_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_descriptor_file_get_utf16_parent_filename_size function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_descriptor_file_get_utf16_parent_filename_size(
     void )
{
	libcerror_error_t *error                   = NULL;
	libvmdk_descriptor_file_t *descriptor_file = NULL;
	size_t utf16_parent_filename_size          = 0;
	int result                                 = 0;
	int utf16_parent_filename_size_is_set      = 0;

	/* Initialize test
	 */
	result = libvmdk_descriptor_file_initialize(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "descriptor_file",
	 descriptor_file );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvmdk_descriptor_file_get_utf16_parent_filename_size(
	          descriptor_file,
	          &utf16_parent_filename_size,
	          &error );

	VMDK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_parent_filename_size_is_set = result;

	/* Test error cases
	 */
	result = libvmdk_descriptor_file_get_utf16_parent_filename_size(
	          NULL,
	          &utf16_parent_filename_size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	if( utf16_parent_filename_size_is_set != 0 )
	{
		result = libvmdk_descriptor_file_get_utf16_parent_filename_size(
		          descriptor_file,
		          NULL,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Clean up
	 */
	result = libvmdk_descriptor_file_free(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "descriptor_file",
	 descriptor_file );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( descriptor_file != NULL )
	{
		libvmdk_descriptor_file_free(
		 &descriptor_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_descriptor_file_get_utf16_parent_filename function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_descriptor_file_get_utf16_parent_filename(
     void )
{
	uint16_t utf16_parent_filename[ 512 ];

	libcerror_error_t *error                   = NULL;
	libvmdk_descriptor_file_t *descriptor_file = NULL;
	int result                                 = 0;
	int utf16_parent_filename_is_set           = 0;

	/* Initialize test
	 */
	result = libvmdk_descriptor_file_initialize(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "descriptor_file",
	 descriptor_file );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvmdk_descriptor_file_get_utf16_parent_filename(
	          descriptor_file,
	          utf16_parent_filename,
	          512,
	          &error );

	VMDK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_parent_filename_is_set = result;

	/* Test error cases
	 */
	result = libvmdk_descriptor_file_get_utf16_parent_filename(
	          NULL,
	          utf16_parent_filename,
	          512,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	if( utf16_parent_filename_is_set != 0 )
	{
		result = libvmdk_descriptor_file_get_utf16_parent_filename(
		          descriptor_file,
		          NULL,
		          512,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = libvmdk_descriptor_file_get_utf16_parent_filename(
		          descriptor_file,
		          utf16_parent_filename,
		          0,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = libvmdk_descriptor_file_get_utf16_parent_filename(
		          descriptor_file,
		          utf16_parent_filename,
		          (size_t) SSIZE_MAX + 1,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Clean up
	 */
	result = libvmdk_descriptor_file_free(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "descriptor_file",
	 descriptor_file );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( descriptor_file != NULL )
	{
		libvmdk_descriptor_file_free(
		 &descriptor_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_descriptor_file_read_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_descriptor_file_read_file_io_handle(
     void )
{
	libbfio_handle_t *file_io_handle           = NULL;
	libcdata_array_t *extents_values_array     = NULL;
	libcerror_error_t *error                   = NULL;
	libvmdk_descriptor_file_t *descriptor_file = NULL;
	const char *descriptor_data                = NULL;
	size_t descriptor_data_size                = 0;
	int result                                 = 0;

	/* Initialize test
	 */
	descriptor_data =
		"# Disk DescriptorFile\n"
		"version=1\n"
		"encoding=\"UTF-8\"\n"
		"CID=fffffffe\n"
		"parentCID=ffffffff\n"
		"createType=\"monolithicSparse\"\n"
		"\n"
		"# Extent description\n"
		"RW 2048 SPARSE \"test.vmdk\"\n"
		"\n"
		"# Change Tracking File\n"
		"changeTrackPath=\"test-ctk.vmdk\"\n"
		"\n"
		"# The Disk Data Base\n"
		"#DDB\n"
		"ddb.adapterType = \"ide\"\n"
		"ddb.geometry.cylinders = \"16\"\n"
		"ddb.geometry.heads = \"16\"\n"
		"ddb.geometry.sectors = \"63\"\n"
		"ddb.virtualHWVersion = \"4\"\n";
	descriptor_data_size = narrow_string_length(
	                        descriptor_data );

	result = libvmdk_descriptor_file_initialize(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_initialize(
	          &extents_values_array,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          (uint8_t *) descriptor_data,
	          descriptor_data_size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_open(
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular case
	 */
	result = libvmdk_descriptor_file_read_file_io_handle(
	          descriptor_file,
	          file_io_handle,
	          extents_values_array,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "descriptor_file->disk_type",
	 descriptor_file->disk_type,
	 LIBVMDK_DISK_TYPE_MONOLITHIC_SPARSE );

	VMDK_TEST_ASSERT_EQUAL_UINT64(
	 "descriptor_file->media_size",
	 descriptor_file->media_size,
	 (uint64_t) ( 2048 * 512 ) );

	/* Test error cases
	 */
	result = libvmdk_descriptor_file_read_file_io_handle(
	          NULL,
	          file_io_handle,
	          extents_values_array,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvmdk_descriptor_file_read_file_io_handle(
	          descriptor_file,
	          NULL,
	          extents_values_array,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvmdk_descriptor_file_read_file_io_handle(
	          descriptor_file,
	          file_io_handle,
	          NULL,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test empty file error case
	 */
	libbfio_handle_close(
	 file_io_handle,
	 NULL );
	libbfio_handle_free(
	 &file_io_handle,
	 NULL );

	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          (uint8_t *) descriptor_data,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_open(
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_descriptor_file_read_file_io_handle(
	          descriptor_file,
	          file_io_handle,
	          extents_values_array,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	libbfio_handle_close(
	 file_io_handle,
	 NULL );
	libbfio_handle_free(
	 &file_io_handle,
	 NULL );

	libcdata_array_free(
	 &extents_values_array,
	 (int (*)(intptr_t **, libcerror_error_t **)) &libvmdk_extent_values_free,
	 NULL );

	libvmdk_descriptor_file_free(
	 &descriptor_file,
	 NULL );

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
	if( extents_values_array != NULL )
	{
		libcdata_array_free(
		 &extents_values_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libvmdk_extent_values_free,
		 NULL );
	}
	if( descriptor_file != NULL )
	{
		libvmdk_descriptor_file_free(
		 &descriptor_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_descriptor_file_read_string function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_descriptor_file_read_string(
     void )
{
	char buffer[ 512 ];

	libcdata_array_t *extents_values_array     = NULL;
	libcerror_error_t *error                   = NULL;
	libvmdk_descriptor_file_t *descriptor_file = NULL;
	const char *rich_descriptor                = NULL;
	int result                                 = 0;
	int test_index                             = 0;

	static const char *create_types[ 20 ] = {
		"vmfs",
		"custom",
		"vmfsRaw",
		"vmfsRDM",
		"vmfsRDMP",
		"vmfsThin",
		"fullDevice",
		"vmfsSparse",
		"monolithicFlat",
		"streamOptimized",
		"2GbMaxExtentFlat",
		"monolithicSparse",
		"vmfsPreallocated",
		"vmfsRawDeviceMap",
		"partitionedDevice",
		"2GbMaxExtentSparse",
		"twoGbMaxExtentFlat",
		"twoGbMaxExtentSparse",
		"vmfsEagerZeroedThick",
		"vmfsPassthroughRawDeviceMap"
	};
	static const char *encodings[ 5 ] = {
		"GBK",
		"Big5",
		"UTF-8",
		"Shift_JIS",
		"windows-1252"
	};
	static const char *invalid_descriptors[ 10 ] = {
		"Not a descriptor\n",
		"# Disk DescriptorFile\nCID=nothex\n# Extent description\n",
		"# Disk DescriptorFile\nCID=100000000\n# Extent description\n",
		"# Disk DescriptorFile\nversion=abc\n# Extent description\n",
		"# Disk DescriptorFile\nversion=99999999999999\n# Extent description\n",
		"# Disk DescriptorFile\nencoding=\"INVALID_CP_99999\"\n# Extent description\n",
		"# Disk DescriptorFile\nparentCID=nothex\n# Extent description\n",
		"# Disk DescriptorFile\nparentCID=100000000\n# Extent description\n",
		"# Disk DescriptorFile\n# Extent description\nBAD EXTENT LINE\n",
		"# Disk DescriptorFile\n# Extent description\nRW 1024 FLAT \"a.vmdk\"\n# Change Tracking File\nmalformed_line_without_equals\n"
	};

	/* Test rich descriptor with CRLF, whitespace, parentFileNameHint override,
	 * change tracking file, and disk database
	 */
	rich_descriptor =
		"  # Disk DescriptorFile  \r\n"
		"\r\n"
		"  version = 1  \r\n"
		"encoding=\"UTF-8\"\r\n"
		"CID=12345678\r\n"
		"parentCID=87654321\r\n"
		"createType=\"twoGbMaxExtentSparse\"\r\n"
		"parentFileNameHint=\"old_parent.vmdk\"\r\n"
		"parentFileNameHint=\"parent.vmdk\"\r\n"
		"unknownKey=\"ignored\"\r\n"
		"\r\n"
		"  # Extent description  \r\n"
		"\r\n"
		"  RW 1024 SPARSE \"disk-s001.vmdk\"  \r\n"
		"  NOACCESS 512 ZERO  \r\n"
		"\r\n"
		"  # Change Tracking File  \r\n"
		"\r\n"
		"  changeTrackPath = \"disk-ctk.vmdk\"  \r\n"
		"  otherCtkKey = \"val\"  \r\n"
		"\r\n"
		"  # The Disk Data Base  \r\n"
		"#DDB\r\n"
		"ddb.adapterType = \"lsilogic\"\r\n"
		"ddb.geometry.cylinders = \"10\"\r\n"
		"ddb.geometry.heads = \"16\"\r\n"
		"ddb.geometry.sectors = \"63\"\r\n"
		"ddb.longContentID = \"0123456789abcdef0123456789abcdef\"\r\n"
		"ddb.uuid = \"60 00 C2 9a 12 34 56 78-9a bc de f0 12 34 56 78\"\r\n"
		"ddb.virtualHWVersion = \"7\"\r\n";

	result = libvmdk_descriptor_file_initialize(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_initialize(
	          &extents_values_array,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_descriptor_file_read_string(
	          descriptor_file,
	          rich_descriptor,
	          narrow_string_length(
	           rich_descriptor ) + 1,
	          extents_values_array,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvmdk_descriptor_file_read_string(
	          NULL,
	          rich_descriptor,
	          narrow_string_length(
	           rich_descriptor ) + 1,
	          extents_values_array,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvmdk_descriptor_file_read_string(
	          descriptor_file,
	          NULL,
	          10,
	          extents_values_array,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvmdk_descriptor_file_read_string(
	          descriptor_file,
	          rich_descriptor,
	          0,
	          extents_values_array,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvmdk_descriptor_file_read_string(
	          descriptor_file,
	          rich_descriptor,
	          (size_t) SSIZE_MAX + 1,
	          extents_values_array,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvmdk_descriptor_file_read_string(
	          descriptor_file,
	          rich_descriptor,
	          narrow_string_length(
	           rich_descriptor ) + 1,
	          NULL,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	libcdata_array_free(
	 &extents_values_array,
	 (int (*)(intptr_t **, libcerror_error_t **)) &libvmdk_extent_values_free,
	 NULL );

	libvmdk_descriptor_file_free(
	 &descriptor_file,
	 NULL );

	/* Test all createType values
	 */
	for( test_index = 0;
	     test_index < 20;
	     test_index++ )
	{
		narrow_string_snprintf(
		 buffer,
		 512,
		 "# Disk DescriptorFile\nversion=1\nCID=fffffffe\nparentCID=ffffffff\ncreateType=\"%s\"\n\n# Extent description\nRW 1024 FLAT \"test.vmdk\" 0\n\n# The Disk Data Base\n#DDB\n",
		 create_types[ test_index ] );

		result = libvmdk_descriptor_file_initialize(
		          &descriptor_file,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libcdata_array_initialize(
		          &extents_values_array,
		          0,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libvmdk_descriptor_file_read_string(
		          descriptor_file,
		          buffer,
		          narrow_string_length(
		           buffer ) + 1,
		          extents_values_array,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		VMDK_TEST_ASSERT_NOT_EQUAL_INT(
		 "descriptor_file->disk_type",
		 descriptor_file->disk_type,
		 LIBVMDK_DISK_TYPE_UNDEFINED );

		libcdata_array_free(
		 &extents_values_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libvmdk_extent_values_free,
		 NULL );

		libvmdk_descriptor_file_free(
		 &descriptor_file,
		 NULL );
	}
	/* Test all encoding values
	 */
	for( test_index = 0;
	     test_index < 5;
	     test_index++ )
	{
		narrow_string_snprintf(
		 buffer,
		 512,
		 "# Disk DescriptorFile\nversion=1\nencoding=\"%s\"\nCID=fffffffe\nparentCID=ffffffff\ncreateType=\"monolithicFlat\"\n\n# Extent description\nRW 1024 FLAT \"test.vmdk\" 0\n\n# The Disk Data Base\n#DDB\n",
		 encodings[ test_index ] );

		result = libvmdk_descriptor_file_initialize(
		          &descriptor_file,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libcdata_array_initialize(
		          &extents_values_array,
		          0,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libvmdk_descriptor_file_read_string(
		          descriptor_file,
		          buffer,
		          narrow_string_length(
		           buffer ) + 1,
		          extents_values_array,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VMDK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		libcdata_array_free(
		 &extents_values_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libvmdk_extent_values_free,
		 NULL );

		libvmdk_descriptor_file_free(
		 &descriptor_file,
		 NULL );
	}
	/* Test invalid descriptor strings
	 */
	for( test_index = 0;
	     test_index < 10;
	     test_index++ )
	{
		result = libvmdk_descriptor_file_initialize(
		          &descriptor_file,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libcdata_array_initialize(
		          &extents_values_array,
		          0,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libvmdk_descriptor_file_read_string(
		          descriptor_file,
		          invalid_descriptors[ test_index ],
		          narrow_string_length(
		           invalid_descriptors[ test_index ] ) + 1,
		          extents_values_array,
		          &error );

		VMDK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VMDK_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		libcdata_array_free(
		 &extents_values_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libvmdk_extent_values_free,
		 NULL );

		libvmdk_descriptor_file_free(
		 &descriptor_file,
		 NULL );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( extents_values_array != NULL )
	{
		libcdata_array_free(
		 &extents_values_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libvmdk_extent_values_free,
		 NULL );
	}
	if( descriptor_file != NULL )
	{
		libvmdk_descriptor_file_free(
		 &descriptor_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_descriptor_file_get_disk_type function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_descriptor_file_get_disk_type(
     void )
{
	libcerror_error_t *error                   = NULL;
	libvmdk_descriptor_file_t *descriptor_file = NULL;
	int disk_type                              = 0;
	int result                                 = 0;

	/* Initialize test
	 */
	result = libvmdk_descriptor_file_initialize(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	descriptor_file->disk_type = LIBVMDK_DISK_TYPE_MONOLITHIC_SPARSE;

	/* Test regular cases
	 */
	result = libvmdk_descriptor_file_get_disk_type(
	          descriptor_file,
	          &disk_type,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "disk_type",
	 disk_type,
	 LIBVMDK_DISK_TYPE_MONOLITHIC_SPARSE );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvmdk_descriptor_file_get_disk_type(
	          NULL,
	          &disk_type,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvmdk_descriptor_file_get_disk_type(
	          descriptor_file,
	          NULL,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	libvmdk_descriptor_file_free(
	 &descriptor_file,
	 NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( descriptor_file != NULL )
	{
		libvmdk_descriptor_file_free(
		 &descriptor_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_descriptor_file_get_media_size function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_descriptor_file_get_media_size(
     void )
{
	libcerror_error_t *error                   = NULL;
	libvmdk_descriptor_file_t *descriptor_file = NULL;
	size64_t media_size                        = 0;
	int result                                 = 0;

	/* Initialize test
	 */
	result = libvmdk_descriptor_file_initialize(
	          &descriptor_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	descriptor_file->media_size = 1048576;

	/* Test regular cases
	 */
	result = libvmdk_descriptor_file_get_media_size(
	          descriptor_file,
	          &media_size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_EQUAL_UINT64(
	 "media_size",
	 media_size,
	 (uint64_t) 1048576 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvmdk_descriptor_file_get_media_size(
	          NULL,
	          &media_size,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvmdk_descriptor_file_get_media_size(
	          descriptor_file,
	          NULL,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	libvmdk_descriptor_file_free(
	 &descriptor_file,
	 NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( descriptor_file != NULL )
	{
		libvmdk_descriptor_file_free(
		 &descriptor_file,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc VMDK_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] VMDK_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc VMDK_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] VMDK_TEST_ATTRIBUTE_UNUSED )
#endif
{
	VMDK_TEST_UNREFERENCED_PARAMETER( argc )
	VMDK_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT )

	VMDK_TEST_RUN(
	 "libvmdk_descriptor_file_initialize",
	 vmdk_test_descriptor_file_initialize );

	VMDK_TEST_RUN(
	 "libvmdk_descriptor_file_free",
	 vmdk_test_descriptor_file_free );

	VMDK_TEST_RUN(
	 "libvmdk_descriptor_file_read_file_io_handle",
	 vmdk_test_descriptor_file_read_file_io_handle );

	VMDK_TEST_RUN(
	 "libvmdk_descriptor_file_read_string",
	 vmdk_test_descriptor_file_read_string );

	VMDK_TEST_RUN(
	 "libvmdk_descriptor_file_get_parent_content_identifier",
	 vmdk_test_descriptor_file_get_parent_content_identifier );

	VMDK_TEST_RUN(
	 "libvmdk_descriptor_file_get_utf8_parent_filename_size",
	 vmdk_test_descriptor_file_get_utf8_parent_filename_size );

	VMDK_TEST_RUN(
	 "libvmdk_descriptor_file_get_utf8_parent_filename",
	 vmdk_test_descriptor_file_get_utf8_parent_filename );

	VMDK_TEST_RUN(
	 "libvmdk_descriptor_file_get_utf16_parent_filename_size",
	 vmdk_test_descriptor_file_get_utf16_parent_filename_size );

	VMDK_TEST_RUN(
	 "libvmdk_descriptor_file_get_utf16_parent_filename",
	 vmdk_test_descriptor_file_get_utf16_parent_filename );

	VMDK_TEST_RUN(
	 "libvmdk_descriptor_file_get_disk_type",
	 vmdk_test_descriptor_file_get_disk_type );

	VMDK_TEST_RUN(
	 "libvmdk_descriptor_file_get_media_size",
	 vmdk_test_descriptor_file_get_media_size );

#endif /* defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

