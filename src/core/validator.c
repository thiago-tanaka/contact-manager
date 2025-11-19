/**
 * @file validator.c
 * @brief Input validation implementation
 */

#include "../../include/core/validator.h"
#include "../../include/utils/string_utils.h"
#include <string.h>
#include <stdio.h>

ValidationResult validator_failure(ErrorCode code, const char* message) {
    ValidationResult result;
    result.is_valid = false;
    result.error_code = code;

    if (message) {
        string_safe_copy(result.error_message, message, sizeof(result.error_message));
    } else {
        result.error_message[0] = '\0';
    }

    return result;
}

ValidationResult validator_validate_first_name(const char* first_name) {
    if (string_is_empty(first_name)) {
        return validator_failure(ERR_VALIDATION, "First name is required");
    }

    if (strlen(first_name) >= MAX_FIRST_NAME) {
        return validator_failure(ERR_VALIDATION, "First name is too long");
    }

    return validator_success();
}

ValidationResult validator_validate_last_name(const char* last_name) {
    if (string_is_empty(last_name)) {
        return validator_failure(ERR_VALIDATION, "Last name is required");
    }

    if (strlen(last_name) >= MAX_LAST_NAME) {
        return validator_failure(ERR_VALIDATION, "Last name is too long");
    }

    return validator_success();
}

ValidationResult validator_validate_email(const char* email) {
    /* Empty email is valid (optional field) */
    if (string_is_empty(email)) {
        return validator_success();
    }

    if (strlen(email) >= MAX_EMAIL) {
        return validator_failure(ERR_VALIDATION, "Email is too long");
    }

    if (!string_validate_email(email)) {
        return validator_failure(ERR_VALIDATION, "Invalid email format");
    }

    return validator_success();
}

ValidationResult validator_validate_phone(const char* phone) {
    /* Empty phone is valid (optional field) */
    if (string_is_empty(phone)) {
        return validator_success();
    }

    if (strlen(phone) >= MAX_PHONE) {
        return validator_failure(ERR_VALIDATION, "Phone number is too long");
    }

    if (!string_validate_phone(phone)) {
        return validator_failure(ERR_VALIDATION, "Invalid phone format");
    }

    return validator_success();
}

ValidationResult validator_validate_contact(const Contact* contact) {
    if (!contact) {
        return validator_failure(ERR_VALIDATION, "Contact is NULL");
    }

    /* Validate first name */
    ValidationResult result = validator_validate_first_name(contact->first_name);
    if (!result.is_valid) {
        return result;
    }

    /* Validate last name */
    result = validator_validate_last_name(contact->last_name);
    if (!result.is_valid) {
        return result;
    }

    /* Validate email if provided */
    result = validator_validate_email(contact->email);
    if (!result.is_valid) {
        return result;
    }

    /* Validate phone if provided */
    result = validator_validate_phone(contact->phone);
    if (!result.is_valid) {
        return result;
    }

    /* Check other field lengths */
    if (strlen(contact->address) >= MAX_ADDRESS) {
        return validator_failure(ERR_VALIDATION, "Address is too long");
    }

    if (strlen(contact->notes) >= MAX_NOTES) {
        return validator_failure(ERR_VALIDATION, "Notes are too long");
    }

    return validator_success();
}
