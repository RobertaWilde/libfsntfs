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

#include <common.h>
#include <memory.h>
#include <types.h>

#include "libfsntfs_libcdata.h"
#include "libfsntfs_libcerror.h"
#include "libfsntfs_mft_attribute.h"
#include "libfsntfs_mft_record_fragment.h"
#include "libfsntfs_unused.h"

/* Frees an MFT record fragment attribute
 * Returns 1 if successful or -1 on error
 */
int libfsntfs_mft_record_fragment_attribute_free(
     libfsntfs_mft_record_fragment_attribute_t **attribute,
     libcerror_error_t **error )
{
	static char *function = "libfsntfs_mft_record_fragment_attribute_free";

	if( attribute == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid MFT record fragment attribute.",
		 function );

		return( -1 );
	}
	if( *attribute != NULL )
	{
		if( ( *attribute )->name != NULL )
		{
			memory_free(
			 ( *attribute )->name );
		}
		memory_free(
		 *attribute );

		*attribute = NULL;
	}
	return( 1 );
}

/* Creates an MFT record fragment
 * Make sure the value mft_record_fragment is referencing, is set to NULL
 * Returns 1 if successful or -1 on error
 */
int libfsntfs_mft_record_fragment_initialize(
     libfsntfs_mft_record_fragment_t **mft_record_fragment,
     uint64_t file_reference,
     uint8_t is_base_record,
     libcerror_error_t **error )
{
	static char *function = "libfsntfs_mft_record_fragment_initialize";

	if( mft_record_fragment == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid MFT record fragment.",
		 function );

		return( -1 );
	}
	if( *mft_record_fragment != NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_VALUE_ALREADY_SET,
		 "%s: invalid MFT record fragment value already set.",
		 function );

		return( -1 );
	}
	*mft_record_fragment = memory_allocate_structure(
	                        libfsntfs_mft_record_fragment_t );

	if( *mft_record_fragment == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_INSUFFICIENT,
		 "%s: unable to create MFT record fragment.",
		 function );

		goto on_error;
	}
	if( memory_set(
	     *mft_record_fragment,
	     0,
	     sizeof( libfsntfs_mft_record_fragment_t ) ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_SET_FAILED,
		 "%s: unable to clear MFT record fragment.",
		 function );

		goto on_error;
	}
	if( libcdata_array_initialize(
	     &( ( *mft_record_fragment )->expected_attributes_array ),
	     0,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to create expected attributes array.",
		 function );

		goto on_error;
	}
	( *mft_record_fragment )->file_reference = file_reference;
	( *mft_record_fragment )->mft_entry_index = file_reference & 0xffffffffffffUL;
	( *mft_record_fragment )->is_base_record  = is_base_record;

	return( 1 );

on_error:
	if( *mft_record_fragment != NULL )
	{
		memory_free(
		 *mft_record_fragment );

		*mft_record_fragment = NULL;
	}
	return( -1 );
}

/* Frees an MFT record fragment
 * Returns 1 if successful or -1 on error
 */
int libfsntfs_mft_record_fragment_free(
     libfsntfs_mft_record_fragment_t **mft_record_fragment,
     libcerror_error_t **error )
{
	static char *function = "libfsntfs_mft_record_fragment_free";
	int result            = 1;

	if( mft_record_fragment == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid MFT record fragment.",
		 function );

		return( -1 );
	}
	if( *mft_record_fragment != NULL )
	{
		if( ( *mft_record_fragment )->expected_attributes_array != NULL )
		{
			if( libcdata_array_free(
			     &( ( *mft_record_fragment )->expected_attributes_array ),
			     (int (*)(intptr_t **, libcerror_error_t **)) &libfsntfs_mft_record_fragment_attribute_free,
			     error ) != 1 )
			{
				libcerror_error_set(
				 error,
				 LIBCERROR_ERROR_DOMAIN_RUNTIME,
				 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
				 "%s: unable to free expected attributes array.",
				 function );

				result = -1;
			}
		}
		memory_free(
		 *mft_record_fragment );

		*mft_record_fragment = NULL;
	}
	return( result );
}

