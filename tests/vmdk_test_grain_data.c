/*
 * Library grain_data type test program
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
#include "../libvmdk/libvmdk_grain_data.h"
#include "../libvmdk/libvmdk_io_handle.h"
#include "../libvmdk/libvmdk_libfcache.h"
#include "../libvmdk/libvmdk_libfdata.h"

#if defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT )

/* 12-byte compressed grain header (offset=2, size=27) + 27-byte zlib stream for 16 'A' bytes
 */
uint8_t vmdk_test_grain_data_compressed[ 39 ] = {
	0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1b, 0x00, 0x00, 0x00,
	0x78, 0x01, 0x01, 0x10, 0x00, 0xef, 0xff,
	0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41,
	0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41,
	0x22, 0x98, 0x04, 0x11 };

/* 12-byte compressed grain header with compressed_data_size = 0
 */
uint8_t vmdk_test_grain_data_compressed_zero_size[ 12 ] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

/* 12-byte compressed grain header with corrupt zlib stream
 */
uint8_t vmdk_test_grain_data_compressed_corrupt[ 20 ] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff };

/* Uncompressed 16-byte grain payload
 */
uint8_t vmdk_test_grain_data_uncompressed[ 16 ] = {
	0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
	0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10 };

/* Helper to open a single-entry memory range file IO pool
 * Returns 1 if successful or -1 on error
 */
