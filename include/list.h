#ifndef LIST_H
#define LIST_H

#include <stddef.h>

/*
** List of indexes, for tracking positions in a string that need replacements.
*/
typedef struct {
	size_t* data;
	size_t size;
	size_t capacity;
} PositionList;

/*
** Function: list_init
**
** Purpose: Initialize a position list structure for use. Should only be done
** once for a list, and must be called before adding values.
**
** Arguments: list - Pointer to the list that should be initialized
**
** Returns: void
*/
void list_init(PositionList* list);

/*
** Function: list_add
**
** Purpose: Add a value to the list, resizing if necessary.
**
** Arguments: list - Pointer to the list values will be added to
** data - The value to add to the list
**
** Returns: void
*/
void list_add(PositionList* list, size_t data);

/*
** Function: list_cleanup
**
** Purpose: Free up memory allocated by a list. To reuse a list after this, it
** must be initialized again.
**
** Arguments: list - Pointer to the list that should be cleaned up
**
** Returns: void
*/
void list_cleanup(PositionList* list);

#endif