/* Adds an expected attribute to the MFT record fragment
 * Returns 1 if successful, 0 if the attribute was already present or -1 on error
 */
int libfsntfs_mft_record_fragment_add_expected_attribute(
     libfsntfs_mft_record_fragment_t *mft_record_fragment,
     uint32_t attribute_type,
     uint16_t identifier,
     uint64_t data_first_vcn,
     const uint8_t *name,
     uint16_t name_size,
     libcerror_error_t **error )
{
	libfsntfs_mft_record_fragment_attribute_t *attribute = NULL;
	libfsntfs_mft_record_fragment_attribute_t *existing  = NULL;
	static char *function                                = "libfsntfs_mft_record_fragment_add_expected_attribute";
	int attribute_index                                  = 0;
	int entry_index                                      = 0;
	int number_of_attributes                             = 0;

	if( mft_record_fragment == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid MFT record fragment.",
		 function );

		return( -1 );
	}
	if( ( name_size > 0 )
	 && ( name == NULL ) )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid name.",
		 function );

		return( -1 );
	}
	if( libcdata_array_get_number_of_entries(
	     mft_record_fragment->expected_attributes_array,
	     &number_of_attributes,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
		 "%s: unable to retrieve number of expected attributes.",
		 function );

		return( -1 );
	}
	for( attribute_index = 0;
	     attribute_index < number_of_attributes;
	     attribute_index++ )
	{
		if( libcdata_array_get_entry_by_index(
		     mft_record_fragment->expected_attributes_array,
		     attribute_index,
		     (intptr_t **) &existing,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
			 "%s: unable to retrieve expected attribute: %d.",
			 function,
			 attribute_index );

			return( -1 );
		}
		if( ( existing != NULL )
		 && ( existing->attribute_type == attribute_type )
		 && ( existing->identifier == identifier )
		 && ( existing->data_first_vcn == data_first_vcn )
		 && ( existing->name_size == name_size ) )
		{
			if( name_size == 0 )
			{
				return( 0 );
			}
			if( memory_compare(
			     existing->name,
			     name,
			     name_size ) == 0 )
			{
				return( 0 );
			}
		}
	}
	attribute = memory_allocate_structure(
	             libfsntfs_mft_record_fragment_attribute_t );

	if( attribute == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_INSUFFICIENT,
		 "%s: unable to create MFT record fragment attribute.",
		 function );

		goto on_error;
	}
	if( memory_set(
	     attribute,
	     0,
	     sizeof( libfsntfs_mft_record_fragment_attribute_t ) ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_SET_FAILED,
		 "%s: unable to clear MFT record fragment attribute.",
		 function );

		goto on_error;
	}
	attribute->attribute_type = attribute_type;
	attribute->identifier     = identifier;
	attribute->data_first_vcn = data_first_vcn;

	if( name_size > 0 )
	{
		attribute->name = (uint8_t *) memory_allocate(
		                              sizeof( uint8_t ) * (size_t) name_size );

		if( attribute->name == NULL )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_MEMORY,
			 LIBCERROR_MEMORY_ERROR_INSUFFICIENT,
			 "%s: unable to create attribute name.",
			 function );

			goto on_error;
		}
		if( memory_copy(
		     attribute->name,
		     name,
		     name_size ) == NULL )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_MEMORY,
			 LIBCERROR_MEMORY_ERROR_COPY_FAILED,
			 "%s: unable to copy attribute name.",
			 function );

			goto on_error;
		}
		attribute->name_size = name_size;
	}
	if( libcdata_array_append_entry(
	     mft_record_fragment->expected_attributes_array,
	     &entry_index,
	     (intptr_t *) attribute,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_APPEND_FAILED,
		 "%s: unable to append expected attribute.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( attribute != NULL )
	{
		libfsntfs_mft_record_fragment_attribute_free(
		 &attribute,
		 NULL );
	}
	return( -1 );
}

/* Checks if an attribute matches an expected attribute
 * Returns 1 if the attribute matches, 0 if not or -1 on error
 */
int libfsntfs_mft_record_fragment_attribute_matches_mft_attribute(
     libfsntfs_mft_record_fragment_attribute_t *attribute,
     libfsntfs_mft_attribute_t *mft_attribute,
     libcerror_error_t **error )
{
	static char *function = "libfsntfs_mft_record_fragment_attribute_matches_mft_attribute";

	if( attribute == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid MFT record fragment attribute.",
		 function );

		return( -1 );
	}
	if( mft_attribute == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_VALUE_MISSING,
		 "%s: invalid MFT attribute.",
		 function );

		return( -1 );
	}
	if( ( attribute->attribute_type != mft_attribute->type )
	 || ( attribute->identifier != mft_attribute->identifier )
	 || ( attribute->data_first_vcn != mft_attribute->data_first_vcn ) )
	{
		return( 0 );
	}
	if( attribute->name_size != mft_attribute->name_size )
	{
		return( 0 );
	}
	if( attribute->name_size == 0 )
	{
		return( 1 );
	}
	if( memory_compare(
	     attribute->name,
	     mft_attribute->name,
	     attribute->name_size ) != 0 )
	{
		return( 0 );
	}
	return( 1 );
}

