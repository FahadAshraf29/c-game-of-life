#include <stdio.h>
#include <stdlib.h>
#include "int_table.h"

/*
  Integer Table (Ordered Set)

  A tiny module that stores unique integers in ascending order using a singly
  linked list. Provides:
    - insertItem (ignores duplicates)
    - removeItem
    - clearTable
    - search
    - firstItem / nextItem iteration
*/

typedef struct Node Node;
struct Node {
  int value;
  Node *next;
};

static Node *g_head = NULL;
static Node *g_iter = NULL;

static Node *new_node(int v) {
  Node *n = (Node *)malloc(sizeof(Node));
  if (!n) {
    fprintf(stderr, "Out of memory\n");
    exit(1);
  }
  n->value = v;
  n->next = NULL;
  return n;
}

Boolean search(int item) {
  for (Node *cur = g_head; cur != NULL; cur = cur->next) {
    if (cur->value == item) return true;
    if (cur->value > item) break; // early exit (sorted list)
  }
  return false;
}

Boolean insertItem(int item) {
  if (g_head == NULL) {
    g_head = new_node(item);
    return true;
  }

  // Duplicate at head?
  if (g_head->value == item) return false;

  // Insert before head?
  if (item < g_head->value) {
    Node *n = new_node(item);
    n->next = g_head;
    g_head = n;
    return true;
  }

  // Walk to insertion point
  Node *prev = g_head;
  Node *cur  = g_head->next;

  while (cur != NULL && cur->value < item) {
    prev = cur;
    cur = cur->next;
  }

  if (cur != NULL && cur->value == item) return false;

  Node *n = new_node(item);
  n->next = cur;
  prev->next = n;
  return true;
}

Boolean removeItem(int item) {
  if (g_head == NULL) return false;

  if (g_head->value == item) {
    Node *tmp = g_head;
    g_head = g_head->next;
    free(tmp);
    return true;
  }

  Node *prev = g_head;
  Node *cur  = g_head->next;

  while (cur != NULL && cur->value < item) {
    prev = cur;
    cur = cur->next;
  }

  if (cur != NULL && cur->value == item) {
    prev->next = cur->next;
    free(cur);
    return true;
  }

  return false;
}

void clearTable(void) {
  Node *cur = g_head;
  while (cur != NULL) {
    Node *tmp = cur;
    cur = cur->next;
    free(tmp);
  }
  g_head = NULL;
  g_iter = NULL;
}

Boolean firstItem(int * const item) {
  if (item == NULL) return false;
  g_iter = g_head;
  if (g_iter == NULL) return false;
  *item = g_iter->value;
  return true;
}

Boolean nextItem(int * const item) {
  if (item == NULL) return false;
  if (g_iter == NULL) return false;
  g_iter = g_iter->next;
  if (g_iter == NULL) return false;
  *item = g_iter->value;
  return true;
}
