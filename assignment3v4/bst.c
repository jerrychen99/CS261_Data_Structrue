/*
 * This file is where you should implement your binary search tree.  It already
 * contains skeletons of the functions you need to implement (along with
 * documentation for each function).  Feel free to implement any additional
 * functions you might need.  Also, don't forget to include your name and
 * @oregonstate.edu email address below.
 *
 * Name: I-Cheng Chen
 * Email: chenic@oregonstate.edu
 */

#include <stdlib.h>

#include "bst.h"

/*
 * This structure represents a single node in a BST.  In addition to containing
 * pointers to its two child nodes (i.e. `left` and `right`), it contains two
 * fields representing the data stored at this node.  The `key` field is an
 * integer value that should be used as an identifier for the data in this
 * node.  Nodes in the BST should be ordered based on this `key` field.  The
 * `value` field stores data associated with the key.
 *
 * You should not modify this structure.
 */
struct bst_node {
  int key;
  void* value;
  struct bst_node* left;
  struct bst_node* right;
};


/*
 * This structure represents an entire BST.  It specifically contains a
 * reference to the root node of the tree.
 *
 * You should not modify this structure.
 */
struct bst {
  struct bst_node* root;
};

/*
 * This function should allocate and initialize a new, empty, BST and return
 * a pointer to it.
 */
struct bst* bst_create() {
  struct bst* New_BST = malloc (sizeof (struct bst));
  if (New_BST == NULL) {
    return NULL;
  }
  New_BST->root = NULL;

  return New_BST;
}

/*
 * Helper function to recursively free the nodes in the BST
 */
void bst_node_free (struct bst_node* node) {
  if (node == NULL) {
    return;
  }
  bst_node_free (node->left);
  bst_node_free (node->right);
  free (node);
  return;
}

/*
 * This function should free the memory associated with a BST.  While this
 * function should up all memory used in the BST itself, it should not free
 * any memory allocated to the pointer values stored in the BST.  This is the
 * responsibility of the caller.
 *
 * Params:
 *   bst - the BST to be destroyed.  May not be NULL.
 */
void bst_free(struct bst* bst) {
  if (bst == NULL) {
    return;
  }
  bst_node_free (bst->root);    //free bst node
  free (bst);

  return;
}

/*
 * Helper function to compute the size of a subtree
 */
int bst_node_size (struct bst_node* node) {
  if (node == NULL) {
    return 0;
  }

  return 1 + bst_node_size (node->right) + bst_node_size (node->left);    //return the total of size
}

/*
 * This function should return the total number of elements stored in a given
 * BST.
 *
 * Params:
 *   bst - the BST whose elements are to be counted.  May not be NULL.
 */
int bst_size(struct bst* bst) {
  if (bst == NULL) {
    return 0;
  }
  return bst_node_size (bst->root);
}

/*
 * This function should insert a new key/value pair into the BST.  The key
 * should be used to order the key/value pair with respect to the other data
 * stored in the BST.  The value should be stored along with the key, once the
 * right location in the tree is found.
 *
 * Params:
 *   bst - the BST into which a new key/value pair is to be inserted.  May not
 *     be NULL.
 *   key - an integer value that should be used to order the key/value pair
 *     being inserted with respect to the other data in the BST.
 *   value - the value being inserted into the BST.  This should be stored in
 *     the BST alongside the key.  Note that this parameter has type void*,
 *     which means that a pointer of any type can be passed.
 */
void bst_insert(struct bst* bst, int key, void* value) {
  struct bst_node* P = NULL;
  struct bst_node* N = bst->root;
  while (N != NULL) {
    P = N;
    if (key < N->key) {
      N = N->left;
    } else {
      N = N->right;
    }
  }
  struct bst_node* new_node = malloc (sizeof (struct bst_node));
  if (new_node == NULL) {
    return;
  }
  new_node->key = key;
  new_node->value = value;
  new_node->left = NULL;
  new_node->right = NULL;
  //check where we put the new node
  if (P == NULL) {
    bst->root = new_node;
  } else if (P->key < new_node->key) {
    P->right = new_node;
  } else {
    P->left = new_node;
  }
  return;
}

/*
 * This function should find the minimum value node in a given subtree.
 * The node with the smallest key is found by traversing left until there
 * is no left child.
 */
struct bst_node* bst_find_min (struct bst_node* node) {
  //check the right sub tree left most node
  while (node->left != NULL) {
    node = node->left;
  }
  return node;
}

/*
 * This helper function removes a node from the BST.
 * If the node has two children, it finds the minimum node in the right subtree,
 * replaces the current node's key and value with that node's, and then recursively
 * removes the minimum node from the right subtree.
 */
void* bst_node_remove (struct bst_node* node, int key) {
  if (node == NULL) {
    return NULL;
  }
  if (node->key < key) {
    node->right = bst_node_remove (node->right, key);
  } else if (node->key > key) {
    node->left = bst_node_remove (node->left, key);
  } else {
    // no children
    if (node->left == NULL && node->right == NULL) {
      free (node);
      return NULL;
    } else if (node->left == NULL && node->right != NULL) {
      // right child
      struct bst_node* KeepNode = node->right;
      free (node);
      return KeepNode;
    } else if (node->left != NULL && node->right == NULL) {
      // left child
      struct bst_node* KeepNode = node->left;
      free (node);
      return KeepNode;
    } else {
      // both children
      struct bst_node* MinNode = bst_find_min (node->right);
      node->key = MinNode->key;
      node->value = MinNode->value;
      node->right = bst_node_remove (node->right, MinNode->key);
    }
  }

  return node;
}

