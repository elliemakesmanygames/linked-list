# linked-list

Linked list implementation in C alongside an arena allocator implementation. </br>

# How it works

A linked list is instantiated with the create function, which is an abstraction of the linked-list struct.
The most expensive type [T] is provided to statically create a fixed-size pool of nodes of size T, which is the arena allocator.
Each region of data is attributed an index, which is its offset, which replaces the use of tracking pointers across linked lists.
The arena allocator recycles freed nodes using delete for future use. </br>

The current linked list methods as of now are :
> insert inserts a node in front of a node by an offset. O(1).
> delete deletes a node at a given offset and recycles it. O(n).
> some executes a predicate function on each element of a linked list and returns the node index for which a truthy boolean literal was returned. O(n).
> peek views the head node data. O(1).
> destroy frees the allocated heap memory. O(1).

# License
<p align="center">
  This project was made for educational purposes. </br>
  linked-list is released under the <a href="LICENSE.md">Apache-2.0 License</a>.
</p>
