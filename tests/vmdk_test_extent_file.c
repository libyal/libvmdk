/*
 * Library extent_file type test program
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
#include "../libvmdk/libvmdk_extent_file.h"
#include "../libvmdk/libvmdk_io_handle.h"
#include "../libvmdk/libvmdk_libfdata.h"

#include "../libvmdk/cowd_sparse_file_header.h"
#include "../libvmdk/vmdk_sparse_file_header.h"

#if defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT )

/* Tests the libvmdk_extent_file_initialize function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_file_initialize(
     void )
{
	libcerror_error_t *error           = NULL;
	libvmdk_extent_file_t *extent_file = NULL;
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
	result = libvmdk_extent_file_initialize(
	          &extent_file,
	          io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "extent_file",
	 extent_file );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_extent_file_free(
	          &extent_file,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "extent_file",
	 extent_file );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvmdk_extent_file_initialize(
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

	extent_file = (libvmdk_extent_file_t *) 0x12345678UL;

	result = libvmdk_extent_file_initialize(
	          &extent_file,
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

	extent_file = NULL;

	result = libvmdk_extent_file_initialize(
	          &extent_file,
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
		/* Test libvmdk_extent_file_initialize with malloc failing
		 */
		vmdk_test_malloc_attempts_before_fail = test_number;

		result = libvmdk_extent_file_initialize(
		          &extent_file,
		          io_handle,
		          &error );

		if( vmdk_test_malloc_attempts_before_fail != -1 )
		{
			vmdk_test_malloc_attempts_before_fail = -1;

			if( extent_file != NULL )
			{
				libvmdk_extent_file_free(
				 &extent_file,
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
			 "extent_file",
			 extent_file );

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
		/* Test libvmdk_extent_file_initialize with memset failing
		 */
		vmdk_test_memset_attempts_before_fail = test_number;

		result = libvmdk_extent_file_initialize(
		          &extent_file,
		          io_handle,
		          &error );

		if( vmdk_test_memset_attempts_before_fail != -1 )
		{
			vmdk_test_memset_attempts_before_fail = -1;

			if( extent_file != NULL )
			{
				libvmdk_extent_file_free(
				 &extent_file,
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
			 "extent_file",
			 extent_file );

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
	if( extent_file != NULL )
	{
		libvmdk_extent_file_free(
		 &extent_file,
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

/* Tests the libvmdk_extent_file_free function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_file_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libvmdk_extent_file_free(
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

/* Helper to initialize a valid VMDK sparse file header in a 512-byte buffer
 */
void vmdk_test_extent_file_build_vmdk_header(
      uint8_t *header_data )
{
	vmdk_sparse_file_header_t *header = (vmdk_sparse_file_header_t *) header_data;

	if( memory_set(
	     header_data,
	     0,
	     sizeof( vmdk_sparse_file_header_t ) ) == NULL )
	{
		return;
	}
	if( memory_copy(
	     header->signature,
	     "KDMV",
	     4 ) == NULL )
	{
		return;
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
	byte_stream_copy_from_uint16_little_endian(
	 header->compression_method,
	 LIBVMDK_COMPRESSION_METHOD_NONE );
}

/* Helper to initialize a valid COWD sparse file header in a 2048-byte buffer
 */
void vmdk_test_extent_file_build_cowd_header(
      uint8_t *header_data )
{
	cowd_sparse_file_header_t *header = (cowd_sparse_file_header_t *) header_data;

	if( memory_set(
	     header_data,
	     0,
	     sizeof( cowd_sparse_file_header_t ) ) == NULL )
	{
		return;
	}
	if( memory_copy(
	     header->signature,
	     "COWD",
	     4 ) == NULL )
	{
		return;
	}
	byte_stream_copy_from_uint32_little_endian(
	 header->version,
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 header->flags,
	 0 );
	byte_stream_copy_from_uint32_little_endian(
	 header->maximum_data_number_of_sectors,
	 128 );
	byte_stream_copy_from_uint32_little_endian(
	 header->grain_number_of_sectors,
	 16 );
	byte_stream_copy_from_uint32_little_endian(
	 header->primary_grain_directory_sector_number,
	 4 );
	byte_stream_copy_from_uint32_little_endian(
	 header->number_of_grain_directory_entries,
	 1 );
}

/* Helper to open a single-entry memory range file IO pool
 * Returns 1 if successful or -1 on error
 */
int vmdk_test_extent_file_open_file_io_pool(
     libbfio_pool_t **file_io_pool,
     uint8_t *data,
     size_t data_size,
     libcerror_error_t **error )
{
	libbfio_handle_t *file_io_handle = NULL;
	int entry_index                  = 0;

	if( libbfio_pool_initialize(
	     file_io_pool,
	     1,
	     1,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libbfio_memory_range_initialize(
	     &file_io_handle,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libbfio_memory_range_set(
	     file_io_handle,
	     data,
	     data_size,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libbfio_pool_set_handle(
	     *file_io_pool,
	     entry_index,
	     file_io_handle,
	     LIBBFIO_OPEN_READ,
	     error ) != 1 )
	{
		goto on_error;
	}
	file_io_handle = NULL;

	if( libbfio_pool_open(
	     *file_io_pool,
	     entry_index,
	     LIBBFIO_OPEN_READ,
	     error ) != 1 )
	{
		goto on_error;
	}
	return( 1 );

on_error:
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( *file_io_pool != NULL )
	{
		libbfio_pool_free(
		 file_io_pool,
		 NULL );
	}
	return( -1 );
}

/* Tests the libvmdk_extent_file_check_for_empty_block function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_file_check_for_empty_block(
     void )
{
	uint8_t data[ 64 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test uniform small and large (aligned and unaligned) blocks
	 */
	if( memory_set(
	     data,
	     0,
	     64 ) == NULL )
	{
		goto on_error;
	}

	result = libvmdk_extent_file_check_for_empty_block(
	          data,
	          8,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_extent_file_check_for_empty_block(
	          data,
	          64,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_file_check_for_empty_block(
	          &( data[ 1 ] ),
	          63,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test non-uniform small block
	 */
	data[ 4 ] = 0x55;

	result = libvmdk_extent_file_check_for_empty_block(
	          data,
	          8,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test non-uniform unaligned prefix
	 */
	result = libvmdk_extent_file_check_for_empty_block(
	          &( data[ 1 ] ),
	          63,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	data[ 4 ] = 0;

	/* Test non-uniform aligned body
	 */
	data[ 32 ] = 0xaa;

	result = libvmdk_extent_file_check_for_empty_block(
	          data,
	          64,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	data[ 32 ] = 0;

	/* Test non-uniform tail
	 */
	data[ 62 ] = 0xbb;

	result = libvmdk_extent_file_check_for_empty_block(
	          data,
	          63,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libvmdk_extent_file_check_for_empty_block(
	          NULL,
	          64,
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

	result = libvmdk_extent_file_check_for_empty_block(
	          data,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvmdk_extent_file_read_file_header_data function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_file_read_file_header_data(
     void )
{
	uint8_t cowd_header_data[ sizeof( cowd_sparse_file_header_t ) ];
	uint8_t vmdk_header_data[ sizeof( vmdk_sparse_file_header_t ) ];

	libcerror_error_t *error           = NULL;
	libvmdk_extent_file_t *extent_file = NULL;
	libvmdk_io_handle_t *io_handle     = NULL;
	vmdk_sparse_file_header_t *header  = NULL;
	int result                         = 0;

	/* Initialize test
	 */
	result = libvmdk_io_handle_initialize(
	          &io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_file_initialize(
	          &extent_file,
	          io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test valid VMDK sparse header
	 */
	vmdk_test_extent_file_build_vmdk_header(
	 vmdk_header_data );

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          vmdk_header_data,
	          sizeof( vmdk_sparse_file_header_t ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	VMDK_TEST_ASSERT_EQUAL_UINT8(
	 "extent_file->file_type",
	 extent_file->file_type,
	 LIBVMDK_FILE_TYPE_VMDK_SPARSE_DATA );

	/* Test valid compressed VMDK sparse header with primary GD offset = -1
	 */
	header = (vmdk_sparse_file_header_t *) vmdk_header_data;

	byte_stream_copy_from_uint64_little_endian(
	 header->primary_grain_directory_sector_number,
	 (uint64_t) -1 );
	byte_stream_copy_from_uint16_little_endian(
	 header->compression_method,
	 LIBVMDK_COMPRESSION_METHOD_DEFLATE );

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          vmdk_header_data,
	          sizeof( vmdk_sparse_file_header_t ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test valid COWD sparse header
	 */
	vmdk_test_extent_file_build_cowd_header(
	 cowd_header_data );

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          cowd_header_data,
	          sizeof( cowd_sparse_file_header_t ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	VMDK_TEST_ASSERT_EQUAL_UINT8(
	 "extent_file->file_type",
	 extent_file->file_type,
	 LIBVMDK_FILE_TYPE_COWD_SPARSE_DATA );

	/* Test error cases: invalid arguments
	 */
	result = libvmdk_extent_file_read_file_header_data(
	          NULL,
	          vmdk_header_data,
	          sizeof( vmdk_sparse_file_header_t ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          NULL,
	          sizeof( vmdk_sparse_file_header_t ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          vmdk_header_data,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test COWD / VMDK too small and unsupported signature
	 */
	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          cowd_header_data,
	          16,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          vmdk_header_data,
	          16,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	vmdk_header_data[ 0 ] = 'X';

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          vmdk_header_data,
	          sizeof( vmdk_sparse_file_header_t ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test invalid grain sizes, gt_entries, EOL bytes, compression, offsets
	 */
	vmdk_test_extent_file_build_vmdk_header(
	 vmdk_header_data );
	byte_stream_copy_from_uint64_little_endian(
	 header->grain_number_of_sectors,
	 (uint64_t) 0 );

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          vmdk_header_data,
	          sizeof( vmdk_sparse_file_header_t ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	vmdk_test_extent_file_build_vmdk_header(
	 vmdk_header_data );
	byte_stream_copy_from_uint64_little_endian(
	 header->grain_number_of_sectors,
	 (uint64_t) 8 );

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          vmdk_header_data,
	          sizeof( vmdk_sparse_file_header_t ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	vmdk_test_extent_file_build_vmdk_header(
	 vmdk_header_data );
	byte_stream_copy_from_uint64_little_endian(
	 header->grain_number_of_sectors,
	 (uint64_t) 12 );

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          vmdk_header_data,
	          sizeof( vmdk_sparse_file_header_t ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	vmdk_test_extent_file_build_vmdk_header(
	 vmdk_header_data );
	byte_stream_copy_from_uint32_little_endian(
	 header->number_of_grain_table_entries,
	 0 );

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          vmdk_header_data,
	          sizeof( vmdk_sparse_file_header_t ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	vmdk_test_extent_file_build_vmdk_header(
	 vmdk_header_data );
	header->single_end_of_line_character = 'X';

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          vmdk_header_data,
	          sizeof( vmdk_sparse_file_header_t ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	vmdk_test_extent_file_build_vmdk_header(
	 vmdk_header_data );
	header->non_end_of_line_character = 'X';

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          vmdk_header_data,
	          sizeof( vmdk_sparse_file_header_t ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	vmdk_test_extent_file_build_vmdk_header(
	 vmdk_header_data );
	header->first_double_end_of_line_character = 'X';

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          vmdk_header_data,
	          sizeof( vmdk_sparse_file_header_t ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	vmdk_test_extent_file_build_vmdk_header(
	 vmdk_header_data );
	header->second_double_end_of_line_character = 'X';

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          vmdk_header_data,
	          sizeof( vmdk_sparse_file_header_t ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	vmdk_test_extent_file_build_vmdk_header(
	 vmdk_header_data );
	byte_stream_copy_from_uint16_little_endian(
	 header->compression_method,
	 99 );

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          vmdk_header_data,
	          sizeof( vmdk_sparse_file_header_t ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	vmdk_test_extent_file_build_vmdk_header(
	 vmdk_header_data );
	byte_stream_copy_from_uint64_little_endian(
	 header->primary_grain_directory_sector_number,
	 (uint64_t) -1 );

	result = libvmdk_extent_file_read_file_header_data(
	          extent_file,
	          vmdk_header_data,
	          sizeof( vmdk_sparse_file_header_t ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	libvmdk_extent_file_free(
	 &extent_file,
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
	if( extent_file != NULL )
	{
		libvmdk_extent_file_free(
		 &extent_file,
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

/* Tests reading file header, descriptor, grain directories, grain groups, and segments
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_extent_file_read_sparse_image(
     void )
{
	uint8_t descriptor_buffer[ 512 ];
	uint8_t image_data[ 512 * 24 ];
	uint8_t segment_buffer[ 16 ];

	libbfio_handle_t *file_io_handle   = NULL;
	libbfio_pool_t *file_io_pool       = NULL;
	libcerror_error_t *error           = NULL;
	libfdata_list_t *grains_list       = NULL;
	libvmdk_extent_file_t *extent_file = NULL;
	libvmdk_io_handle_t *io_handle     = NULL;
	off64_t grain_group_data_offset    = 0;
	off64_t seek_offset                = 0;
	ssize_t read_count                 = 0;
	int grain_group_index              = 0;
	int result                         = 0;

	/* Build a synthetic 24-sector VMDK sparse image:
	 * sector 0: VMDK sparse header (64 sectors max, 16-sector grain, 2 GT entries -> 2 GD entries)
	 * sector 1: embedded descriptor
	 * sector 2: secondary GD (entry 0 -> sector 4, entry 1 -> 0 sparse)
	 * sector 3: primary GD   (entry 0 -> sector 4, entry 1 -> 0 sparse)
	 * sector 4: grain table  (grain 0 -> sector 6, grain 1 -> 0 sparse)
	 * sector 6..21: grain 0 data (16 sectors = 8192 bytes)
	 */
	if( memory_set(
	     image_data,
	     0,
	     sizeof( image_data ) ) == NULL )
	{
		goto on_error;
	}
	vmdk_test_extent_file_build_vmdk_header(
	 image_data );

	if( memory_copy(
	     &( image_data[ 512 ] ),
	     "# Disk DescriptorFile\n",
	     22 ) == NULL )
	{
		goto on_error;
	}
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
	     0x42,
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

	result = libvmdk_extent_file_initialize(
	          &extent_file,
	          io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test read_file_header_file_io_handle and read_descriptor_data_file_io_handle
	 */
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

	result = libbfio_handle_open(
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_file_read_file_header_file_io_handle(
	          extent_file,
	          file_io_handle,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_extent_file_read_descriptor_data_file_io_handle(
	          extent_file,
	          file_io_handle,
	          descriptor_buffer,
	          512,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Error cases for read_file_header_file_io_handle & read_descriptor_data
	 */
	result = libvmdk_extent_file_read_file_header_file_io_handle(
	          NULL,
	          file_io_handle,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_file_read_descriptor_data_file_io_handle(
	          NULL,
	          file_io_handle,
	          descriptor_buffer,
	          512,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_file_read_descriptor_data_file_io_handle(
	          extent_file,
	          file_io_handle,
	          NULL,
	          512,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_file_read_descriptor_data_file_io_handle(
	          extent_file,
	          file_io_handle,
	          descriptor_buffer,
	          16,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	libbfio_handle_close(
	 file_io_handle,
	 NULL );
	libbfio_handle_free(
	 &file_io_handle,
	 NULL );

	/* Test pool-based functions: read_file_header, read_grain_directories,
	 * grain_group_is_sparse_at_offset, get_grain_group_at_offset,
	 * seek_segment_offset, read_segment_data
	 */
	result = vmdk_test_extent_file_open_file_io_pool(
	          &file_io_pool,
	          image_data,
	          sizeof( image_data ),
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_file_read_file_header(
	          extent_file,
	          file_io_pool,
	          0,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_file_read_grain_directories(
	          extent_file,
	          file_io_pool,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Group 0 (offset 0) is non-sparse, Group 1 (offset 2*16*512 = 16384) is sparse
	 */
	result = libvmdk_extent_file_grain_group_is_sparse_at_offset(
	          extent_file,
	          0,
	          &grain_group_index,
	          &grain_group_data_offset,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libvmdk_extent_file_grain_group_is_sparse_at_offset(
	          extent_file,
	          16384,
	          &grain_group_index,
	          &grain_group_data_offset,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_extent_file_get_grain_group_at_offset(
	          extent_file,
	          file_io_pool,
	          0,
	          &grain_group_index,
	          &grain_group_data_offset,
	          &grains_list,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "grains_list",
	 grains_list );

	/* Test seek_segment_offset & read_segment_data
	 */
	seek_offset = libvmdk_extent_file_seek_segment_offset(
	               NULL,
	               file_io_pool,
	               0,
	               0,
	               512 * 6,
	               &error );

	VMDK_TEST_ASSERT_EQUAL_INT64(
	 "seek_offset",
	 seek_offset,
	 (int64_t) ( 512 * 6 ) );

	read_count = libvmdk_extent_file_read_segment_data(
	              NULL,
	              file_io_pool,
	              0,
	              0,
	              segment_buffer,
	              16,
	              0,
	              0,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	VMDK_TEST_ASSERT_EQUAL_UINT8(
	 "segment_buffer[ 0 ]",
	 segment_buffer[ 0 ],
	 (uint8_t) 0x42 );

	/* Error cases for pool-based functions
	 */
	result = libvmdk_extent_file_read_file_header(
	          NULL,
	          file_io_pool,
	          0,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_file_read_grain_directories(
	          NULL,
	          file_io_pool,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_file_read_grain_directory(
	          NULL,
	          file_io_pool,
	          0,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_file_read_backup_grain_directory(
	          NULL,
	          file_io_pool,
	          0,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_file_grain_group_is_sparse_at_offset(
	          NULL,
	          0,
	          &grain_group_index,
	          &grain_group_data_offset,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvmdk_extent_file_get_grain_group_at_offset(
	          NULL,
	          file_io_pool,
	          0,
	          &grain_group_index,
	          &grain_group_data_offset,
	          &grains_list,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	seek_offset = libvmdk_extent_file_seek_segment_offset(
	               NULL,
	               NULL,
	               0,
	               0,
	               0,
	               &error );

	VMDK_TEST_ASSERT_EQUAL_INT64(
	 "seek_offset",
	 seek_offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libvmdk_extent_file_read_segment_data(
	              NULL,
	              NULL,
	              0,
	              0,
	              segment_buffer,
	              16,
	              0,
	              0,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	libbfio_pool_free(
	 &file_io_pool,
	 NULL );

	libvmdk_extent_file_free(
	 &extent_file,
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
	if( extent_file != NULL )
	{
		libvmdk_extent_file_free(
		 &extent_file,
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
	 "libvmdk_extent_file_initialize",
	 vmdk_test_extent_file_initialize );

	VMDK_TEST_RUN(
	 "libvmdk_extent_file_free",
	 vmdk_test_extent_file_free );

	VMDK_TEST_RUN(
	 "libvmdk_extent_file_check_for_empty_block",
	 vmdk_test_extent_file_check_for_empty_block );

	VMDK_TEST_RUN(
	 "libvmdk_extent_file_read_file_header_data",
	 vmdk_test_extent_file_read_file_header_data );

	VMDK_TEST_RUN(
	 "libvmdk_extent_file_read_sparse_image",
	 vmdk_test_extent_file_read_sparse_image );

#endif /* defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

