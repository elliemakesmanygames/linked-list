#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "linked.h"

static void* xcalloc(size_t size, size_t num)
{
  void *p = calloc(num, size);
  if (!p) {
    perror("cannot allocate memory for linked list (xcalloc)");
    exit(EXIT_FAILURE);
  }
  return p;
}

static void xrealloc(linked_list *list)
{
  size_t new_capacity = list->capacity * 2;
  if (new_capacity >= SENTINEL_OFFSET || new_capacity < list->capacity) {
    new_capacity = SENTINEL_OFFSET - 1;
  }
  if (new_capacity == list->capacity) {
    perror("cannot reallocate memory for linked list (xrealloc)");
    exit(EXIT_FAILURE);
  };

  node *new_pool = realloc(list->pool, new_capacity * sizeof(node));
  if (!new_pool) {
    perror("cannot reallocate memory for linked list (xrealloc)");
    exit(EXIT_FAILURE);
  };
  
  size_t added = new_capacity - list->capacity;
  memset(&new_pool[list->capacity], 0, added * sizeof(node));

  list->pool = new_pool;
  list->capacity = new_capacity;
}

linked_list* create(void *data, size_t capacity)
{
  if (!data) return NULL;
  if (capacity == 0 || capacity >= SENTINEL_OFFSET) return NULL;
  
  linked_list *list = xcalloc(1, sizeof(linked_list));
  list->pool = xcalloc(capacity, sizeof(node));

  list->capacity = capacity;
  list->pool[0].data = data;
  list->pool[0].next_offset = SENTINEL_OFFSET;
  list->free_offset = SENTINEL_OFFSET;
  list->head_offset = 0;
  list->bump_offset = 1;
  list->count = 1;
  
  return list;
}

void* peek(linked_list *list)
{
  if (!list || list->count == 0) return NULL;
  return list->pool[list->head_offset].data;
}

void destroy(linked_list *list)
{
  if (!list) return;
  
  free(list->pool);
  list->pool = NULL;
  free(list);
}

bool push(linked_list *list, size_t offset, void *data)
{
  if (!list || !data) return false;
  // If the offset isn't sentinel_offset, and it's in the inactive nodes or free list, return.
  if (offset != SENTINEL_OFFSET && (offset >= list->bump_offset || list->pool[offset].data == NULL)) return false;
  // If no more free nodes or no inactive nodes, realloc.
  if (list->free_offset == SENTINEL_OFFSET && list->bump_offset >= list->capacity) {
    xrealloc(list);
  }

  size_t new_offset; // new offset

  // If there is a new free node { ... } 
  if (list->free_offset != SENTINEL_OFFSET) {
    new_offset = list->free_offset; // new offset is the free offset
    list->free_offset = list->pool[new_offset].next_offset; // you propagate the free offset
  } else {
    new_offset = list->bump_offset++; // new_offset becomes the bump offset
  }

  list->pool[new_offset].data = data;
  if (offset == SENTINEL_OFFSET) {
    list->pool[new_offset].next_offset = list->head_offset;
    list->head_offset = new_offset;  
  } else {
    node* pre_node = &list->pool[offset];
    list->pool[new_offset].next_offset = pre_node->next_offset;
    pre_node->next_offset = new_offset;
  }
  
  list->count++;
  return true;
}

bool pop(linked_list *list, size_t offset)
{
  if (!list) return false;
  // Ignores linked lists with zero nodes or with an offset higher than the count of nodes.
  if (list->count == 0 || offset >= list->bump_offset || list->pool[offset].data == NULL) return false;

  size_t *curr = &list->head_offset;
  while (*curr != SENTINEL_OFFSET)
  {
    if (*curr == offset)
    {      
      *curr = list->pool[offset].next_offset;
      list->pool[offset].data = NULL;
      list->pool[offset].next_offset = list->free_offset;
      list->free_offset = offset;
      list->count--; 
      return true;
    }
    curr = &list->pool[*curr].next_offset;
  }

  return false;
}

size_t some(linked_list *list, bool(*predicate)(size_t, void*))
{
  if (!list || !predicate) return SENTINEL_OFFSET;
  
  size_t curr = list->head_offset;
  while (curr != SENTINEL_OFFSET && curr < list->bump_offset)
  {
    if (list->pool[curr].data != NULL) {
      if (predicate(curr, list->pool[curr].data) == true) return curr;
    }
    curr = list->pool[curr].next_offset;
  }

  return SENTINEL_OFFSET;
}
