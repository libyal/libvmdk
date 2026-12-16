/*
 * Library grain_table type test program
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
#include "../libvmdk/libvmdk_extent_table.h"
#include "../libvmdk/libvmdk_extent_values.h"
#include "../libvmdk/libvmdk_grain_data.h"
#include "../libvmdk/libvmdk_grain_table.h"
#include "../libvmdk/libvmdk_io_handle.h"
#include "../libvmdk/libvmdk_libfcache.h"

#include "../libvmdk/vmdk_sparse_file_header.h"

#if defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT )

/* Tests the libvmdk_grain_table_initialize function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_grain_table_initialize(
     void )
{
	libcerror_error_t *error           = NULL;
	libvmdk_grain_table_t *grain_table = NULL;
	libvmdk_io_handle_t *io_handle     = NULL;
	int result                         = 0;

#if defined( HAVE_VMDK_TEST_MEMORY )
	int number_of_malloc_fail_tests    = 1;
	int number_of_memset_fail_tests    = 1;
	int test_number                    = 0;
#endif

	/* Initialize test
	 */
	result = libvmdk_io_handle_initialize(
	          &io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvmdk_grain_table_initialize(
	          &grain_table,
	          io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "grain_table",
	 grain_table );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_grain_table_free(
	          &grain_table,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "grain_table",
	 grain_table );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvmdk_grain_table_initialize(
	          NULL,
	          io_handle,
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

	grain_table = (libvmdk_grain_table_t *) 0x12345678UL;

	result = libvmdk_grain_table_initialize(
	          &grain_table,
	          io_handle,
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

	grain_table = NULL;

	result = libvmdk_grain_table_initialize(
	          &grain_table,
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

#if defined( HAVE_VMDK_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libvmdk_grain_table_initialize with malloc failing
		 */
		vmdk_test_malloc_attempts_before_fail = test_number;

		result = libvmdk_grain_table_initialize(
		          &grain_table,
		          io_handle,
		          &error );

		if( vmdk_test_malloc_attempts_before_fail != -1 )
		{
			vmdk_test_malloc_attempts_before_fail = -1;

			if( grain_table != NULL )
			{
				libvmdk_grain_table_free(
				 &grain_table,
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
			 "grain_table",
			 grain_table );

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
		/* Test libvmdk_grain_table_initialize with memset failing
		 */
		vmdk_test_memset_attempts_before_fail = test_number;

		result = libvmdk_grain_table_initialize(
		          &grain_table,
		          io_handle,
		          &error );

		if( vmdk_test_memset_attempts_before_fail != -1 )
		{
			vmdk_test_memset_attempts_before_fail = -1;

			if( grain_table != NULL )
			{
				libvmdk_grain_table_free(
				 &grain_table,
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
			 "grain_table",
			 grain_table );

			VMDK_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_VMDK_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libvmdk_io_handle_free(
	          &io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( grain_table != NULL )
	{
		libvmdk_grain_table_free(
		 &grain_table,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libvmdk_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_grain_table_free function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_grain_table_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libvmdk_grain_table_free(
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

/* Tests libvmdk_grain_table_grain_is_sparse_at_offset and
 * libvmdk_grain_table_get_grain_data_at_offset
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_grain_table_read_operations(
     void )
{
	uint8_t image_data[ 512 * 24 ];

	libbfio_handle_t *file_io_handle       = NULL;
	libbfio_pool_t *file_io_pool           = NULL;
	libcerror_error_t *error               = NULL;
	libfcache_cache_t *grains_cache        = NULL;
	libvmdk_extent_table_t *extent_table   = NULL;
	libvmdk_extent_values_t *extent_values = NULL;
	libvmdk_grain_data_t *grain_data       = NULL;
	libvmdk_grain_table_t *grain_table     = NULL;
	libvmdk_io_handle_t *io_handle         = NULL;
	vmdk_sparse_file_header_t *header      = NULL;
	off64_t grain_data_offset              = 0;
	int result                             = 0;

	/* Build a synthetic 24-sector VMDK sparse image
	 */
	if( memory_set(
	     image_data,
	     0,
	     sizeof( image_data ) ) == NULL )
	{
		goto on_error;
	}
	header = (vmdk_sparse_file_header_t *) image_data;

	if( memory_copy(
	     header->signature,
	     "KDMV",
	     4 ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint32_little_endian(
	 header->version,
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 header->flags,
	 LIBVMDK_FLAG_NEW_LINE_DETECION_VALID | LIBVMDK_FLAG_USE_SECONDARY_GRAIN_DIRECTORY );
	byte_stream_copy_from_uint64_little_endian(
	 header->maximum_data_number_of_sectors,
	 (uint64_t) 64 );
	byte_stream_copy_from_uint64_little_endian(
	 header->grain_number_of_sectors,
	 (uint64_t) 16 );
	byte_stream_copy_from_uint64_little_endian(
	 header->descriptor_sector_number,
	 (uint64_t) 1 );
	byte_stream_copy_from_uint64_little_endian(
	 header->descriptor_number_of_sectors,
	 (uint64_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 header->number_of_grain_table_entries,
	 2 );
	byte_stream_copy_from_uint64_little_endian(
	 header->secondary_grain_directory_sector_number,
	 (uint64_t) 2 );
	byte_stream_copy_from_uint64_little_endian(
	 header->primary_grain_directory_sector_number,
	 (uint64_t) 3 );
	byte_stream_copy_from_uint64_little_endian(
	 header->metadata_number_of_sectors,
	 (uint64_t) 4 );
	header->single_end_of_line_character        = (uint8_t) '\n';
	header->non_end_of_line_character           = (uint8_t) ' ';
	header->first_double_end_of_line_character  = (uint8_t) '\r';
	header->second_double_end_of_line_character = (uint8_t) '\n';

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 512 * 2 ] ),
	 4 );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 512 * 3 ] ),
	 4 );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 512 * 4 ] ),
	 6 );
	if( memory_set(
	     &( image_data[ 512 * 6 ] ),
	     0x5a,
	     16 ) == NULL )
	{
		goto on_error;
	}

	result = libvmdk_io_handle_initialize(
	          &io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->grain_size = 16 * 512;

	result = libvmdk_grain_table_initialize(
	          &grain_table,
	          io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_table_initialize(
	          &extent_table,
	          io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_table_initialize_extents(
	          extent_table,
	          1,
	          LIBVMDK_DISK_TYPE_MONOLITHIC_SPARSE,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_values_initialize(
	          &extent_values,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	extent_values->type = LIBVMDK_EXTENT_TYPE_SPARSE;

	result = libvmdk_extent_table_set_extent_by_extent_values(
	          extent_table,
	          extent_values,
	          0,
	          0,
	          sizeof( image_data ),
	          0,
	          64 * 512,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	          image_data,
	          sizeof( image_data ),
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

	result = libfcache_cache_initialize(
	          &grains_cache,
	          4,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test grain_is_sparse_at_offset: non-sparse grain 0, sparse grain 1, sparse group 1
	 */
	result = libvmdk_grain_table_grain_is_sparse_at_offset(
	          grain_table,
	          0,
	          file_io_pool,
	          extent_table,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libvmdk_grain_table_grain_is_sparse_at_offset(
	          grain_table,
	          1,
	          file_io_pool,
	          extent_table,
	          16 * 512,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_grain_table_grain_is_sparse_at_offset(
	          grain_table,
	          2,
	          file_io_pool,
	          extent_table,
	          32 * 512,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_grain_data_at_offset on non-sparse grain 0
	 */
	result = libvmdk_grain_table_get_grain_data_at_offset(
	          grain_table,
	          0,
	          file_io_pool,
	          extent_table,
	          grains_cache,
	          0,
	          &grain_data,
	          &grain_data_offset,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "grain_data",
	 grain_data );

	VMDK_TEST_ASSERT_EQUAL_UINT8(
	 "grain_data->data[ 0 ]",
	 grain_data->data[ 0 ],
	 (uint8_t) 0x5a );

	/* Test error cases
	 */
	result = libvmdk_grain_table_grain_is_sparse_at_offset(
	          NULL,
	          0,
	          file_io_pool,
	          extent_table,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_grain_table_grain_is_sparse_at_offset(
	          grain_table,
	          0,
	          file_io_pool,
	          NULL,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_grain_table_get_grain_data_at_offset(
	          NULL,
	          0,
	          file_io_pool,
	          extent_table,
	          grains_cache,
	          0,
	          &grain_data,
	          &grain_data_offset,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_grain_table_get_grain_data_at_offset(
	          grain_table,
	          0,
	          file_io_pool,
	          NULL,
	          grains_cache,
	          0,
	          &grain_data,
	          &grain_data_offset,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_grain_table_get_grain_data_at_offset(
	          grain_table,
	          1,
	          file_io_pool,
	          extent_table,
	          grains_cache,
	          16 * 512,
	          &grain_data,
	          &grain_data_offset,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	libfcache_cache_free(
	 &grains_cache,
	 NULL );

	libbfio_pool_free(
	 &file_io_pool,
	 NULL );

	libvmdk_extent_values_free(
	 &extent_values,
	 NULL );

	libvmdk_extent_table_free(
	 &extent_table,
	 NULL );

	libvmdk_grain_table_free(
	 &grain_table,
	 NULL );

	libvmdk_io_handle_free(
	 &io_handle,
	 NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( grains_cache != NULL )
	{
		libfcache_cache_free(
		 &grains_cache,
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
	if( extent_values != NULL )
	{
		libvmdk_extent_values_free(
		 &extent_values,
		 NULL );
	}
	if( extent_table != NULL )
	{
		libvmdk_extent_table_free(
		 &extent_table,
		 NULL );
	}
	if( grain_table != NULL )
	{
		libvmdk_grain_table_free(
		 &grain_table,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libvmdk_io_handle_free(
		 &io_handle,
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
	 "libvmdk_grain_table_initialize",
	 vmdk_test_grain_table_initialize );

	VMDK_TEST_RUN(
	 "libvmdk_grain_table_free",
	 vmdk_test_grain_table_free );

	VMDK_TEST_RUN(
	 "libvmdk_grain_table_read_operations",
	 vmdk_test_grain_table_read_operations );

#endif /* defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

