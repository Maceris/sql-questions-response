#ifndef DBMS_H
#define DBMS_H

typedef enum DBMSName {
	DBMS1,
	DBMS2,
	DBMS3,
} DBMSName;

extern const char* const DBMS1_SUBSTRING;
extern const char* const DBMS2_SUBSTRING;
extern const char* const DBMS3_SUBSTRING;

/*
** Function: substring_lookup
**
** Purpose: Fetch the name of the substring function for the specified
** database.
**
** Arguments: dbms_name - DBMS enum value for the DB to look up
**
** Returns: A null-terminated C-String containing the substring function name,
** or NULL if an invalid DBMS name is provided.
*/
const char* substring_lookup(DBMSName dbms_name);

/*
** Function: string_replace
**
** Purpose: Replace all instances of the substring function in the provided
** input with one appropriate for the target database.
** This will always return a new string (if not NULL), even if no transform is
** required. The caller is responsible for owning the allocated memory.
**
** Arguments: input - Source query, as a null-terminated C-String
** source_dbms - Source database type, specifying the format of the input
** target_dbms - Target database type, determining the output format
**
** Returns: A null-terminated C-String containing the translated query, or
** NULL if NULL input or invalid database name(s) are provided.
*/
char* string_replace(const char* input, DBMSName source_dbms,
	DBMSName target_dbms);

#endif