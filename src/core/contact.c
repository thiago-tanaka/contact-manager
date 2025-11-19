/**
 * @file contact.c
 * @brief Contact operations implementation
 */

#include "../../include/core/contact.h"
#include "../../include/utils/string_utils.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

Contact* contact_create(void) {
    /* Allocate memory for new contact */
    Contact* contact = (Contact*)calloc(1, sizeof(Contact));

    if (!contact) {
        return NULL;
    }

    /* Initialize fields to defaults */
    contact->id = 0;
    contact->first_name[0] = '\0';
    contact->last_name[0] = '\0';
    contact->email[0] = '\0';
    contact->phone[0] = '\0';
    contact->address[0] = '\0';
    contact->notes[0] = '\0';
    contact->is_favorite = false;
    contact->created_at = time(NULL);
    contact->updated_at = contact->created_at;

    return contact;
}

Contact* contact_create_full(
    const char* first_name,
    const char* last_name,
    const char* email,
    const char* phone,
    const char* address,
    const char* notes,
    bool is_favorite
) {
    /* Create base contact */
    Contact* contact = contact_create();
    if (!contact) {
        return NULL;
    }

    /* Copy provided fields */
    if (first_name) {
        string_safe_copy(contact->first_name, first_name, MAX_FIRST_NAME);
    }
    if (last_name) {
        string_safe_copy(contact->last_name, last_name, MAX_LAST_NAME);
    }
    if (email) {
        string_safe_copy(contact->email, email, MAX_EMAIL);
    }
    if (phone) {
        string_safe_copy(contact->phone, phone, MAX_PHONE);
    }
    if (address) {
        string_safe_copy(contact->address, address, MAX_ADDRESS);
    }
    if (notes) {
        string_safe_copy(contact->notes, notes, MAX_NOTES);
    }

    contact->is_favorite = is_favorite;

    return contact;
}

Contact* contact_duplicate(const Contact* contact) {
    if (!contact) {
        return NULL;
    }

    /* Allocate new contact */
    Contact* copy = (Contact*)malloc(sizeof(Contact));
    if (!copy) {
        return NULL;
    }

    /* Deep copy all fields */
    memcpy(copy, contact, sizeof(Contact));

    return copy;
}

void contact_destroy(Contact* contact) {
    /* Safe to call with NULL */
    if (contact) {
        free(contact);
    }
}

const char* contact_get_full_name(const Contact* contact) {
    /* Static buffer - NOT thread-safe */
    static char full_name[MAX_FIRST_NAME + MAX_LAST_NAME + 2];

    if (!contact) {
        return "";
    }

    /* Format as "FirstName LastName" */
    snprintf(full_name, sizeof(full_name), "%s %s",
             contact->first_name, contact->last_name);

    return full_name;
}

void contact_touch(Contact* contact) {
    if (contact) {
        contact->updated_at = time(NULL);
    }
}

bool contact_matches_query(const Contact* contact, const char* query) {
    if (!contact || !query || *query == '\0') {
        return false;
    }

    /* Search in all text fields (case-insensitive) */
    if (string_contains_ignore_case(contact->first_name, query) ||
        string_contains_ignore_case(contact->last_name, query) ||
        string_contains_ignore_case(contact->email, query) ||
        string_contains_ignore_case(contact->phone, query) ||
        string_contains_ignore_case(contact->address, query) ||
        string_contains_ignore_case(contact->notes, query)) {
        return true;
    }

    return false;
}

void contact_print(const Contact* contact) {
    if (!contact) {
        return;
    }

    char created_buf[64];
    char updated_buf[64];
    string_format_timestamp(contact->created_at, created_buf, sizeof(created_buf));
    string_format_timestamp(contact->updated_at, updated_buf, sizeof(updated_buf));

    printf("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n");
    printf("ID:          %d\n", contact->id);
    printf("Name:        %s %s%s\n",
           contact->first_name,
           contact->last_name,
           contact->is_favorite ? " ⭐" : "");
    printf("Email:       %s\n", contact->email[0] ? contact->email : "(none)");
    printf("Phone:       %s\n", contact->phone[0] ? contact->phone : "(none)");
    printf("Address:     %s\n", contact->address[0] ? contact->address : "(none)");
    if (contact->notes[0]) {
        printf("Notes:       %s\n", contact->notes);
    }
    printf("Created:     %s\n", created_buf);
    printf("Updated:     %s\n", updated_buf);
    printf("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n");
}

void contact_print_compact(const Contact* contact) {
    if (!contact) {
        return;
    }

    /* Print single line: ID | Name | Email | Phone */
    printf("%-4d | %-30s | %-30s | %-15s%s\n",
           contact->id,
           contact_get_full_name(contact),
           contact->email[0] ? contact->email : "-",
           contact->phone[0] ? contact->phone : "-",
           contact->is_favorite ? " ⭐" : "");
}

int contact_compare_by_name(const void* a, const void* b) {
    /* Cast void pointers to Contact pointers */
    const Contact* contact_a = *(const Contact**)a;
    const Contact* contact_b = *(const Contact**)b;

    /* Compare first name first (case-insensitive) */
    int result = string_compare_ignore_case(contact_a->first_name, contact_b->first_name);

    /* If first names are equal, compare last name */
    if (result == 0) {
        result = string_compare_ignore_case(contact_a->last_name, contact_b->last_name);
    }

    return result;
}

int contact_compare_by_email(const void* a, const void* b) {
    const Contact* contact_a = *(const Contact**)a;
    const Contact* contact_b = *(const Contact**)b;

    return string_compare_ignore_case(contact_a->email, contact_b->email);
}

int contact_compare_by_created(const void* a, const void* b) {
    const Contact* contact_a = *(const Contact**)a;
    const Contact* contact_b = *(const Contact**)b;

    /* Return negative if a is older, positive if newer */
    if (contact_a->created_at < contact_b->created_at) {
        return -1;
    } else if (contact_a->created_at > contact_b->created_at) {
        return 1;
    }
    return 0;
}
