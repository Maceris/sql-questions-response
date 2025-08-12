#include <stdio.h>
#include <stdlib.h>

#include "list.h"

#define DEFAULT_CAPCITY 16

void list_init(PositionList* list) {
	if (list == NULL) {
		return;
	}
	list->data = (size_t*)malloc(DEFAULT_CAPCITY * sizeof(size_t));
	list->size = 0;
	list->capacity = DEFAULT_CAPCITY;
}

/*
** Function: list_grow
**
** Purpose: Grow the storage for a list (doubling capacity).
**
** Arguments: list - Pointer to the list that should be grown
**
** Returns: void
*/
static void list_grow(PositionList* list) {
	if (list == NULL) {
		return;
	}
	size_t new_capacity = list->capacity * 2 * sizeof(size_t);
	size_t* new_data = realloc(list, new_capacity);
	if (new_data == NULL) {
		perror("Failed to resize list");
		exit(EXIT_FAILURE);
	}
	else {
		list->data = new_data;
	}
}

void list_add(PositionList* list, size_t data) {
	if (list == NULL) {
		return;
	}
	if (list->size == list->capacity) {
		list_grow(list);
	}

	list->data[list->size] = data;
	list->size += 1;
}

void list_cleanup(PositionList* list) {
	if (list == NULL) {
		return;
	}
	free(list->data);
	list->data = NULL;
	list->size = 0;
	list->capacity = 0;
}