int vmdk_test_grain_data_open_file_io_pool(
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

/* Tests the libvmdk_grain_data_initialize function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_grain_data_initialize(
     void )
{
	libcerror_error_t *error         = NULL;
	libvmdk_grain_data_t *grain_data = NULL;
	int result                       = 0;

#if defined( HAVE_VMDK_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 2;
	int number_of_memset_fail_tests  = 1;
	int test_number                  = 0;
#endif

	/* Test regular cases
	 */
	result = libvmdk_grain_data_initialize(
	          &grain_data,
	          64,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "grain_data",
	 grain_data );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvmdk_grain_data_free(
	          &grain_data,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "grain_data",
	 grain_data );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvmdk_grain_data_initialize(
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

	grain_data = (libvmdk_grain_data_t *) 0x12345678UL;

	result = libvmdk_grain_data_initialize(
	          &grain_data,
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

	grain_data = NULL;

	result = libvmdk_grain_data_initialize(
	          &grain_data,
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

	result = libvmdk_grain_data_initialize(
	          &grain_data,
	          (size_t) MEMORY_MAXIMUM_ALLOCATION_SIZE + 1,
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
		/* Test libvmdk_grain_data_initialize with malloc failing
		 */
		vmdk_test_malloc_attempts_before_fail = test_number;

		result = libvmdk_grain_data_initialize(
		          &grain_data,
		          64,
		          &error );

		if( vmdk_test_malloc_attempts_before_fail != -1 )
		{
			vmdk_test_malloc_attempts_before_fail = -1;

			if( grain_data != NULL )
			{
				libvmdk_grain_data_free(
				 &grain_data,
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
			 "grain_data",
			 grain_data );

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
		/* Test libvmdk_grain_data_initialize with memset failing
		 */
		vmdk_test_memset_attempts_before_fail = test_number;

		result = libvmdk_grain_data_initialize(
		          &grain_data,
		          64,
		          &error );

		if( vmdk_test_memset_attempts_before_fail != -1 )
		{
			vmdk_test_memset_attempts_before_fail = -1;

			if( grain_data != NULL )
			{
				libvmdk_grain_data_free(
				 &grain_data,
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
			 "grain_data",
			 grain_data );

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
	if( grain_data != NULL )
	{
		libvmdk_grain_data_free(
		 &grain_data,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvmdk_grain_data_free function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_grain_data_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libvmdk_grain_data_free(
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

/* Tests the libvmdk_grain_data_read_compressed_header function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_grain_data_read_compressed_header(
     void )
{
	libbfio_pool_t *file_io_pool     = NULL;
	libcerror_error_t *error         = NULL;
	libvmdk_grain_data_t *grain_data = NULL;
	libvmdk_io_handle_t *io_handle   = NULL;
	ssize_t read_count               = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = libvmdk_io_handle_initialize(
	          &io_handle,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->grain_size = 16;

	result = libvmdk_grain_data_initialize(
	          &grain_data,
	          16,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = vmdk_test_grain_data_open_file_io_pool(
	          &file_io_pool,
	          vmdk_test_grain_data_compressed,
	          39,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case
	 */
	read_count = libvmdk_grain_data_read_compressed_header(
	              grain_data,
	              io_handle,
	              file_io_pool,
	              0,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 12 );

	VMDK_TEST_ASSERT_EQUAL_INT64(
	 "grain_data->uncompressed_data_offset",
	 (int64_t) grain_data->uncompressed_data_offset,
	 (int64_t) 32 );

	VMDK_TEST_ASSERT_EQUAL_UINT32(
	 "grain_data->compressed_data_size",
	 grain_data->compressed_data_size,
	 (uint32_t) 27 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	read_count = libvmdk_grain_data_read_compressed_header(
	              NULL,
	              io_handle,
	              file_io_pool,
	              0,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libvmdk_grain_data_read_compressed_header(
	              grain_data,
	              NULL,
	              file_io_pool,
	              0,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libvmdk_grain_data_read_compressed_header(
	              grain_data,
	              io_handle,
	              NULL,
	              0,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test truncated compressed header
	 */
	libbfio_pool_free(
	 &file_io_pool,
	 NULL );

	result = vmdk_test_grain_data_open_file_io_pool(
	          &file_io_pool,
	          vmdk_test_grain_data_compressed,
	          4,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libvmdk_grain_data_read_compressed_header(
	              grain_data,
	              io_handle,
	              file_io_pool,
	              0,
	              &error );

	VMDK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	libbfio_pool_free(
	 &file_io_pool,
	 NULL );

	libvmdk_grain_data_free(
	 &grain_data,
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
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( grain_data != NULL )
	{
		libvmdk_grain_data_free(
		 &grain_data,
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

/* Tests the libvmdk_grain_data_read_element_data function
 * Returns 1 if successful or 0 if not
 */
int vmdk_test_grain_data_read_element_data(
     void )
{
	libbfio_pool_t *file_io_pool       = NULL;
	libcerror_error_t *error           = NULL;
	libfcache_cache_t *cache           = NULL;
	libfdata_list_t *grains_list       = NULL;
	libvmdk_grain_data_t *grain_data   = NULL;
	libvmdk_io_handle_t *io_handle     = NULL;
	int element_index                  = 0;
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

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->grain_size = 16;

	result = libfcache_cache_initialize(
	          &cache,
	          4,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test uncompressed grain via libfdata_list
	 */
	result = vmdk_test_grain_data_open_file_io_pool(
	          &file_io_pool,
	          vmdk_test_grain_data_uncompressed,
	          16,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_list_initialize(
	          &grains_list,
	          (intptr_t *) io_handle,
	          NULL,
	          NULL,
	          (int (*)(intptr_t *, intptr_t *, libfdata_list_element_t *, libfdata_cache_t *, int, off64_t, size64_t, uint32_t, uint8_t, libcerror_error_t **)) &libvmdk_grain_data_read_element_data,
	          NULL,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_list_append_element(
	          grains_list,
	          &element_index,
	          0,
	          0,
	          16,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_list_get_element_value_by_index(
	          grains_list,
	          (intptr_t *) file_io_pool,
	          (libfdata_cache_t *) cache,
	          0,
	          (intptr_t **) &grain_data,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VMDK_TEST_ASSERT_IS_NOT_NULL(
	 "grain_data",
	 grain_data );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "memory_compare",
	 memory_compare(
	  grain_data->data,
	  vmdk_test_grain_data_uncompressed,
	  16 ),
	 0 );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	libfdata_list_free(
	 &grains_list,
	 NULL );

	libbfio_pool_free(
	 &file_io_pool,
	 NULL );

	/* Test compressed grain via libfdata_list
	 */
	result = vmdk_test_grain_data_open_file_io_pool(
	          &file_io_pool,
	          vmdk_test_grain_data_compressed,
	          39,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_list_initialize(
	          &grains_list,
	          (intptr_t *) io_handle,
	          NULL,
	          NULL,
	          (int (*)(intptr_t *, intptr_t *, libfdata_list_element_t *, libfdata_cache_t *, int, off64_t, size64_t, uint32_t, uint8_t, libcerror_error_t **)) &libvmdk_grain_data_read_element_data,
	          NULL,
	          0,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_list_append_element(
	          grains_list,
	          &element_index,
	          0,
	          0,
	          39,
	          LIBVMDK_RANGE_FLAG_IS_COMPRESSED,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	grain_data = NULL;

	result = libfdata_list_get_element_value_by_index(
	          grains_list,
	          (intptr_t *) file_io_pool,
	          (libfdata_cache_t *) cache,
	          0,
	          (intptr_t **) &grain_data,
	          0,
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
	 (uint8_t) 'A' );

	VMDK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	libfdata_list_free(
	 &grains_list,
	 NULL );

	/* Test error cases directly
	 */
	result = libvmdk_grain_data_read_element_data(
	          NULL,
	          file_io_pool,
	          NULL,
	          (libfdata_cache_t *) cache,
	          0,
	          0,
	          16,
	          0,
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

	result = libvmdk_grain_data_read_element_data(
	          io_handle,
	          file_io_pool,
	          NULL,
	          (libfdata_cache_t *) cache,
	          0,
	          0,
	          0,
	          0,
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

	result = libvmdk_grain_data_read_element_data(
	          io_handle,
	          file_io_pool,
	          NULL,
	          (libfdata_cache_t *) cache,
	          0,
	          0,
	          (size64_t) SSIZE_MAX + 1,
	          0,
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

	result = libvmdk_grain_data_read_element_data(
	          io_handle,
	          file_io_pool,
	          NULL,
	          (libfdata_cache_t *) cache,
	          0,
	          0,
	          16,
	          LIBVMDK_RANGE_FLAG_IS_SPARSE,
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

	result = libvmdk_grain_data_read_element_data(
	          io_handle,
	          NULL,
	          NULL,
	          (libfdata_cache_t *) cache,
	          0,
	          0,
	          16,
	          0,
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

	/* Test uncompressed with NULL element (set_element_value fails)
	 */
	result = libvmdk_grain_data_read_element_data(
	          io_handle,
	          file_io_pool,
	          NULL,
	          (libfdata_cache_t *) cache,
	          0,
	          0,
	          16,
	          0,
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

	/* Test uncompressed truncated read
	 */
	result = libvmdk_grain_data_read_element_data(
	          io_handle,
	          file_io_pool,
	          NULL,
	          (libfdata_cache_t *) cache,
	          0,
	          32,
	          16,
	          0,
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

	/* Test compressed with grain_size exceeding SSIZE_MAX
	 */
	io_handle->grain_size = (size64_t) SSIZE_MAX + 1;

	result = libvmdk_grain_data_read_element_data(
	          io_handle,
	          file_io_pool,
	          NULL,
	          (libfdata_cache_t *) cache,
	          0,
	          0,
	          39,
	          LIBVMDK_RANGE_FLAG_IS_COMPRESSED,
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

	/* Test compressed with grain_size == 0 (initialize fails)
	 */
	io_handle->grain_size = 0;

	result = libvmdk_grain_data_read_element_data(
	          io_handle,
	          file_io_pool,
	          NULL,
	          (libfdata_cache_t *) cache,
	          0,
	          0,
	          39,
	          LIBVMDK_RANGE_FLAG_IS_COMPRESSED,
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

	io_handle->grain_size = 16;

	/* Test compressed truncated header
	 */
	result = libvmdk_grain_data_read_element_data(
	          io_handle,
	          file_io_pool,
	          NULL,
	          (libfdata_cache_t *) cache,
	          0,
	          35,
	          16,
	          LIBVMDK_RANGE_FLAG_IS_COMPRESSED,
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

	libbfio_pool_free(
	 &file_io_pool,
	 NULL );

	/* Test compressed with compressed_data_size == 0
	 */
	result = vmdk_test_grain_data_open_file_io_pool(
	          &file_io_pool,
	          vmdk_test_grain_data_compressed_zero_size,
	          12,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_grain_data_read_element_data(
	          io_handle,
	          file_io_pool,
	          NULL,
	          (libfdata_cache_t *) cache,
	          0,
	          0,
	          12,
	          LIBVMDK_RANGE_FLAG_IS_COMPRESSED,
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

	libbfio_pool_free(
	 &file_io_pool,
	 NULL );

	/* Test compressed with truncated compressed payload
	 */
	result = vmdk_test_grain_data_open_file_io_pool(
	          &file_io_pool,
	          vmdk_test_grain_data_compressed,
	          16,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_grain_data_read_element_data(
	          io_handle,
	          file_io_pool,
	          NULL,
	          (libfdata_cache_t *) cache,
	          0,
	          0,
	          16,
	          LIBVMDK_RANGE_FLAG_IS_COMPRESSED,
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

	libbfio_pool_free(
	 &file_io_pool,
	 NULL );

	/* Test compressed with corrupt zlib stream
	 */
	result = vmdk_test_grain_data_open_file_io_pool(
	          &file_io_pool,
	          vmdk_test_grain_data_compressed_corrupt,
	          20,
	          &error );

	VMDK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvmdk_grain_data_read_element_data(
	          io_handle,
	          file_io_pool,
	          NULL,
	          (libfdata_cache_t *) cache,
	          0,
	          0,
	          20,
	          LIBVMDK_RANGE_FLAG_IS_COMPRESSED,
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

	/* Clean up
	 */
	libbfio_pool_free(
	 &file_io_pool,
	 NULL );

	libfcache_cache_free(
	 &cache,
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
	if( grains_list != NULL )
	{
		libfdata_list_free(
		 &grains_list,
		 NULL );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( cache != NULL )
	{
		libfcache_cache_free(
		 &cache,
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
	 "libvmdk_grain_data_initialize",
	 vmdk_test_grain_data_initialize );

	VMDK_TEST_RUN(
	 "libvmdk_grain_data_free",
	 vmdk_test_grain_data_free );

	VMDK_TEST_RUN(
	 "libvmdk_grain_data_read_compressed_header",
	 vmdk_test_grain_data_read_compressed_header );

	VMDK_TEST_RUN(
	 "libvmdk_grain_data_read_element_data",
	 vmdk_test_grain_data_read_element_data );

#endif /* defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBVMDK_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