/* Checks the expected attributes against the attributes array
 * Returns 1 if successful or -1 on error
 */
int libfsntfs_mft_record_fragment_check_attributes(
     libfsntfs_mft_record_fragment_t *mft_record_fragment,
     libcdata_array_t *attributes_array,
     libcerror_error_t **error )
{
	libfsntfs_mft_attribute_t *mft_attribute = NULL;
	libfsntfs_mft_record_fragment_attribute_t *attribute = NULL;
	static char *function = "libfsntfs_mft_record_fragment_check_attributes";
	int attribute_index   = 0;
	int mft_attribute_index = 0;
	int number_of_attributes = 0;
	int number_of_mft_attributes = 0;
	int result = 0;

	if( mft_record_fragment == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid MFT record fragment.",
		 function );

		return( -1 );
	}
	if( attributes_array == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid attributes array.",
		 function );

		return( -1 );
	}
	if( libcdata_array_get_number_of_entries(
	     mft_record_fragment->expected_attributes_array,
	     &number_of_attributes,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
		 "%s: unable to retrieve number of expected attributes.",
		 function );

		return( -1 );
	}
	if( libcdata_array_get_number_of_entries(
	     attributes_array,
	     &number_of_mft_attributes,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
		 "%s: unable to retrieve number of MFT attributes.",
		 function );

		return( -1 );
	}
	for( attribute_index = 0;
	     attribute_index < number_of_attributes;
	     attribute_index++ )
	{
		if( libcdata_array_get_entry_by_index(
		     mft_record_fragment->expected_attributes_array,
		     attribute_index,
		     (intptr_t **) &attribute,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
			 "%s: unable to retrieve expected attribute: %d.",
			 function,
			 attribute_index );

			return( -1 );
		}
		attribute->is_present = 0;

		for( mft_attribute_index = 0;
		     mft_attribute_index < number_of_mft_attributes;
		     mft_attribute_index++ )
		{
			if( libcdata_array_get_entry_by_index(
			     attributes_array,
			     mft_attribute_index,
			     (intptr_t **) &mft_attribute,
			     error ) != 1 )
			{
				libcerror_error_set(
				 error,
				 LIBCERROR_ERROR_DOMAIN_RUNTIME,
				 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
				 "%s: unable to retrieve MFT attribute: %d.",
				 function,
				 mft_attribute_index );

				return( -1 );
			}
			result = libfsntfs_mft_record_fragment_attribute_matches_mft_attribute(
			          attribute,
			          mft_attribute,
			          error );

			if( result == -1 )
			{
				libcerror_error_set(
				 error,
				 LIBCERROR_ERROR_DOMAIN_RUNTIME,
				 LIBCERROR_RUNTIME_ERROR_GENERIC,
				 "%s: unable to compare expected and MFT attribute.",
				 function );

				return( -1 );
			}
			else if( result != 0 )
			{
				attribute->is_present = 1;

				break;
			}
		}
	}
	return( 1 );
}

/* Retrieves the number of expected attributes
 * Returns 1 if successful or -1 on error
 */