/*
 * This function should remove a key/value pair with a specified key from a
 * given BST.  If multiple values with the same key exist in the tree, this
 * function should remove the first one it encounters (i.e. the one closest to
 * the root of the tree).
 *
 * Params:
 *   bst - the BST from which a key/value pair is to be removed.  May not
 *     be NULL.
 *   key - the key of the key/value pair to be removed from the BST.
 */
void bst_remove(struct bst* bst, int key) {
  if (bst == NULL) {
    return;
  }
  bst->root = bst_node_remove (bst->root, key);

  return;
}

/**
 * Retrieves the value for a specified key in a Binary Search Tree (BST).
 * Params:
 *   bst - the BST from which a key/value pair is to be removed.  May not
 *     be NULL.
 *   key - the key of the key/value pair whose value is to be returned.
 *
 */
void* bst_node_get (struct bst_node* node, int key) {
  // get node
  if (node == NULL) {
    return NULL;
  }
  if (node->key == key) {
    return node->value;
  }
  if (node->key < key) {
    return bst_node_get (node->right, key);
  } else {
    return bst_node_get (node->left, key);
  }
}

/*
 * This function should return the value associated with a specified key in a
 * given BST.  If multiple values with the same key exist in the tree, this
 * function should return the first one it encounters (i.e. the one closest to
 * the root of the tree).  If the BST does not contain the specified key, this
 * function should return NULL.
 *
 * Params:
 *   bst - the BST from which a key/value pair is to be removed.  May not
 *     be NULL.
 *   key - the key of the key/value pair whose value is to be returned.
 *
 * Return:
 *   Should return the value associated with the key `key` in `bst` or NULL,
 *   if the key `key` was not found in `bst`.
 */
void* bst_get(struct bst* bst, int key) {
  if (bst == NULL) {
    return NULL;
  }
  return bst_node_get (bst->root, key);
}

/*****************************************************************************
 **
 ** BST puzzle functions
 **
 *****************************************************************************/

/*
 * Helper function that computes the longest path (height) from a given node.
 * This function calculates the height of the binary search tree (BST) recursively.
 */
 int longestPath(struct bst_node* root)
{
  if (root == NULL) {
    return -1;
  }
  int output_left = longestPath (root->left);
  int output_right = longestPath (root->right);
  //return longest path
  if (output_left > output_right) {
    return output_left + 1;
  } else {
    return output_right + 1;
  }
}

/*
 * This function should return the height of a given BST, which is the maximum
 * depth of any node in the tree (i.e. the number of edges in the path from
 * the root to that node).  Note that the height of an empty tree is -1 by
 * convention.
 *
 * Params:
 *   bst - the BST whose height is to be computed
 *
 * Return:
 *   Should return the height of bst.
 */
 int bst_height(struct bst* bst) {

  return longestPath (bst->root);
 }

/*
 * This function checks if there is a path in the BST that sums to a specified value.
 * It recursively explores the tree, summing the node values along the way, and
 * returns true if any root-to-leaf path sums to the target value.
 *
 * Params:
 *   root - the root of the current BST node
 *   sum  - the sum to check for along the root-to-leaf path
 *
 * Return:
 *   1 if any root-to-leaf path sum equals `sum`, otherwise 0.
 */
int hasPathSum(struct bst_node* root, int sum) {
  if (root == NULL) {
    return 0;
  }
  int val = *(int*)root->value;
  if (root->left == NULL && root->right == NULL) {
    return sum == val;
  }
  int remain = sum - val;
  //recursive with remain value
  return hasPathSum(root->left, remain) || hasPathSum(root->right, remain);
}

/*
 * This function should determine whether a specified value is a valid path
 * sum within a given BST.  In other words, this function should check whether
 * the given BST contains any path from the root to a leaf in which the keys
 * sum to the specified value.
 *
 * Params:
 *   bst - the BST whose paths sums to search
 *   sum - the value to search for among the path sums of `bst`
 *
 * Return:
 *   Should return 1 if `bst` contains any path from the root to a leaf in
 *   which the keys add up to `sum`.  Should return 0 otherwise.
 */
int bst_path_sum(struct bst* bst, int sum) {

  return hasPathSum (bst->root, sum);
}

/*
 * This function computes the sum of all keys in the BST that fall within a
 * specified range [low, high]. It recursively traverses the tree, summing
 * node values that lie within the range, and excluding subtrees that do not
 * contain values within the range.
 *
 * Params:
 *   node - the current node in the BST
 *   low  - the lower bound of the range
 *   high - the upper bound of the range
 *
 * Return:
 *   The sum of all keys in the BST within the range [low, high].
 */
int rangeSumBST(struct bst_node* node, int low, int high) {
  if (node == NULL) {
    return 0;
  }
  int val = *(int*)node->value;
  int left_tree = rangeSumBST (node->left, low, high);
  int right_tree = rangeSumBST (node->right, low, high);
  if (val >= low && val <= high) {
    // return all of the value addition
    return val + left_tree + right_tree;
  }
  return left_tree + right_tree;
}

/*
 * This function should compute a range sum in a given BST.  Specifically, it
 * should compute the sum of all keys in the BST between a given lower bound
 * and a given upper bound.  For full credit, you should not process any subtree
 * whose keys cannot be included in the range sum.
 *
 * Params:
 *   bst - the BST within which to compute a range sum
 *   lower - the lower bound of the range over which to compute a sum; this
 *     should be considered an *inclusive* bound; in other words a key that's
 *     equal to this bound should be included in the sum
 *   upper - the upper bound of the range over which to compute a sum; this
 *     should be considered an *inclusive* bound; in other words a key that's
 *     equal to this bound should be included in the sum
 *
 * Return:
 *   Should return the sum of all keys in `bst` between `lower` and `upper`.
 */
int bst_range_sum(struct bst* bst, int lower, int upper) {

  return rangeSumBST (bst->root, lower, upper);
}