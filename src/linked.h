#ifndef LINKED_H
#define LINKED_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#define SENTINEL_OFFSET (size_t)UINT32_MAX

typedef struct node
{
  void *data; // void pointer to data.
  size_t next_offset; // the offset of the next pointer.
} node;

typedef struct linked
{
  node *pool; // pool of nodes.
  size_t head_offset; // offset of the active head node.
  size_t free_offset; // offset of the free node.
  size_t bump_offset; // offset of the inactive head node.
  size_t capacity; // capacity of the linked list, dynamically sized.
  size_t count; // count of active nodes.
} linked_list;

linked_list* create(void* data, size_t capacity);
bool push(linked_list* list, size_t offset, void* data);
bool pop(linked_list* list, size_t offset);
void destroy(linked_list* list);
void* peek(linked_list* list);
size_t some(linked_list* list, bool(*predicate)(size_t, void*));

#endif
