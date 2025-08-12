#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "dbms.h"
#include "list.h"

const char* const DBMS1_SUBSTRING = "SUBSTR";
const char* const DBMS2_SUBSTRING = "SUBSTRING";
const char* const DBMS3_SUBSTRING = "SBSTR";

const char* substring_lookup(DBMSName dbms_name) {
	switch (dbms_name) {
	case DBMS1:
		return DBMS1_SUBSTRING;
	case DBMS2:
		return DBMS2_SUBSTRING;
	case DBMS3:
		return DBMS3_SUBSTRING;
	default:
		return NULL;
	}
}

/*
** Function: can_start_identifier
**
** Purpose: Check if a char is valid as the start of an identifier in SQL.
**
** Arguments: character - Pointer to the character to check.
**
** Returns: true if the char can be the first character in a SQL identifier,
** false if null or invalid.
*/
static bool can_start_identifier(const char* character) {
	if (character == NULL) {
		return false;
	}
	return (*character >= 'a' && *character <= 'z')
		|| (*character >= 'A' && *character <= 'Z')
		|| (*character == '_');
}

/*
** Function: can_continue_identifier
**
** Purpose: Check if a char is valid after the first character of an
** identifier in SQL.
**
** Arguments: character - Pointer to the character to check.
**
** Returns: true if the char can be a character in a SQL identifier,
** false if null or invalid.
*/
static bool can_continue_identifier(const char* character) {
	if (character == NULL) {
		return false;
	}
	return can_start_identifier(character) 
		|| (*character >= '0' && *character <= '9');
}

/*
** Function: mark_positions
**
** Purpose: Go through the input to find all the locations we need to replace
** a string, and store those positions in the position list. Only considers
** whole-word matches.
**
** Arguments: input - String to look over
** to_replace - String we are looking for
** to_replace_length - Length of to_replace
** positions - Pointer to the list where results are stored
**
** Returns: void
*/
static void mark_positions(const char* input, const char* to_replace,
	const size_t to_replace_length, PositionList* positions) 
{
	bool inside_word = false;

	for (size_t i = 0; input[i] != '\0'; ++i) {
		if (!inside_word) {
			if (input[i] == to_replace[0]) {
				// Check for the rest of the match
				int result = strncmp(input + i, to_replace, to_replace_length);
				if (result == 0) {
					// It was a full match, so this won't skip past a \0
					const char* following_char = input + i + to_replace_length;

					if (!can_continue_identifier(following_char)) {
						// It was the whole word
						list_add(positions, i);
					}
					else {
						inside_word = true;
					}
					i += to_replace_length;
					continue;
				}
			}
			if (can_start_identifier(input + i)) {
				inside_word = true;
			}
		}
		else {
			if (!can_continue_identifier(input + i)) {
				inside_word = false;
			}
		}
	}
}

char* string_replace(const char* input, DBMSName source_dbms,
	DBMSName target_dbms)
{
	if (input == NULL) {
		return NULL;
	}

	int replacement_count = 0;
	const char* to_replace = substring_lookup(source_dbms);
	const char* replacement = substring_lookup(target_dbms);
	if (to_replace == NULL || replacement == NULL) {
		return NULL;
	}

	const size_t to_replace_length = strlen(to_replace);
	const size_t replacement_length = strlen(replacement);

	// Find and replace are the same thing.
	bool skip_replacement = source_dbms == target_dbms;

	PositionList positions = { 0, 0, 0 };
	list_init(&positions);

	const size_t input_length = strlen(input);
	
	if (!skip_replacement) {
		mark_positions(input, to_replace, to_replace_length, &positions);
	}

	char* result;
	if (positions.size == 0) {
		// That is easy, there is nothing to replace
		result = (char*) malloc(input_length + 1);
		memccpy(result, input, '\0', input_length);
		result[input_length] = '\0';
	}
	else {
		int word_difference = ((long long)replacement_length) - to_replace_length;
		int total_difference = word_difference * positions.size;
		size_t new_length = input_length + total_difference;
		result = (char*) malloc(new_length + 1);
		result[new_length] = '\0';

		size_t write_pos = 0;
		size_t read_pos = 0;

		for (size_t match_index = 0; match_index < positions.size; ++match_index) {
			const size_t match_pos = positions.data[match_index];
			
			if (match_pos > 0) {
				// Everything before the match, after the start / last match
				size_t before_match = match_pos - read_pos;
				memcpy(result + write_pos, input + read_pos, before_match);
				write_pos += before_match;
				read_pos += before_match;
			}

			// And now the actual match
			memcpy(result + write_pos, replacement, replacement_length);
			write_pos += replacement_length;
			read_pos += to_replace_length;
		}

		// Everything after final match
		if (read_pos < input_length) {
			size_t before_match = input_length - read_pos;
			memcpy(result + write_pos, input + read_pos, before_match);
		}
	}


	list_cleanup(&positions);
	return result;
}