int libfsntfs_mft_record_fragment_get_number_of_expected_attributes(
     libfsntfs_mft_record_fragment_t *mft_record_fragment,
     int *number_of_attributes,
     libcerror_error_t **error )
{
	static char *function = "libfsntfs_mft_record_fragment_get_number_of_expected_attributes";

	if( mft_record_fragment == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid MFT record fragment.",
		 function );

		return( -1 );
	}
	if( number_of_attributes == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid number of attributes.",
		 function );

		return( -1 );
	}
	if( libcdata_array_get_number_of_entries(
	     mft_record_fragment->expected_attributes_array,
	     number_of_attributes,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
		 "%s: unable to retrieve number of expected attributes.",
		 function );

		return( -1 );
	}
	return( 1 );
}

/* Retrieves the number of missing attributes
 * Returns 1 if successful or -1 on error
 */
int libfsntfs_mft_record_fragment_get_number_of_missing_attributes(
     libfsntfs_mft_record_fragment_t *mft_record_fragment,
     int *number_of_attributes,
     libcerror_error_t **error )
{
	libfsntfs_mft_record_fragment_attribute_t *attribute = NULL;
	static char *function = "libfsntfs_mft_record_fragment_get_number_of_missing_attributes";
	int attribute_index   = 0;
	int number_of_expected_attributes = 0;

	if( mft_record_fragment == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid MFT record fragment.",
		 function );

		return( -1 );
	}
	if( number_of_attributes == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid number of attributes.",
		 function );

		return( -1 );
	}
	if( libcdata_array_get_number_of_entries(
	     mft_record_fragment->expected_attributes_array,
	     &number_of_expected_attributes,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
		 "%s: unable to retrieve number of expected attributes.",
		 function );

		return( -1 );
	}
	*number_of_attributes = 0;

	for( attribute_index = 0;
	     attribute_index < number_of_expected_attributes;
	     attribute_index++ )
	{
		if( libcdata_array_get_entry_by_index(
		     mft_record_fragment->expected_attributes_array,
		     attribute_index,
		     (intptr_t **) &attribute,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
			 "%s: unable to retrieve expected attribute: %d.",
			 function,
			 attribute_index );

			return( -1 );
		}
		if( attribute->is_present == 0 )
		{
			*number_of_attributes += 1;
		}
	}
	return( 1 );
}

/* Retrieves a specific missing attribute
 * Returns 1 if successful or -1 on error
 */
int libfsntfs_mft_record_fragment_get_missing_attribute_by_index(
     libfsntfs_mft_record_fragment_t *mft_record_fragment,
     int attribute_index,
     libfsntfs_mft_record_fragment_attribute_t **attribute,
     libcerror_error_t **error )
{
	libfsntfs_mft_record_fragment_attribute_t *safe_attribute = NULL;
	static char *function = "libfsntfs_mft_record_fragment_get_missing_attribute_by_index";
	int attribute_iterator = 0;
	int missing_attribute_index = 0;
	int number_of_expected_attributes = 0;

	if( mft_record_fragment == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid MFT record fragment.",
		 function );

		return( -1 );
	}
	if( attribute == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid attribute.",
		 function );

		return( -1 );
	}
	if( attribute_index < 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_OUT_OF_BOUNDS,
		 "%s: invalid attribute index value out of bounds.",
		 function );

		return( -1 );
	}
	if( libcdata_array_get_number_of_entries(
	     mft_record_fragment->expected_attributes_array,
	     &number_of_expected_attributes,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
		 "%s: unable to retrieve number of expected attributes.",
		 function );

		return( -1 );
	}
	for( attribute_iterator = 0;
	     attribute_iterator < number_of_expected_attributes;
	     attribute_iterator++ )
	{
		if( libcdata_array_get_entry_by_index(
		     mft_record_fragment->expected_attributes_array,
		     attribute_iterator,
		     (intptr_t **) &safe_attribute,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
			 "%s: unable to retrieve expected attribute: %d.",
			 function,
			 attribute_iterator );

			return( -1 );
		}
		if( safe_attribute->is_present == 0 )
		{
			if( missing_attribute_index == attribute_index )
			{
				*attribute = safe_attribute;

				return( 1 );
			}
			missing_attribute_index += 1;
		}
	}
	return( 0 );
}
