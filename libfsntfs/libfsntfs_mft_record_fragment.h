/*
 * MFT record fragment functions
 *
 * Copyright (C) 2010-2026, Joachim Metz <joachim.metz@gmail.com>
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

#if !defined( _LIBFSNTFS_MFT_RECORD_FRAGMENT_H )
#define _LIBFSNTFS_MFT_RECORD_FRAGMENT_H

#include <common.h>
#include <types.h>

#include "libfsntfs_libcdata.h"
#include "libfsntfs_libcerror.h"

#if defined( __cplusplus )
extern "C" {
#endif

typedef struct libfsntfs_mft_record_fragment_attribute libfsntfs_mft_record_fragment_attribute_t;
typedef struct libfsntfs_mft_record_fragment libfsntfs_mft_record_fragment_t;

struct libfsntfs_mft_record_fragment_attribute
{
	/* The attribute type
	 */
	uint32_t attribute_type;

	/* The attribute identifier
	 */
	uint16_t identifier;

	/* The data first VCN
	 */
	uint64_t data_first_vcn;

	/* The attribute name
	 */
	uint8_t *name;

	/* The attribute name size
	 */
	uint16_t name_size;

	/* Value to indicate the attribute is present
	 */
	uint8_t is_present;
};

struct libfsntfs_mft_record_fragment
{
	/* The file reference
	 */
	uint64_t file_reference;

	/* The MFT entry index
	 */
	uint64_t mft_entry_index;

	/* The expected attributes array
	 */
	libcdata_array_t *expected_attributes_array;

	/* Value to indicate the fragment is present
	 */
	uint8_t is_present;

	/* Value to indicate the fragment is corrupted
	 */
	uint8_t is_corrupted;

	/* Value to indicate the fragment is the base record
	 */
	uint8_t is_base_record;
};

int libfsntfs_mft_record_fragment_initialize(
     libfsntfs_mft_record_fragment_t **mft_record_fragment,
     uint64_t file_reference,
     uint8_t is_base_record,
     libcerror_error_t **error );

int libfsntfs_mft_record_fragment_free(
     libfsntfs_mft_record_fragment_t **mft_record_fragment,
     libcerror_error_t **error );

int libfsntfs_mft_record_fragment_add_expected_attribute(
     libfsntfs_mft_record_fragment_t *mft_record_fragment,
     uint32_t attribute_type,
     uint16_t identifier,
     uint64_t data_first_vcn,
     const uint8_t *name,
     uint16_t name_size,
     libcerror_error_t **error );

int libfsntfs_mft_record_fragment_check_attributes(
     libfsntfs_mft_record_fragment_t *mft_record_fragment,
     libcdata_array_t *attributes_array,
     libcerror_error_t **error );

int libfsntfs_mft_record_fragment_get_number_of_expected_attributes(
     libfsntfs_mft_record_fragment_t *mft_record_fragment,
     int *number_of_attributes,
     libcerror_error_t **error );

int libfsntfs_mft_record_fragment_get_number_of_missing_attributes(
     libfsntfs_mft_record_fragment_t *mft_record_fragment,
     int *number_of_attributes,
     libcerror_error_t **error );

int libfsntfs_mft_record_fragment_get_missing_attribute_by_index(
     libfsntfs_mft_record_fragment_t *mft_record_fragment,
     int attribute_index,
     libfsntfs_mft_record_fragment_attribute_t **attribute,
     libcerror_error_t **error );

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _LIBFSNTFS_MFT_RECORD_FRAGMENT_H ) */
