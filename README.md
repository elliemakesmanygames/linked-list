# linked-list

Linked list implementation in C alongside an arena allocator implementation.
This system provides errors and aborts the program upon major errors (memory allocation).

# How it works

A linked list is instantiated with the create function, which is an abstraction of the linked-list struct.
The most expensive type [T] is provided to statically create a fixed-size pool of nodes of size T, which is the arena allocator.
Each region of data is attributed an index, which is its offset, which replaces the use of tracking pointers across linked lists.

There are three types of nodes : active, free and inactive. An **active** node is any node that has an offset within the arena and contains non-NULL data. If there are no available active nodes, the program attempts to find a **free** node. A **free** node is any node that was recycled, meaning it used to be an active node but got popped. It has a data value of NULL. It is in a special list called a free list. Finally, if there are no available active nodes and no available free nodes, the program attempts to find an **inactive** node. An **inactive** node is a node that is beyond a certain index, referred to as bump_index, that consist of completely unused nodes in the arena.

# Structures
```c
typedef struct node
{
  void *data; // void pointer to data.
  size_t next_offset; // the offset of the next pointer.
} node;
```

```c
typedef struct linked
{
  node *pool; // pool of nodes.
  size_t head_offset; // offset of the active head node.
  size_t free_offset; // offset of the free node.
  size_t bump_offset; // offset of the inactive head node.
  size_t capacity; // capacity of the linked list, dynamically sized.
  size_t count; // count of active nodes.
} linked_list;
```

# Methods
The current linked list methods as of now are create, push, pop, peek, some, destroy.

## create
```c
linked_list* create(void* data, size_t capacity);
```

**Can error during allocation**
Creates a new linked list with a head node of type data. The given capacity is the amount of nodes to allocate (with calloc).
Rejects if the void pointer is NULL or if capacity is zero or over (2^32)-1.

## push
```c
bool push(linked_list* list, size_t offset, void* data);
```

**Can error during reallocation**
Pushes a new node in the linked list at a given offset with a specific piece of data.
Reallocates if no more nodes are available.
Rejects if list or data pointers are NULL, offset is over (2^32)-1, or if the node at the offset is free or inactive.

## pop
```c
bool pop(linked_list* list, size_t offset);
```

Pops a node off the linked list at a given offset position.
Rejects if the list pointer is NULL, list is empty, or if the node at the offset is a free or inactive node.

## peek
```c
void* peek(linked_list* list);
```

Views the data of the head node.
Returns NULL if list pointer is NULL or if the list or if the list is empty.

## some
```c
size_t some(linked_list* list, bool(*predicate)(size_t, void*));
```

Executes a predicate function on every active node. If the function returns true, it returns the offset of the given node.
Rejects if list or predicate pointers are NULL.

## destroy
```c
void destroy(linked_list* list);
```

Destroys the linked list and frees the node pool and the linked list struct.
Rejects if list pointer is NULL.

# License
<p align="center">
  This project was made for educational purposes. </br>
  linked-list is released under the <a href="LICENSE.md">Apache-2.0 License</a>.
</p>
