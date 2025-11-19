/**
 * @file validator.h
 * @brief Input validation for contacts
 *
 * Provides validation functions for contact data before saving.
 */

#ifndef VALIDATOR_H
#define VALIDATOR_H

#include "contact.h"
#include "../utils/error.h"

/**
 * @brief Validation result
 *
 * Contains validation status and error message if validation failed.
 */
typedef struct {
    bool is_valid;              /**< true if validation passed */
    ErrorCode error_code;       /**< Error code if validation failed */
    char error_message[256];    /**< Human-readable error message */
} ValidationResult;

/**
 * @brief Validates a contact
 *
 * Checks if contact data meets all requirements:
 * - First name and last name are not empty
 * - Email is valid format (if provided)
 * - Phone is valid format (if provided)
 * - All fields are within length limits
 *
 * @param contact Contact to validate
 * @return Validation result with status and error details
 *
 * @example
 * ValidationResult result = validator_validate_contact(contact);
 * if (!result.is_valid) {
 *     error_print("%s", result.error_message);
 *     return result.error_code;
 * }
 */
ValidationResult validator_validate_contact(const Contact* contact);

/**
 * @brief Validates first name
 *
 * Checks if first name is not empty and within length limits.
 *
 * @param first_name First name to validate
 * @return Validation result
 */
ValidationResult validator_validate_first_name(const char* first_name);

/**
 * @brief Validates last name
 *
 * Checks if last name is not empty and within length limits.
 *
 * @param last_name Last name to validate
 * @return Validation result
 */
ValidationResult validator_validate_last_name(const char* last_name);

/**
 * @brief Validates email address
 *
 * Checks if email is in valid format (if not empty).
 * Empty email is considered valid (optional field).
 *
 * @param email Email to validate
 * @return Validation result
 */
ValidationResult validator_validate_email(const char* email);

/**
 * @brief Validates phone number
 *
 * Checks if phone is in valid format (if not empty).
 * Empty phone is considered valid (optional field).
 *
 * @param phone Phone to validate
 * @return Validation result
 */
ValidationResult validator_validate_phone(const char* phone);

/**
 * @brief Creates a success validation result
 *
 * Helper function to create a ValidationResult indicating success.
 *
 * @return ValidationResult with is_valid=true
 */
static inline ValidationResult validator_success(void) {
    ValidationResult result;
    result.is_valid = true;
    result.error_code = ERR_SUCCESS;
    result.error_message[0] = '\0';
    return result;
}

/**
 * @brief Creates a failure validation result
 *
 * Helper function to create a ValidationResult indicating failure.
 *
 * @param code Error code
 * @param message Error message
 * @return ValidationResult with is_valid=false
 */
ValidationResult validator_failure(ErrorCode code, const char* message);

#endif /* VALIDATOR_H */
