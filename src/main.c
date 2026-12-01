// Implement feature where user can choose if linked list expands dynamically or is fixed size.
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

const uint32_t SENTINEL_OFFSET = UINT32_MAX;

typedef struct node
{
  void *data;
  uint32_t next_offset;
} node;

typedef struct linked
{
  node *pool;
  uint32_t head_offset;
  uint32_t capacity;
  uint32_t count;
} linked_list;

static void* xcalloc(size_t num, size_t size)
{
  void *p = calloc(num, size);
  if (!p) { abort(); }
  return p;
}

linked_list* create(void *data, size_t capacity)
{
  if (capacity == 0 || capacity >= SENTINEL_OFFSET) return NULL;
  
  linked_list *list = xcalloc(1, sizeof(linked_list));
  list->pool = xcalloc(capacity, sizeof(node));
  list->capacity = (uint32_t)capacity;
  list->pool[0].data = data;
  list->pool[0].next_offset = SENTINEL_OFFSET;
  list->head_offset = 0;
  list->count = 1;
  return list;
}

void* peek(linked_list *list)
{
  if (list->count == 0) return 0x0;
  return list->pool[list->head_offset].data;
}

void destroy(linked_list *list)
{
  free(list->pool);
  free(list);
}

bool insert(linked_list *list, uint32_t offset, void *data)
{
  uint32_t count = list->count;
  uint32_t capacity = list->capacity;
  node* pre_node = &list->pool[offset];

  if (count >= capacity || offset >= capacity) return false;
    
  list->pool[count].data = data;
  list->pool[count].next_offset = pre_node->next_offset;
  pre_node->next_offset = list->count;
  list->count++;
  return true;
}

void delete(linked_list *list, uint32_t offset)
{
  if (list->count == 0 || offset >= list->count) return;

  uint32_t *curr = &list->head_offset;
  while (*curr != SENTINEL_OFFSET)
  {
    if (*curr == offset) { curr = &list->pool[*curr].next_offset; }

    *curr = list->pool[offset].next_offset;
    list->pool[offset].next_offset = SENTINEL_OFFSET;
    list->pool[offset].data = NULL;
    list->count--;
    return;
  }
}

uint32_t some(linked_list *list, bool(*predicate)(uint32_t, void*))
{
  uint32_t curr = list->head_offset;
  while (curr != SENTINEL_OFFSET)
  {
    if (predicate(curr, list->pool[curr].data) == true) return curr;
    curr = list->pool[curr].next_offset;
  }

  return SENTINEL_OFFSET;
}

int main(void)
{
}
