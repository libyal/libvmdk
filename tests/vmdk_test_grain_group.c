/*
 * Library grain_group type test program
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
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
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
#include "../libvmdk/libvmdk_grain_group.h"
#include "../libvmdk/libvmdk_libfdata.h"

#if defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT )

/* Tests the libvmdk_grain_group_initialize function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_grain_group_initialize(
     void )
{
	libcerror_error_t *error           = NULL;
	libvmdk_grain_group_t *grain_group = NULL;
	int result                         = 0;

#if defined( HAVE_VMDK_TEST_MEMORY )
	int number_of_malloc_fail_tests    = 1;
	int number_of_memset_fail_tests    = 1;
	int test_number                    = 0;
#endif

	/* Test regular cases
	 */
	result = libvmdk_grain_group_initialize(
	          &grain_group,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "grain_group",
	 grain_group );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_grain_group_free(
	          &grain_group,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "grain_group",
	 grain_group );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvmdk_grain_group_initialize(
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

	grain_group = (libvmdk_grain_group_t *) 0x12345678UL;

	result = libvmdk_grain_group_initialize(
	          &grain_group,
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

	grain_group = NULL;

#if defined( HAVE_VMDK_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libvmdk_grain_group_initialize with malloc failing
		 */
		vmdk_test_malloc_attempts_before_fail = test_number;

		result = libvmdk_grain_group_initialize(
		          &grain_group,
		          &error );

		if( vmdk_test_malloc_attempts_before_fail != -1 )
		{
			vmdk_test_malloc_attempts_before_fail = -1;

			if( grain_group != NULL )
			{
				libvmdk_grain_group_free(
				 &grain_group,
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
			 "grain_group",
			 grain_group );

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
		/* Test libvmdk_grain_group_initialize with memset failing
		 */
		vmdk_test_memset_attempts_before_fail = test_number;

		result = libvmdk_grain_group_initialize(
		          &grain_group,
		          &error );

		if( vmdk_test_memset_attempts_before_fail != -1 )
		{
			vmdk_test_memset_attempts_before_fail = -1;

			if( grain_group != NULL )
			{
				libvmdk_grain_group_free(
				 &grain_group,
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
			 "grain_group",
			 grain_group );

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
	if( grain_group != NULL )
	{
		libvmdk_grain_group_free(
		 &grain_group,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_grain_group_free function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_grain_group_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libvmdk_grain_group_free(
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

/* Tests the libvmdk_grain_group_fill function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_grain_group_fill(
     void )
{
	uint8_t compressed_image[ 512 * 2 ];
	uint8_t grain_group_data[ 8 ];

	libbfio_handle_t *file_io_handle = NULL;
	libbfio_pool_t *file_io_pool     = NULL;
	libcerror_error_t *error         = NULL;
	libfdata_list_t *grains_list     = NULL;
	int result                       = 0;

	/* Build 2 grain table entries: entry 0 -> sector 1, entry 1 -> 0 (sparse)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( grain_group_data[ 0 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( grain_group_data[ 4 ] ),
	 0 );

	/* Build compressed header at sector 1 (offset 512) and sector 0 (offset 0)
	 */
	if( memory_set(
	     compressed_image,
	     0,
	     sizeof( compressed_image ) ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( compressed_image[ 512 + 8 ] ),
	 32 );
	byte_stream_copy_from_uint32_little_endian(
	 &( compressed_image[ 8 ] ),
	 16 );

	/* Initialize pool and list
	 */
	result = libbfio_pool_initialize(
	          &file_io_pool,
	          1,
	          1,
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
	          compressed_image,
	          sizeof( compressed_image ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_set_handle(
	          file_io_pool,
	          0,
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_io_handle = NULL;

	result = libbfio_pool_open(
	          file_io_pool,
	          0,
	          LIBBFIO_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_list_initialize(
	          &grains_list,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test uncompressed fill
	 */
	result = libvmdk_grain_group_fill(
	          grains_list,
	          0,
	          8192,
	          file_io_pool,
	          0,
	          grain_group_data,
	          8,
	          2,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test compressed fill
	 */
	result = libvmdk_grain_group_fill(
	          grains_list,
	          0,
	          8192,
	          file_io_pool,
	          0,
	          grain_group_data,
	          8,
	          2,
	          LIBVMDK_FLAG_HAS_GRAIN_COMPRESSION,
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
	result = libvmdk_grain_group_fill(
	          NULL,
	          0,
	          8192,
	          file_io_pool,
	          0,
	          grain_group_data,
	          8,
	          2,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_grain_group_fill(
	          grains_list,
	          0,
	          0,
	          file_io_pool,
	          0,
	          grain_group_data,
	          8,
	          2,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_grain_group_fill(
	          grains_list,
	          0,
	          8192,
	          file_io_pool,
	          0,
	          NULL,
	          8,
	          2,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_grain_group_fill(
	          grains_list,
	          0,
	          8192,
	          file_io_pool,
	          0,
	          grain_group_data,
	          (size_t) SSIZE_MAX + 1,
	          2,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_grain_group_fill(
	          grains_list,
	          0,
	          8192,
	          file_io_pool,
	          0,
	          grain_group_data,
	          4,
	          2,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test compressed seek failure (NULL pool)
	 */
	result = libvmdk_grain_group_fill(
	          grains_list,
	          0,
	          8192,
	          NULL,
	          0,
	          grain_group_data,
	          8,
	          2,
	          LIBVMDK_FLAG_HAS_GRAIN_COMPRESSION,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test compressed truncated header read (sector 10 is past EOF)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( grain_group_data[ 0 ] ),
	 10 );

	result = libvmdk_grain_group_fill(
	          grains_list,
	          0,
	          8192,
	          file_io_pool,
	          0,
	          grain_group_data,
	          8,
	          1,
	          LIBVMDK_FLAG_HAS_GRAIN_COMPRESSION,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	libfdata_list_free(
	 &grains_list,
	 NULL );

	libbfio_pool_free(
	 &file_io_pool,
	 NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( grains_list != NULL )
	{
		libfdata_list_free(
		 &grains_list,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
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
	 "libvmdk_grain_group_initialize",
	 vmdk_test_grain_group_initialize );

	VMDK_TEST_RUN(
	 "libvmdk_grain_group_free",
	 vmdk_test_grain_group_free );

	VMDK_TEST_RUN(
	 "libvmdk_grain_group_fill",
	 vmdk_test_grain_group_fill );

#endif /* defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

