/*
 * In this file, you will write the structures and functions needed to
 * implement a priority queue.  Feel free to implement any helper functions
 * you need in this file to implement a priority queue.  Make sure to add your
 * name and @oregonstate.edu email address below:
 *
 * Name: I-Cheng Chen
 * Email: chenic@oregonstate.edu
 */

#include <stdlib.h>

#include "pq.h"
#include "dynarray.h"

/*
 * This is the structure that represents a priority queue.  You must define
 * this struct to contain the data needed to implement a priority queue.
 */
struct pq {
	struct dynarray* array;
};


struct heap_node {
	void* value;
	int priority;
};

int compare(const void *a, const void *b) {
    struct heap_node* node_a = (struct heap_node*)a;
    struct heap_node* node_b = (struct heap_node*)b;
    return node_a->priority - node_b->priority;  // Compare based on priority
}

/*
 * This function should allocate and initialize an empty priority queue and
 * return a pointer to it.
 */
struct pq* pq_create() {
	struct pq* PriorityQueue = malloc (sizeof (struct pq));
	if (PriorityQueue == NULL) {
		return NULL;
	}
	PriorityQueue->array = dynarray_create ();
	if (PriorityQueue->array == NULL) {
		free (PriorityQueue);
		return NULL;
	}
	return PriorityQueue;
}


/*
 * This function should free the memory allocated to a given priority queue.
 * Note that this function SHOULD NOT free the individual elements stored in
 * the priority queue.  That is the responsibility of the caller.
 *
 * Params:
 *   pq - the priority queue to be destroyed.  May not be NULL.
 */
void pq_free(struct pq* pq) {
	if (pq == NULL) {
		return;
	}
	dynarray_free (pq->array);
	free (pq);
	return;
}


/*
 * This function should return 1 if the specified priority queue is empty and
 * 0 otherwise.
 *
 * Params:
 *   pq - the priority queue whose emptiness is to be checked.  May not be
 *     NULL.
 *
 * Return:
 *   Should return 1 if pq is empty and 0 otherwise.
 */
int pq_isempty(struct pq* pq) {
	if (pq == NULL) {
		return 1;
	}
	int number = dynarray_size (pq->array);
	if (number == 0) {
		return 1;
	}
	return 0;
}


/*
 * This function should insert a given element into a priority queue with a
 * specified priority value.  Note that in this implementation, LOWER priority
 * values are assigned to elements with HIGHER priority.  In other words, the
 * element in the priority queue with the LOWEST priority value should be the
 * FIRST one returned.
 *
 * Params:
 *   pq - the priority queue into which to insert an element.  May not be
 *     NULL.
 *   value - the value to be inserted into pq.
 *   priority - the priority value to be assigned to the newly-inserted
 *     element.  Note that in this implementation, LOWER priority values
 *     should correspond to elements with HIGHER priority.  In other words,
 *     the element in the priority queue with the LOWEST priority value should
 *     be the FIRST one returned.
 */
void pq_insert(struct pq* pq, void* value, int priority) {
    if (pq == NULL) {
        return;
    }
    struct heap_node* newNode = malloc(sizeof(struct heap_node));
    newNode->value = value;
    newNode->priority = priority;
    dynarray_insert(pq->array, newNode);  // Insert the new node at the end
    int pos = dynarray_size(pq->array) - 1;

    while (pos > 0) {
        int parentIdx = (pos - 1) / 2;
        struct heap_node* parentNode = dynarray_get(pq->array, parentIdx);
        if (parentNode->priority <= newNode->priority) {
            break;
        }
        dynarray_set(pq->array, pos, parentNode);
        dynarray_set(pq->array, parentIdx, newNode);  // Swap
        pos = parentIdx;
    }
}

/*
 * This function should return the value of the first item in a priority
 * queue, i.e. the item with LOWEST priority value.
 *
 * Params:
 *   pq - the priority queue from which to fetch a value.  May not be NULL or
 *     empty.
 *
 * Return:
 *   Should return the value of the first item in pq, i.e. the item with
 *   LOWEST priority value.
 */
void* pq_first(struct pq* pq) {
	if (pq_isempty (pq)) {
		return NULL;
	}
	struct heap_node* root = dynarray_get (pq->array, 0);
	return root->value;
}


/*
 * This function should return the priority value of the first item in a
 * priority queue, i.e. the item with LOWEST priority value.
 *
 * Params:
 *   pq - the priority queue from which to fetch a priority value.  May not be
 *     NULL or empty.
 *
 * Return:
 *   Should return the priority value of the first item in pq, i.e. the item
 *   with LOWEST priority value.
 */
int pq_first_priority(struct pq* pq) {
	if (pq_isempty (pq)) {
		return 0;
	}
	struct heap_node* root = dynarray_get (pq->array, 0);
	return root->priority;
}


/*
 * This function should return the value of the first item in a priority
 * queue, i.e. the item with LOWEST priority value, and then remove that item
 * from the queue.
 *
 * Params:
 *   pq - the priority queue from which to remove a value.  May not be NULL or
 *     empty.
 *
 * Return:
 *   Should return the value of the first item in pq, i.e. the item with
 *   LOWEST priority value.
 */
void* pq_remove_first(struct pq* pq) {
    if (pq_isempty(pq)) {
        return NULL;
    }
    
    struct heap_node* first_node = dynarray_get(pq->array, 0);  // Get the root node
    int last_pos = dynarray_size(pq->array) - 1;
    struct heap_node* last_node = dynarray_get(pq->array, last_pos);  // Get the last node

    dynarray_set(pq->array, 0, last_node);  // Move last node to root
    dynarray_remove(pq->array, last_pos);  // Remove the last node

    int i = 0;
    while (1) {
        int left_child = 2 * i + 1;
        int right_child = 2 * i + 2;
        int smallest = i;

        if (left_child < dynarray_size(pq->array) && compare(dynarray_get(pq->array, left_child), dynarray_get(pq->array, smallest)) < 0) {
            smallest = left_child;
        }

        if (right_child < dynarray_size(pq->array) && compare(dynarray_get(pq->array, right_child), dynarray_get(pq->array, smallest)) < 0) {
            smallest = right_child;
        }

        if (smallest == i) {
            break;
        }

        struct heap_node* temp = dynarray_get(pq->array, i);
        dynarray_set(pq->array, i, dynarray_get(pq->array, smallest));
        dynarray_set(pq->array, smallest, temp);  // Swap
        i = smallest;  // Continue to the next level of the heap
    }

    return first_node->value;
}
